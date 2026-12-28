import numpy as np,soundfile as sf,json,subprocess,os
from scipy.signal import butter,sosfilt,fftconvolve
SR=48000;L=json.load(open('vo.json'));rng=np.random.default_rng(11)
os.makedirs('vs',exist_ok=True)
# only slightly deeper (under 1 semitone) by plain slowing. The user disliked heavy deepening: no pitch-shift filters here
AF="asetrate=24000*0.95,aresample=48000:resampler=swr,highpass=f=55,equalizer=f=140:t=q:w=0.9:g=1.5,treble=g=-4:f=6000,lowpass=f=10500"
OLD=json.load(open('tl_old.json'))['ev'] if os.path.exists('tl_old.json') else None  # keeps line times when only the voice changes
t=9.0;ev=[]
for i,(s,x,p,d) in enumerate(L):
    subprocess.run(['ffmpeg','-v','error','-y','-i',f'vo/{i:03d}.wav','-af',AF,'-ac','1','-ar','48000',f'vs/{i:03d}.wav'],check=True)
    d=sf.info(f'vs/{i:03d}.wav').duration;t=OLD[i]['t'] if OLD else t;ev.append(dict(i=i,s=s,t=round(t,2),d=round(d,2),x=x));t+=d+p
END=json.load(open('tl_old.json'))['end'] if OLD else np.ceil(t)+300;json.dump(dict(end=float(END),ev=ev),open('tl.json','w'),ensure_ascii=False,indent=0)
N=int(END*SR);vo=np.zeros(N+SR*4,np.float32)
for e in ev:
    a,_=sf.read(f"vs/{e['i']:03d}.wav",dtype='float32');r=np.sqrt((a[np.abs(a)>.01]**2).mean());a*=.085/r
    k=int(e['t']*SR);fall=1-.35*min(1,max(0,(e['t']-ev[-15]['t'])/(ev[-1]['t']-ev[-15]['t'])));vo[k:k+len(a)]+=a*fall
def bp(x,lo,hi,o=2):return sosfilt(butter(o,[lo,hi],'band',fs=SR,output='sos'),x).astype(np.float32)
def loop(x,n,f):  # seamless loop
    w=np.sqrt(np.linspace(0,1,f,dtype=np.float32));y=x[:n].copy();y[:f]=y[:f]*w+x[n:n+f]*w[::-1];return y
def tile(y):return np.tile(y,N//len(y)+1)[:N]
tt=np.arange(N,dtype=np.float32)/SR
ir=lambda sec,k:(rng.normal(size=int(sec*SR))*np.exp(-np.arange(int(sec*SR))/SR*k)).astype(np.float32)
st=[]
for ch in(0,1):
    f=3*SR;y=np.zeros(N,np.float32)
    # river: three noise bands whose loops have different lengths, so the pattern does not repeat
    for lo,hi,sec,g,w,ph in((90,380,67,1.0,.043,0),(350,1100,53,.42,.071,1.3),(1100,2600,41,.10,.113,2.1)):
        n=sec*SR;x=loop(bp(rng.normal(size=n+f+SR),lo,hi)[SR:],n,f);x/=x.std()
        y+=tile(x)*g*(1+.28*np.sin(2*np.pi*w*tt+ph+ch*.9)+.15*np.sin(2*np.pi*w*.37*tt+ph))
    # small water plops
    y/=y.std();dr=np.zeros(N,np.float32)
    for k in rng.uniform(5,END-60,int(END/5.5)):
        m=int(.16*SR);u=np.arange(m)/SR;q=rng.uniform(420,820);dr[int(k*SR):int(k*SR)+m]+=(np.sin(2*np.pi*(q*u+q*1.6*u*u))*np.exp(-u*34)*np.minimum(1,u/.006)*rng.uniform(.2,1)*(.5+.5*rng.random())).astype(np.float32)
    v=ir(1.6,4);v/=np.sqrt((v**2).sum());dr=dr*.35+.5*fftconvolve(dr,v)[:N].astype(np.float32)
    y=y*.0105+dr*.016
    # warm low chords that change every 24 seconds
    ch4=[(45,52,57,64),(41,48,57,60),(48,55,60,64),(43,50,59,62)];seg=24;ov=9;m=int((seg+ov)*SR);u=np.arange(m,dtype=np.float32)/SR
    env=np.minimum(1,np.minimum(u/ov,(seg+ov-u)/ov));env=np.sin(np.pi/2*env)**2
    P=[]
    for c in ch4:
        z=np.zeros(m,np.float32)
        for j,nn in enumerate(c):
            f0=440*2**((nn-69)/12)
            for h,a in((1,1),(2,.28),(3,.08)):
                for det in(-.0011,.0013):z+=a/(1+j*.35)*np.sin(2*np.pi*f0*h*(1+det*(1 if ch else -1))*u+rng.uniform(0,6))
        P.append(z*env/3)
    k=0;b=0;pad=np.zeros(N+m,np.float32)
    while k<N:pad[k:k+m]+=P[b%4];k+=seg*SR;b+=1
    y+=pad[:N]*.0125*(1-.6*np.clip((tt-(ev[-1]['t']))/120,0,1));del pad
    st.append(y)
v=ir(1.3,5.5);v/=np.sqrt((v**2).sum());wet=fftconvolve(vo[:N],v)[:N].astype(np.float32)
fade=np.clip(tt/6,0,1)*np.clip((END-tt)/75,0,1)**1.3
out=np.stack([(s+vo[:N]+wet*.05)*fade for s in st],1)*1.7;print('peak',np.abs(out).max(),'len',END/60)
sf.write('mix.wav',out,SR,subtype='PCM_16')
