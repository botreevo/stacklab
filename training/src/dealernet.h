/* The trained dealer for hunts: the approved rule, with the chance of a ten under luck in place of the chance when the rest is dealt evenly.
   P_L(board) is the chance of a ten when all that's still to come is dealt at level L by this same dealer, and the usual player, who's blind to luck, plays. ln odds of P_L = ln odds of the ten network's own chance + a correction by a small network, times L / (L + 3). So at level 0 it's the network's own chance.
   x = strength x ln P_L less the seven's average, none below a thousandth of the best (kind 0), or x = strength x P_L less the average (kind 1). Odds: softmax(x). The strength is one smooth curve of the level, set so that the push is .0425 x level.
   Third from last as in the approved design: four types can come, w of them work, worths 1 and .001 (kind 0) or 1 and 0. A dead board is worth 0.
   In: the ten network's last hidden layer (c->sum, 64 numbers), scaled; ln of its chance; pieces to come; the level. Two layers with x / (1 + |x|). Outputs 1 and 2, the push and the choices still to come, only serve training. */
#pragma once
#include <math.h>
#include <stdio.h>
#include <string.h>
enum{DealIn=69,DealH=32,DealOut=3,Terms=6};
typedef struct{float kind,mean[64],scale[64],a[DealIn+1][DealH],b[DealH+1][DealH],o[DealH+1][DealOut],strength[Terms];}Dealer;
typedef struct{float x[DealIn],h1[DealH],h2[DealH],o[DealOut],fade,p,m,n;}DealCache;
static inline float dealSquare(float level){float p=.0425f*level;return p*p;}
static inline void dealTerms(float level,float*t){float x=(logf(level)-1)/2;t[0]=1;for(int i=1;i<Terms;i++)t[i]=t[i-1]*x;}
static inline float dealStrength(const Dealer*d,float level){float t[Terms],s=0;dealTerms(level,t);for(int i=0;i<Terms;i++)s+=d->strength[i]*t[i];return expf(s);}
static inline __attribute__((always_inline)) void dealLayer(int n,int m,const float*restrict x,const float*restrict w,float*restrict z){memcpy(z,w+n*m,m*sizeof*z);for(int i=0;i<n;i++){
#pragma omp simd
 for(int j=0;j<m;j++)z[j]+=x[i]*w[i*m+j];}}
// P_L. f: the 64 numbers, scaled already. n: pieces to come after the board, over 3. Not for a dead board
static float dealChance(const Dealer*d,const float*f,float lnq,int n,float level,DealCache*c){
 memcpy(c->x,f,64*sizeof(float));float*x=c->x+64;x[0]=lnq/4+1;x[1]=n/50.f-1;x[2]=8.f/n;x[3]=level/10-1;x[4]=(logf(level)-1)/2;
 dealLayer(DealIn,DealH,c->x,d->a[0],c->h1);for(int j=0;j<DealH;j++)c->h1[j]/=1+fabsf(c->h1[j]);
 dealLayer(DealH,DealH,c->h1,d->b[0],c->h2);for(int j=0;j<DealH;j++)c->h2[j]/=1+fabsf(c->h2[j]);
 dealLayer(DealH,DealOut,c->h2,d->o[0],c->o);
 float q=fminf(expf(lnq),.9999f),z=lnq-logf(1-q)+(c->fade=5*level/(level+3))*c->o[0];c->p=1/(1+expf(-z));c->m=dealSquare(level)*(n-2)*expf(fmaxf(-8,fminf(6,c->o[1])));c->n=(n-2)*(.7f+c->o[2]);return c->p;}
static float dealLast(const Dealer*d,int w,float s,float*gap,float*push){float y=*gap=d->kind?s:6.907755f*s;*push=y*y*w*(4-w)/16.f;return w?w/(w+(4-w)*expf(-y)):0;} // third from last, w of four working: the chance once it's dealt, how far apart the xs are, the push
// The xs for seven chances, their odds p, and the push
static float dealOdds(const Dealer*d,const float*restrict u,float s,float*restrict x,float*restrict p){
 float top=0,mean=0,ms=0,sum=0;for(int i=0;i<7;i++)top=fmaxf(top,u[i]);
 for(int i=0;i<7;i++)mean+=(x[i]=d->kind?s*u[i]:s*logf(fmaxf(u[i]/top,.001f)))/7;
 for(int i=0;i<7;i++){p[i]=expf(x[i]-(d->kind?s*top:0));sum+=p[i];x[i]-=mean;ms+=x[i]*x[i]/7;}for(int i=0;i<7;i++)p[i]/=sum;return ms;}
static int dealRead(Dealer*d,const char*f){FILE*g=fopen(f,"rb");int ok=g&&fread(d,sizeof*d,1,g)==1;if(g)fclose(g);return ok;}
// A deal kept for training: the seven boards after each piece's best landing, then the board itself. lnq: ln of the network's chance, -99 if none. With 4 to come it's ln(types that then work / 4), exact
// piece came with these odds. The next deal's own board is where the player really put it, which may not be the best landing by the network alone
// purse: the push left before this deal, for pursenet.h, -1 if it was dealt by another rule
typedef struct{int game;short left,piece;float odds,purse,lnq[8];_Float16 f[8][64];}Deal;
