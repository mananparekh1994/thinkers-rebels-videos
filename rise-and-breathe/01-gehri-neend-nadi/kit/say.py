from fix import *
from fix import _k
import soundfile as sf,json,os,subprocess
os.makedirs('vo',exist_ok=True)
import numpy as np
o=[]
for i,(s,t,p) in enumerate(L):
    # each sentence alone, joined with a slow breath between
    parts=[x.strip()+'।' for x in t.split('।') if x.strip()];A=[]
    for x in parts:
        a,sr=_k.create(snd(x),voice='hm_psi',speed=.8,lang='hi',is_phonemes=True,trim=True)
        k=np.where(np.abs(a)>.006)[0];a=a[max(0,k[0]-600):k[-1]+2400];n=len(a);f=600;a[:f]*=np.linspace(0,1,f);a[-1800:]*=np.linspace(1,0,1800)
        A+=[a,np.zeros(int(sr*1.5),np.float32)]
    a=np.concatenate(A[:-1]);sf.write(f'vo/{i:03d}.wav',a,sr);o.append([s,t,p,len(a)/sr])
json.dump(o,open('vo.json','w'),ensure_ascii=False)
v=sum(x[3] for x in o);print('speech',v/60,'pauses',sum(x[2] for x in o)/60)
