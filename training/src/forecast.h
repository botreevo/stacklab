/* How many Tetrises will this player make in the pieces still to come? The chance of each number, from the player's own
   network: its two hidden layers for the board and the clock go through one more hidden layer to 35 numbers, 0 to 34 Tetrises.
   And what luck z makes of that: see src/forecast.c. Include after zen.c or both.c, built in the player's shape (SPATIAL=1).
   A player with no such layers (SPATIAL=0) borrows another network's: FEATURES is src/features.c built in that one's shape,
   16/24/16/64, and FEATURES_MODEL its weights. The forecast is still of this player's games. */
#pragma once
#include "budget.h"
#include "slips.h"
#if SPATIAL
enum {Most=34,FIn=2*D+INPUTS+1,FHid=128};
#else
#include <dlfcn.h>
enum {Most=34,FIn=2*64+16+1,FHid=128};
static void mul(int n,int m,int stride,const float *x,const float *w,float *z){
 for(int i=0;i<n;i++)
#pragma omp simd
  for(int j=0;j<m;j++)z[j]+=x[i*stride]*w[i*m+j];
}
#endif
typedef struct {float mean[FIn],scale[FIn],in[FIn+1][FHid],out[FHid+1][Most+1];} Forecast;
typedef struct {float x[FIn],h[FHid],p[Most+1];} ForecastCache;
#if SPATIAL
static void forecastInputs(Board b,int left,float *x){ // b with `left` pieces still to come, at least 1
 b.horizon=left;b.finished=0;Cache c;x[FIn-1]=cached(&b,&s.target,&c);memcpy(x,c.h,sizeof c.h);memcpy(x+D,c.sum,sizeof c.sum);memcpy(x+2*D,basis[left],INPUTS*sizeof(float));
}
#else
static void forecastInputs(Board b,int left,float *x){
 static int (*look)(const uint16_t*,int,float*);
 if(!look){
  void *lib=dlopen(getenv("FEATURES"),RTLD_NOW|RTLD_LOCAL);if(!lib){fprintf(stderr,"%s\n",dlerror());exit(1);}
  ((void(*)(const char*))dlsym(lib,"featuresOpen"))(getenv("FEATURES_MODEL"));look=(int(*)(const uint16_t*,int,float*))dlsym(lib,"featuresLook");
 }
 int n=look(b.rows,left,x);assert(n==FIn);
}
#endif
static void forecastRun(const Forecast *f,ForecastCache *c){ // from the inputs in c->x, already scaled, to the chances in c->p
 memcpy(c->h,f->in[FIn],sizeof c->h);mul(FIn,FHid,1,c->x,(const float*)f->in,c->h);
 for(int j=0;j<FHid;j++)c->h[j]=c->h[j]>0?c->h[j]:.05f*c->h[j];
 memcpy(c->p,f->out[FHid],sizeof c->p);mul(FHid,Most+1,1,c->h,(const float*)f->out,c->p);
 float top=-INFINITY,sum=0;for(int k=0;k<=Most;k++)top=fmaxf(top,c->p[k]);for(int k=0;k<=Most;k++)sum+=c->p[k]=expf(c->p[k]-top);for(int k=0;k<=Most;k++)c->p[k]/=sum;
}
static void forecastBoard(const Forecast *f,const Board *b,int left,ForecastCache *c){
 forecastInputs(*b,left,c->x);for(int i=0;i<FIn;i++)c->x[i]=(c->x[i]-f->mean[i])*f->scale[i];forecastRun(f,c);
}
/* The rarity of a final number of Tetrises among the player's races of one length at even odds, as a bell-curve number u: ties are
   split at random, so T is a stretch of the curve and u is anywhere in it. luckWeights gives E[exp(z u)] over the stretch of
   each T, scaled so that its average over the even-odds races is 1. Dealing piece i in proportion to E[weight | i] gives the
   even-odds races reweighted by exp(z u), whose u is centred on z with a spread of 1.
   TABLE lines are: length,tetrises,races. */
static double tail(double x){return .5*erfc(-x/M_SQRT2);}
static double under(double p){double a=-12,b=12;for(int i=0;i<80;i++){double m=(a+b)/2;if(tail(m)<p)a=m;else b=m;}return (a+b)/2;}
static void luckWeights(const char *path,int length,double z,double *w){
 double n[Most+1]={0},all=0;FILE *f=fopen(path,"r");assert(f);int l,t;double c;while(fscanf(f,"%d,%d,%lf",&l,&t,&c)==3)if(l==length){assert(t<=Most);n[t]+=c;all+=c;}fclose(f);assert(all);
 double below=0;
 for(int k=0;k<=Most;k++){
  n[k]+=.01;all+=.01; // a number never seen still has a place on the curve
 }
 for(int k=0;k<=Most;k++){double p=n[k]/all,a=under(below),b=under(fmin(1,below+p));if(!k)a=-40;if(k==Most)b=40;w[k]=(tail(b-z)-tail(a-z))/p;below+=p;}
}
// What the same ranking makes of T itself: the average u over its stretch, 0 on average over the player's races.
static void luckPlaces(const char *path,int length,double *place){
 enum {Steps=1000};static double at[Most+1];double w[Most+1],h=1./Steps;luckWeights(path,length,h,w);luckWeights(path,length,-h,at);for(int k=0;k<=Most;k++)place[k]=(w[k]-at[k])/(2*h);
}
/* The average weight over how the race can go on from piece q, on b with `left` pieces to come after it and `made` Tetrises
   already: what luck deals q in proportion to. A player that slips (slips.h) with chance `lapse` lands elsewhere that often. */
static double landedWorth(const Forecast *f,Board a,int left,int made,const double *w){
 int t=made+(!a.finished&&a.linesCleared==4);double m=0;if(a.finished||!left)return w[t<Most?t:Most];
 ForecastCache c;a.score=a.linesCleared=a.tetrises=0;forecastBoard(f,&a,left,&c);for(int k=0;k<=Most;k++)m+=c.p[k]*w[t+k<Most?t+k:Most];return m;
}
static double luckWorth(const Forecast *f,Board b,int q,int left,int made,const double *w,double lapse){
 Board a=move(b,q,left),near[MAXC];double m=landedWorth(f,a,left,made,w),off=0;if(!lapse||a.finished)return m;
 int n=nearLandings(&b,q,&a,near);if(!n)return m;for(int i=0;i<n;i++)off+=landedWorth(f,near[i],left,made,w)/n;return (1-lapse)*m+lapse*off;
}
