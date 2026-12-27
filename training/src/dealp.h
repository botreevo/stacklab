/* The trained dealer for hunts with a price on unlikely luck, as well as dealv.h's same push for every hunt. One network for every level and every price.
   A hunt starts with a purse of 100 x (.0425 x level)^2, and a deal spends the mean of x^2 over the seven. b is the square root of what's left. Unlikeliness is the sum of p ln(7p), the log odds of the pieces against a fair deal, on average.
   W(board, b, price) is the chance of a ten less price x the unlikeliness still to come, when the rest is dealt by this same dealer. A deal is the x that makes most of  sum of odds x W(what's left once x is paid for) - price x its own unlikeliness.
   Found by repeating x = p (W - its average + price x the average of x by p) / (2/7 x what a little more in the purse is worth + price x p). With no price that's dealv.h's rule. With no limit on push it's x = W / price.
   Below level 0 the dealer wants no ten: least of the chance + price/100 x unlikeliness, because about 1 fair hunt in 100 makes a ten, so there's a hundredth as much at stake.
   Files of 1,142 numbers price another way (pStakes). Below 0 the price is 30 x price x the even average of the seven boards' own chances, a share of what's left to lose: a fixed one soon outweighs that, and then no push is spent. Above 0 it's part each, (1 - share) x price + share x 30 x price x that average. The share is the level's too (pShare), and the network's last input.
   At level 0 there's nothing to spend, so the deal is even at any price. The form of W is V's in dealv.h. In: its four numbers, the price, how full the board is, and whether only one Tetris is left to make, as the chance is exact then near the end and too hopeful when there are two. Trained by src/dealptrain.c */
#pragma once
#include "dealv.h"
#include <stdint.h>
enum{PIn=8,PHide=24};
typedef struct{float a[PIn+1][PHide],b[PHide+1][PHide],o[PHide+1][VOut],stakes;}DealP; // the last row of each is the bias
typedef struct{float x[PIn],h1[PHide],h2[PHide],o[VOut];}PCache;
typedef struct{float z,c[VC],q;int last;}PCurve; // q: what price is multiplied by, on average over the seven. last: three to come, how many of the four types work, plus 1; 0 before that
static int pStakes;static __thread float pShare;
static inline float pOwn(float q,int sign){return !pStakes?sign<0?.01f:1:sign<0?30*q:1-pShare+30*pShare*q;}
static inline float pPrice(float price,float stake){return fmaxf(price*stake,1e-30f);}
static inline float pStake(const PCurve*c){float q=0;for(int i=0;i<7;i++)q+=c[i].q/7;return q;} // for a deal
static inline void pLayer(int n,int m,const float*restrict x,const float*restrict w,float*restrict z){memcpy(z,w+n*m,m*sizeof*z);for(int i=0;i<n;i++)for(int j=0;j<m;j++)z[j]+=x[i]*w[i*m+j];}
// make: Tetrises still to make. lnq: ln of the chance, 12.25 x the network's and at most 1. n: pieces to come after the board, over 3. Not for a dead board
static void pCurve(const DealP*d,float lnq,int n,int make,float price,int sign,PCurve*v,PCache*k){PCache own;if(!k)k=&own;k->x[0]=lnq/4+1;k->x[1]=n/50.f-1;k->x[2]=8.f/n;k->x[3]=logf(n)-3;k->x[4]=logf(price)/2+1;k->x[5]=make==1;k->x[6]=make-n/10.f-1;k->x[7]=pStakes&&sign>0?pShare:0;
 pLayer(PIn,PHide,k->x,d->a[0],k->h1);for(int j=0;j<PHide;j++)k->h1[j]/=1+fabsf(k->h1[j]);pLayer(PHide,PHide,k->h1,d->b[0],k->h2);for(int j=0;j<PHide;j++)k->h2[j]/=1+fabsf(k->h2[j]);pLayer(PHide,VOut,k->h2,d->o[0],k->o);
 float q=fminf(expf(lnq),.9999f);v->z=lnq-logf(1-q)+k->o[0];const float*o=k->o+1+(sign<0?VC:0);v->last=0;v->q=pOwn(q,sign);for(int j=0;j<VC;j++)v->c[j]=sign*vSoft(o[j]);}
static inline void pDead(int sign,PCurve*v){memset(v,0,sizeof*v);v->z=-99;v->q=pOwn(0,sign);}
static inline void pLast(int w,int sign,PCurve*v){memset(v,0,sizeof*v);v->last=w+1;v->q=pOwn(w/4.f,sign);}
// Third from last, exactly: the types that work are y ahead of the others in log odds. The price alone wants y = 1/price, and b allows so much
static inline float pGap(int w,float b,float price,int sign){return w<1||w>3?0:sign*fminf(1/pPrice(price,pOwn(w/4.f,sign)),4*b/sqrtf(w*(4-w)));}
static float pLastW(int w,float b,float price,int sign,float*miss,float*slope){*slope=0;if(w<1||w>3){*miss=w==0;return w>0;}
 float P=pPrice(price,pOwn(w/4.f,sign)),r=4/sqrtf(w*(4-w)),y=pGap(w,b,price,sign),o=(4-w)/(float)w*expf(-y),p=1/(1+o),m=o/(1+o),kl=p*logf(4*p/w)+(m>0?m*logf(4*m/(4-w)):0);if(b*r<1/P)*slope=sign*r*p*m*(1-P*fabsf(y));*miss=m+sign*P*kl;return p-sign*P*kl;}
