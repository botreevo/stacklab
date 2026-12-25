/* The trained dealer for hunts with the same push for each: a purse of 100 x (.0425 x level)^2 at the start, and a deal spends the mean of x^2 over the seven.
   V(board, b) is the chance of a ten when the rest is dealt by this same dealer with b^2 left in the purse, and the usual player, who's blind to luck, plays. ln odds of V = ln odds of the ten network's own chance + what the player's search adds to it (one number a board) + a sum of six curves of b, each 0 at b = 0 and rising. A small network says how much of each a board gets, never less than none. With an empty purse the deal is even whatever V says. More push never hurts, and one pass gives a board's V for every purse.
   A deal: the x that makes most of  sum of odds x V(what's left once x is paid for), found by repeating x = 7 p (V - its average) / (2 x what a little more in the purse is worth).
   In: the ten network's last hidden layer (64 numbers), scaled; ln of its chance; pieces to come. */
#pragma once
#include <math.h>
#include <stdio.h>
#include <string.h>
enum{PurseIn=67,PurseH=32,Curves=6,PurseOut};
typedef struct{float mean[64],scale[64],a[PurseIn+1][PurseH],b[PurseH+1][PurseH],o[PurseH+1][PurseOut];}Purse;
typedef struct{float x[PurseIn],h1[PurseH],h2[PurseH],o[PurseOut];}PurseCache;
typedef struct{float z,c[Curves];}PurseCurve; // z: ln odds at b = 0, -99 for a dead board
static inline void purseBasis(float b,float*f,float*d){static const float at[4]={.5f,1.5f,3.5f,7};f[0]=b;d[0]=1;for(int i=0;i<4;i++){float r=b/at[i],k=1/sqrtf(1+r*r);f[i+1]=b*k;d[i+1]=k*k*k;}f[5]=b*b/(b+4);d[5]=b*(b+8)/((b+4)*(b+4));}
static inline float purseSoft(float o){return o>15?o:logf(1+expf(o));}
static inline __attribute__((always_inline)) void purseLayer(int n,int m,const float*restrict x,const float*restrict w,float*restrict z){memcpy(z,w+n*m,m*sizeof*z);for(int i=0;i<n;i++){
#pragma omp simd
 for(int j=0;j<m;j++)z[j]+=x[i]*w[i*m+j];}}
// f: the 64 numbers, scaled already. n: pieces to come after the board. Not for a dead board
static void purseChance(const Purse*d,const float*f,float lnq,int n,PurseCurve*v,PurseCache*k){PurseCache own;if(!k)k=&own;
 memcpy(k->x,f,64*sizeof(float));k->x[64]=lnq/4+1;k->x[65]=n/50.f-1;k->x[66]=8.f/n;
 purseLayer(PurseIn,PurseH,k->x,d->a[0],k->h1);for(int j=0;j<PurseH;j++)k->h1[j]/=1+fabsf(k->h1[j]);
 purseLayer(PurseH,PurseH,k->h1,d->b[0],k->h2);for(int j=0;j<PurseH;j++)k->h2[j]/=1+fabsf(k->h2[j]);
 purseLayer(PurseH,PurseOut,k->h2,d->o[0],k->o);float q=fminf(expf(lnq),.9999f);v->z=lnq-logf(1-q)+k->o[Curves];for(int j=0;j<Curves;j++)v->c[j]=purseSoft(k->o[j]);}
static void purseLast(int w,PurseCurve*v){memset(v,0,sizeof*v);v->z=w==0?-99:w==4?14:logf(w/(4.f-w));if(w>0&&w<4)v->c[0]=4/sqrtf(w*(4-w));} // three to come, w of the four types work: all that's left goes on the third from last, exactly
static inline float purseAt(const PurseCurve*c,const float*f){float z=c->z;for(int j=0;j<Curves;j++)z+=c->c[j]*f[j];return z;}
static float purseTry(const PurseCurve*c,float B,float*restrict x,float*restrict p,int rounds,float*won){ // from the x given
 float m=0,C[Curves][7],Z[7],v[7],l[7],f[Curves],d[Curves];for(int i=0;i<7;i++){Z[i]=c[i].z;for(int j=0;j<Curves;j++)C[j][i]=c[i].z<-90?0:c[i].c[j];m+=x[i]*x[i]/7;}
 for(int n=0;;n++){float bb=sqrtf(fmaxf(B*1e-6f,B-m)),top=-1e9f,sum=0,e=0,el=0,rate=0,mean=0,z[7],s[7];purseBasis(bb,f,d);
  for(int i=0;i<7;i++)top=fmaxf(top,x[i]);
#pragma omp simd reduction(+:sum)
  for(int i=0;i<7;i++){p[i]=expf(x[i]-top);sum+=p[i];}
#pragma omp simd reduction(+:e,el,rate)
  for(int i=0;i<7;i++){p[i]/=sum;float y=Z[i],g=0;for(int j=0;j<Curves;j++)y+=C[j][i]*f[j],g+=C[j][i]*d[j];y=fmaxf(-60,fminf(60,y));v[i]=1/(1+expf(-y));l[i]=1/(1+expf(y));e+=p[i]*v[i];el+=p[i]*l[i];rate+=p[i]*v[i]*l[i]*g;}
  if(n==rounds){*won=e;return m;}
  rate=fmaxf(rate/(2*bb),1e-20f);for(int i=0;i<7;i++)mean+=(z[i]=fmaxf(-12,fminf(12,7*p[i]*(e>.5f?el-l[i]:v[i]-e)/(2*rate))))/7;
  float k=n<rounds*3/5?.5f:.25f;m=0;for(int i=0;i<7;i++)x[i]+=k*(z[i]-mean-x[i]),m+=x[i]*x[i]/7;
  if(m>B){k=sqrtf(B/m);for(int i=0;i<7;i++)x[i]*=k;m=B;}(void)s;}}
// Seven curves and the purse. Gives the xs and their odds p, returns the push spent. Two starts, from no push and from the best piece ahead; the better one counts
static float purseDeal(const PurseCurve*c,float B,float*restrict x,float*restrict p,int rounds){memset(x,0,7*sizeof*x);for(int i=0;i<7;i++)p[i]=1/7.f;if(!(B>1e-9f))return 0;
 float a,b,m=purseTry(c,B,x,p,rounds,&a),y[7],q[7],f[Curves],d[Curves],n=0;int best=0;purseBasis(sqrtf(B)*.9f,f,d);for(int i=1;i<7;i++)if(purseAt(c+i,f)>purseAt(c+best,f))best=i;
 float s=fminf(2.5f,sqrtf(B/2));for(int i=0;i<7;i++)y[i]=i==best?s*6/7:-s/7;n=purseTry(c,B,y,q,rounds,&b);if(b>a*1.00001f){memcpy(x,y,sizeof y);memcpy(p,q,sizeof q);return n;}return m;}
static int purseRead(Purse*d,const char*f){FILE*g=fopen(f,"rb");int ok=g&&fread(d,sizeof*d,1,g)==1;if(g)fclose(g);return ok;}
