// river at night. usage: r t0 t1 > rgb24
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define W 1920
#define H 1080
#define HY 620
static float bg[H][W][3],fr[H][W][3],dz[H][W];static unsigned char o[H][W][3];
static unsigned rs=7;static float rnd(){rs=rs*1664525u+1013904223u;return (rs>>8)/16777216.f;}
static float ss(float a,float b,float x){x=(x-a)/(b-a);x=x<0?0:x>1?1:x;return x*x*(3-2*x);}
static float hz(float x,float s,int n){float y=0,a=1;for(int i=0;i<n;i++){y+=a*sinf(x*s+i*2.1f+s*900);s*=2.13f;a*=.48f;}return y;}
typedef struct{float x,y,r,b,p,w;}St;static St st[340];
static float END=1475,TP=684,TG=752;
static float MX=1360,MY=205;
static void sky(float x,float y,float*c){float v=y/HY;c[0]=.018f+.040f*v*v;c[1]=.028f+.066f*v*v;c[2]=.070f+.105f*v;
 float d=hypotf(x-MX,y-MY),h=.17f*expf(-d/95)+.085f*expf(-d/330);c[0]+=h*.80f;c[1]+=h*.88f;c[2]+=h;}
static void glow(float cx,float cy,float r,float R,float G,float B){int x0=cx-r,x1=cx+r,y0=cy-r,y1=cy+r;if(x0<0)x0=0;if(y0<0)y0=0;if(x1>=W)x1=W-1;if(y1>=H)y1=H-1;
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){float d=((x-cx)*(x-cx)+(y-cy)*(y-cy))/(r*r);if(d<1){float k=(1-d);k=k*k*k;fr[y][x][0]+=R*k;fr[y][x][1]+=G*k;fr[y][x][2]+=B*k;}}}
static void mixp(int x,int y,float a,float R,float G,float B){if(x<0||y<0||x>=W||y>=H||a<=0)return;if(a>1)a=1;float*p=fr[y][x];p[0]+=(R-p[0])*a;p[1]+=(G-p[1])*a;p[2]+=(B-p[2])*a;}
// clay lamp: s = size (1 = near)
static void lamp(float cx,float cy,float s,float t,float lit){float fl=1+.05f*sinf(t*5.3f)+.04f*sinf(t*8.7f+1)+.03f*sinf(t*13.1f);
 glow(cx,cy-46*s,430*s+26,.17f*lit*fl,.075f*lit*fl,.018f*lit*fl);glow(cx,cy-46*s,120*s+8,.42f*lit*fl,.20f*lit*fl,.05f*lit*fl);
 int m=100*s+4;for(int y=cy-130*s-3;y<=cy+40*s+3;y++)for(int x=cx-m;x<=cx+m;x++){float u=(x-cx)/s,v=(y-cy)/s,aa=1/s;
  // leaf
  float lf=1-(u*u/(92*92)+(v-16)*(v-16)/(17*17));mixp(x,y,ss(0,.10f+aa*.02f,lf),.030f+.05f*(1-fabsf(u)/92),.062f,.030f);
  // bowl
  float bw=1-(u*u/(58*58)+(v+8)*(v+8)/(30*30));if(v>-9)mixp(x,y,ss(0,.08f+aa*.02f,bw),.30f-.10f*fabsf(u)/58-.004f*(v+8),.125f-.0025f*(v+8)-.04f*fabsf(u)/58,.055f);
  float rm=1-(u*u/(58*58)+(v+9)*(v+9)/(9*9));mixp(x,y,ss(0,.15f+aa*.03f,rm),.47f,.215f,.085f);
  float ol=1-(u*u/(48*48)+(v+9)*(v+9)/(6*6));mixp(x,y,ss(0,.2f+aa*.03f,ol),.62f,.33f,.09f);
  // flame
  float fv=(-10-v)/(66*fl);if(fv>0&&fv<1){float sw=5*sinf(t*2.1f)*fv*fv+2.5f*sinf(t*5.7f)*fv,w=15*powf(fv+.03f,.42f)*powf(1-fv,.85f)*1.5f,d=fabsf(u-sw);
   float a=ss(w+1.2f+aa*.6f,w-2.5f,d)*lit;mixp(x,y,a,1.0f,.62f+.2f*(1-fv),.20f);float in=ss(w*.62f+1,w*.25f,d)*(fv<.72f)*ss(.72f,.45f,fv);mixp(x,y,in*lit,1,.93f,.66f);}}
}
int main(int c,char**v){int f0=atoi(v[1]),f1=atoi(v[2]);
 for(int i=0;i<340;i++){st[i].x=rnd()*W;st[i].y=powf(rnd(),1.2f)*430;st[i].r=.7f+1.1f*powf(rnd(),4);st[i].b=.12f+.5f*powf(rnd(),3);st[i].p=rnd()*6.28f;st[i].w=.4f+rnd()*1.1f;}
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){dz[y][x]=rnd()+rnd()-1;float*b=bg[y][x];if(y>HY+2){b[0]=b[1]=b[2]=0;continue;}
  sky(x,y,b);float d=hypotf(x-MX,y-MY);float m=ss(60.5f,58.5f,d);static const float mr[7][4]={{-20,-18,20,.17f},{8,-26,14,.13f},{22,-4,15,.13f},{-28,10,17,.12f},{-4,14,12,.07f},{14,24,11,.09f},{-12,34,9,.06f}};float cr=-.05f*powf(d/60,4);for(int q=0;q<7;q++){float ux=x-MX-mr[q][0],uy=y-MY-mr[q][1];cr-=mr[q][3]*expf(-(ux*ux+uy*uy)/(mr[q][2]*mr[q][2])*1.1f);}
  b[0]+=(.80f+cr-b[0])*m;b[1]+=(.81f+cr-b[1])*m;b[2]+=(.76f+cr-b[2])*m;
  float h1=505-38*hz(x,.0021f,6),h2=556-26*hz(x+700,.0034f,6),h3=600-9*hz(x+90,.006f,5)-7*fabsf(hz(x,.071f,4));
  float a;a=ss(h1-1,h1+1,y);float k=ss(h1,h1+110,y);b[0]+=(.034f+.030f*k-b[0])*a;b[1]+=(.052f+.044f*k-b[1])*a;b[2]+=(.098f+.055f*k-b[2])*a;
  a=ss(h2-1,h2+1,y);k=ss(h2,h2+80,y);b[0]+=(.020f+.034f*k-b[0])*a;b[1]+=(.033f+.046f*k-b[1])*a;b[2]+=(.064f+.062f*k-b[2])*a;
  a=ss(h3-1,h3+1,y);b[0]+=(.008f-b[0])*a;b[1]+=(.014f-b[1])*a;b[2]+=(.026f-b[2])*a;}
 for(int f=f0;f<f1;f++){float t=f/30.f;memcpy(fr,bg,sizeof(float)*3*W*(HY+1));
  for(int i=0;i<340;i++){St*s=st+i;int X=s->x,Y=s->y;if(hypotf(X-MX,Y-MY)<110||Y>505-38*hz(X,.0021f,6)-6)continue;float b=s->b*(.72f+.28f*sinf(t*s->w+s->p));glow(s->x,s->y,s->r*2.6f,b*.85f,b*.92f,b);}
  // lamp path
  float u=ss(TP,TP+4,t),q=(t-TP)/(TG-TP);q=q<0?0:q>1?1:q;float qe=q*q*(3-2*q)*.35f+q*.65f;
  float ls=1.30f*(1-u*.10f);float z=1+qe*16;float sc=1.17f/z;if(t<TP)sc=1.30f-.0f;else if(t<TP+4)sc=1.30f+(1.17f/z-1.30f)*u;(void)ls;
  float ly=HY+6+(975-HY-6)/z,lx=560+qe*330+18*sinf(t*.21f)*(q>0)/z;ly+=5*sinf(t*.9f)*sc*(t>TP?1:.55f);
  float lit=1-ss(TG-1,TG+9,t);
  #define N3 3
  for(int y=HY+1;y<H;y++){float d=y-HY,pz=1/(d+7),am=2+d*.085f;float yw=900*pz*1.0f;float base=ss(0,460,d);
   float s1=sinf(yw*5.1f+t*.62f),dl=ly-y;float*F=fr[y][0];
   float colw=16+d*.30f;
   #pragma GCC ivdep
   for(int x=0;x<W;x++){float xx=(x-960)*pz;
    float a=sinf(xx*7.3f+yw*2.9f+t*.71f+1.7f*s1),b=sinf(xx*-11.9f+yw*6.7f+t*1.07f),e=sinf(xx*23.f+yw*14.3f-t*1.43f+a);
    float n=a*.45f+b*.33f+e*.30f;
    float r=.020f+.030f*(1-base),g=.034f+.043f*(1-base),bl=.070f+.055f*(1-base);float sh=1+.26f*n*(.35f+.65f*base);r*=sh;g*=sh;bl*=sh;
    // moon path
    float mx=(x-MX+n*am*1.6f)/(colw*2.3f),mg=expf(-mx*mx);float sp=n*1.5f-.35f;sp=sp<0?0:sp;sp=sp*sp;float M=mg*(.045f+.42f*sp*(1-.45f*base));
    r+=M*.86f;g+=M*.93f;bl+=M;
    // lamp path
    float lw=(30+(y>ly?(y-ly)*.16f:0))*sc+3,lq=(x-lx+n*am*1.1f)/(lw*1.5f),lv=y>ly?expf(-(y-ly)/(230*sc+18)):expf((y-ly)/(16*sc+3));float K=expf(-lq*lq)*lv*(.10f+.75f*sp)*lit;
    r+=K;g+=K*.47f;bl+=K*.12f;
    F[x*3]=r;F[x*3+1]=g;F[x*3+2]=bl;}
   (void)dl;}
  // mist on the far bank
  for(int y=HY-70;y<HY+46;y++){float k=1-fabsf(y-(HY-6.f))/64;if(k<0)continue;k=k*k*.075f;for(int x=0;x<W;x++){float m=k*(1+.5f*sinf(x*.0031f+t*.035f)+.35f*sinf(x*.0083f-t*.05f+2));fr[y][x][0]+=m*.72f;fr[y][x][1]+=m*.86f;fr[y][x][2]+=m;}}
  if(lit>0&&sc>.02f)lamp(lx,ly,sc,t,lit);
  // screen gets darker through the night
  float ex=1-.42f*ss(60,760,t)-.36f*ss(900,1260,t);ex*=ss(0,5,t)*(1-ss(END-40,END-3,t));
  // text at the start is added by ffmpeg
  float*P=&fr[0][0][0];unsigned char*O=&o[0][0][0];
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){float n=dz[y][x]*.55f+.5f;for(int k=0;k<3;k++){float q2=P[(y*W+x)*3+k]*ex;q2=q2/(1+.12f*q2);float z2=powf(q2<0?0:q2,.80f)*255+n;O[(y*W+x)*3+k]=z2>255?255:z2;}}
  fwrite(o,1,sizeof o,stdout);}
}