static float pWorth(const PCurve*c,const float*f,const float*d,float b,float price,int sign,float*miss,float*slope){ // W, 1 - W and the slope by b
 if(c->last)return pLastW(c->last-1,b,price,sign,miss,slope);float z=c->z,g=0;for(int j=0;j<VC;j++)z+=c->c[j]*f[j],g+=c->c[j]*d[j];z=fmaxf(-60,fminf(60,z));float v=1/(1+expf(-z));*miss=1/(1+expf(z));*slope=c->z<-90?0:g*v**miss;return v;}
// From the x given. unit: chances below 0 can be a billionth, and a is measured against them. a, 2/7 x what a little more in the purse is worth, is halved in on (16 times), as it jumps about when a deal wants nearly all of the purse
static float pTry(const PCurve*c,float B,float price,int sign,float*restrict x,float*restrict p,int rounds,float*won,float*luck){
 float stake=pStake(c),unit=pStakes&&sign<0?fmaxf(stake,1e-30f):1,P=pPrice(price,stake),m,lo=-20,hi=6,f[VC],d[VC],v[7],l[7],g[7],best=-1e9f,keep[7],kept[7],spent=0;
 for(int n=0;n<17;n++){float at=(lo+hi)/2,a=expf(at)*unit,bb=0,rate=0;
  for(int r=0;;r++){m=vCost(x,0);float fit=m>B*.99999f?sqrtf(B*.99999f/m):1,top=-1e9f,sum=0,e=0,el=0,ax=0,mean=0,z[7];if(r==rounds&&fit<1){for(int i=0;i<7;i++)x[i]*=fit;m=vCost(x,0);}bb=sqrtf(fmaxf(B*1e-6f,B-m));vBasis(bb,f,d);rate=0;
   for(int i=0;i<7;i++)top=fmaxf(top,x[i]);for(int i=0;i<7;i++)sum+=p[i]=expf(x[i]-top);
   for(int i=0;i<7;i++){p[i]/=sum;v[i]=pWorth(c+i,f,d,bb,price,sign,l+i,g+i);e+=p[i]*v[i];el+=p[i]*l[i];rate+=p[i]*g[i];ax+=p[i]*x[i];}
   if(r==rounds){float kl=fmaxf(0,ax-top-logf(sum/7)),w=(sign>0&&e>.5f?1-el:sign*e)-P*kl;if(w>best){best=w;spent=m;*luck=kl;memcpy(keep,x,sizeof keep);memcpy(kept,p,sizeof kept);}if(fit<1||2/7.f*sign*rate/(2*bb)>a)lo=at;else hi=at;break;}
   for(int i=0;i<7;i++)mean+=(z[i]=fmaxf(-20,fminf(20,p[i]*(sign*(e>.5f?el-l[i]:v[i]-e)+P*ax)/(a+P*p[i]))))/7;
   for(int i=0;i<7;i++)x[i]+=.6f*(z[i]-mean-x[i]);}}
 memcpy(x,keep,sizeof keep);memcpy(p,kept,sizeof kept);*won=best;return spent;}
// The xs, their odds p and the unlikeliness, on average. Returns the push spent. Two starts, from no push and from the best piece ahead (below 0 the worst)
static float pDeal(const PCurve*c,float B,float price,int sign,float*restrict x,float*restrict p,int rounds,float*luck){memset(x,0,7*sizeof*x);for(int i=0;i<7;i++)p[i]=1/7.f;*luck=0;if(!(B>1e-9f))return 0;
 float a,b,la,lb,y[7],q[7],f[VC],d[VC],r=sqrtf(B)*.9f,s=fminf(2.5f,sqrtf(B/2)),m=pTry(c,B,price,sign,x,p,rounds,&a,&la),n,miss,slope,top=-1e9f;int best=0;vBasis(r,f,d);
 for(int i=0;i<7;i++){float v=sign*pWorth(c+i,f,d,r,price,sign,&miss,&slope);if(v>top)top=v,best=i;}
 for(int i=0;i<7;i++)y[i]=i==best?s*6/7:-s/7;n=pTry(c,B,price,sign,y,q,rounds,&b,&lb);if(b>a+1e-6f*fabsf(a)){memcpy(x,y,sizeof y);memcpy(p,q,sizeof q);*luck=lb;return n;}*luck=la;return m;}
static int pRead(DealP*d,const char*f){static float w[1143];FILE*g=fopen(f,"rb");int n=g?fread(w,4,1143,g):0;if(g)fclose(g);pStakes=n>1117;d->stakes=pStakes;if(n==1142){memcpy(d,w,4*n);return 1;}if(n!=1117&&n!=1118)return 0; // older files have no share
 memset(d->a,0,sizeof d->a);memcpy(d->a,w,7*sizeof*d->a);memcpy(d->a[PIn],w+7*PHide,sizeof*d->a);memcpy(d->b,w+8*PHide,sizeof d->b+sizeof d->o);return 1;}
// Practice hunts: a price of its own for each, by its number u from 0 to 1. .01 to 1, even on a log scale
static inline float pPractice(double u){return .01f*powf(100,u);}
// Practice hunts from 3,130,000 on: 2 in 5 have no share, the rest any
static inline uint64_t pMix(uint64_t z){z+=0x9e3779b97f4a7c15ull;z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;return z^z>>31;}
static inline float pPartOf(int game){float u=(pMix(game+0x54a4eull)>>40)*0x1p-24f;return fmaxf(0,(u-.4f)/.6f);}
