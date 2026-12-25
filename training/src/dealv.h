/* The small trained dealer for hunts, for luck and bad luck: one rule, the same push for every hunt. Goes by a board's chance of a ten and the pieces to come, nothing else.
   A hunt starts with a purse of 100 x (.0425 x level)^2, and a deal spends the mean of x^2 over the seven. b is the square root of what's left, below 0 for a level below 0.
   V(board, b) is the chance of a ten when the rest is dealt by this same dealer, and the usual player, who's blind to luck, plays. ln odds of V = ln odds of the ten network's own chance + what the player's search adds (one number) + six curves of b, each 0 at b = 0 and rising to both sides, with separate amounts above and below 0. The amounts are never below none, so more push never hurts above 0 and never helps below.
   A deal: above 0 the x that makes most of  sum of odds x V(what's left once x is paid for), below 0 least. Found by repeating x = 7 p (V - its average) / (2 x what a little more in the purse is worth). At 0 there's nothing to spend, so the deal is even.
   A network of 4 numbers in, two layers of 16, 13 out: 573 weights. Trained by src/dealvtrain.c. */
#pragma once
#include <math.h>
#include <stdio.h>
#include <string.h>
enum{VIn=4,VH=16,VC=6,VOut=1+2*VC};
typedef struct{float a[VIn+1][VH],b[VH+1][VH],o[VH+1][VOut];}DealV; // the last row of each is the bias
typedef struct{float x[VIn],h1[VH],h2[VH],o[VOut];}VCache;
typedef struct{float z,c[VC];}VCurve; // z: ln odds at b = 0, -99 for a dead board. c: the curves' amounts on the side of 0 asked for
static inline void vBasis(float b,float*f,float*d){static const float at[4]={.5f,1.5f,3.5f,7};f[0]=b;d[0]=1;for(int i=0;i<4;i++){float r=b/at[i],k=1/sqrtf(1+r*r);f[i+1]=b*k;d[i+1]=k*k*k;}f[5]=b*b/(b+4);d[5]=b*(b+8)/((b+4)*(b+4));} // b >= 0; f the curves, d their slopes
static inline float vSoft(float o){return o>15?o:logf(1+expf(o));}
static inline void vLayer(int n,int m,const float*restrict x,const float*restrict w,float*restrict z){memcpy(z,w+n*m,m*sizeof*z);for(int i=0;i<n;i++)for(int j=0;j<m;j++)z[j]+=x[i]*w[i*m+j];}
// lnq: ln of the chance, 12.25 x the network's and at most 1. n: pieces to come after the board, over 3. sign: 1 above level 0, -1 below. Not for a dead board
static void vCurve(const DealV*d,float lnq,int n,int sign,VCurve*v,VCache*k){VCache own;if(!k)k=&own;k->x[0]=lnq/4+1;k->x[1]=n/50.f-1;k->x[2]=8.f/n;k->x[3]=logf(n)-3;
 vLayer(VIn,VH,k->x,d->a[0],k->h1);for(int j=0;j<VH;j++)k->h1[j]/=1+fabsf(k->h1[j]);vLayer(VH,VH,k->h1,d->b[0],k->h2);for(int j=0;j<VH;j++)k->h2[j]/=1+fabsf(k->h2[j]);vLayer(VH,VOut,k->h2,d->o[0],k->o);
 float q=fminf(expf(lnq),.9999f);v->z=lnq-logf(1-q)+k->o[0];const float*o=k->o+1+(sign<0?VC:0);for(int j=0;j<VC;j++)v->c[j]=sign*vSoft(o[j]);}
static void vLast(int w,int sign,VCurve*v){memset(v,0,sizeof*v);v->z=w==0?-99:w==4?14:logf(w/(4.f-w));if(w>0&&w<4)v->c[0]=sign*4/sqrtf(w*(4-w));} // three to come, w of the four types work: all that's left goes on the third from last, exactly
static inline float vOdds(const VCurve*c,const float*f){float z=c->z;for(int j=0;j<VC;j++)z+=c->c[j]*f[j];return z;} // ln odds of V
static float vTry(const VCurve*c,float B,int sign,float*restrict x,float*restrict p,int rounds,float*won){ // from the x given
 float m=0,C[VC][7],Z[7],v[7],l[7],f[VC],d[VC];for(int i=0;i<7;i++){Z[i]=c[i].z;for(int j=0;j<VC;j++)C[j][i]=c[i].z<-90?0:c[i].c[j];m+=x[i]*x[i]/7;}
 for(int n=0;;n++){float bb=sqrtf(fmaxf(B*1e-6f,B-m)),top=-1e9f,sum=0,e=0,el=0,rate=0,mean=0,z[7];vBasis(bb,f,d);for(int i=0;i<7;i++)top=fmaxf(top,x[i]);
#pragma omp simd reduction(+:sum)
  for(int i=0;i<7;i++){p[i]=expf(x[i]-top);sum+=p[i];}
#pragma omp simd reduction(+:e,el,rate)
  for(int i=0;i<7;i++){p[i]/=sum;float y=Z[i],g=0;for(int j=0;j<VC;j++)y+=C[j][i]*f[j],g+=C[j][i]*d[j];y=fmaxf(-60,fminf(60,y));v[i]=1/(1+expf(-y));l[i]=1/(1+expf(y));e+=p[i]*v[i];el+=p[i]*l[i];rate+=p[i]*v[i]*l[i]*g;}
  if(n==rounds){*won=sign*(logf(fmaxf(e,1e-30f))-logf(fmaxf(el,1e-30f)));return m;}
  float small=fmaxf(fminf(e,el),1e-30f);rate=sign*fmaxf(sign*rate/small/(2*bb),1e-6f); // V and the miss are judged by the smaller of the two, so that neither is lost to rounding
  for(int i=0;i<7;i++)mean+=(z[i]=fmaxf(-12,fminf(12,7*p[i]*(e>.5f?el-l[i]:v[i]-e)/small/(2*rate))))/7;
  float k=n<rounds*3/5?.5f:.25f;m=0;for(int i=0;i<7;i++)x[i]+=k*(z[i]-mean-x[i]),m+=x[i]*x[i]/7;if(m>B){k=sqrtf(B/m);for(int i=0;i<7;i++)x[i]*=k;m=B;}}}
// Seven curves and the purse, B >= 0. Gives the xs and their odds p, returns the push spent. Two starts, from no push and from the best piece (below 0 the worst) ahead; the better one counts
static float vDeal(const VCurve*c,float B,int sign,float*restrict x,float*restrict p,int rounds){memset(x,0,7*sizeof*x);for(int i=0;i<7;i++)p[i]=1/7.f;if(!(B>1e-9f))return 0;
 float a,b,y[7],q[7],f[VC],d[VC],s=fminf(2.5f,sqrtf(B/2)),m=vTry(c,B,sign,x,p,rounds,&a),n;int best=0;vBasis(sqrtf(B)*.9f,f,d);for(int i=1;i<7;i++)if(sign*(vOdds(c+i,f)-vOdds(c+best,f))>0)best=i;
 for(int i=0;i<7;i++)y[i]=i==best?s*6/7:-s/7;n=vTry(c,B,sign,y,q,rounds,&b);if(b>a+1e-5f){memcpy(x,y,sizeof y);memcpy(p,q,sizeof q);return n;}return m;}
static int vRead(DealV*d,const char*f){FILE*g=fopen(f,"rb");int ok=g&&fread(d,sizeof*d,1,g)==1;if(g)fclose(g);return ok;}
