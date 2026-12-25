/* Trains the dealer of pursenet.h: pursetrain OUT STEPS SEED FILE...     FILE: deals kept by pushten.c (KEEP), whatever dealt them. From random weights, or FROM=file. STEPS=0 writes just the start.
   A step: 1,024 kept deals, each with a purse: b from 0 to 9.4 with small ones more often, or, for three in four of those this rule dealt itself (OWN=.75), about what was really left. The boards it reaches with little left are ones it picked, and picking favours what V overrates. Trained on any board with any purse, it never finds out. V for a board should be the sum over the seven pieces of the odds this dealer gives x V after it with what's then left, by a copy that follows slowly (SLOW=.005). The copy deals too, so the estimate feeds back into itself. Exact with three pieces to come.
   Half of the deals are any kept ones, half have the end of the hunt more often: pieces to come even on a log scale. An error with 4 to 6 to come reaches everything before it.
   It works back from the end of the hunt over the first 60% of the steps (not with FROM), a quarter of the deals from the last 8 pieces it has got to.
   The seven boards are after the network's own best landing, but the player searches. What that gains or loses is seen on the piece that really came, and counts by its odds here over its odds then, 20 at most.
   BLIND=1: without the 64 numbers. LR=.001 at first, a tenth of it at the end.
   Build: gcc -O3 -march=native -ffast-math -fopenmp src/pursetrain.c -lm */
#include "dealernet.h"
#include "pursenet.h"
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <omp.h>
static uint64_t mix(uint64_t z){z+=0x9e3779b97f4a7c15ull;z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;return z^z>>31;}
static float unit(uint64_t z){return (mix(z)>>40)*0x1p-24f;}
enum{Skip=128,Weights=sizeof(Purse)/4-Skip,Batch=1024,Threads=4};
static Purse now,slow;static float m1[Weights],m2[Weights],grad[Threads][Skip+Weights];static Deal*deals;static long count;
static void scaled(const Deal*d,int i,float*f){for(int j=0;j<64;j++)f[j]=((float)d->f[i][j]-now.mean[j])*now.scale[j];}
static float chance(const PurseCurve*c,float b){float f[Curves],g[Curves];if(c->z<-90)return 0;purseBasis(b,f,g);return 1/(1+expf(-purseAt(c,f)));}
static float aim(const Deal*d,float b,float*plain){ // for the board before this deal, by the slow copy. plain: without what the search adds
 PurseCurve c[7],on;float x[7],p[7],f[64],t=0;for(int q=0;q<7;q++){if(d->lnq[q]<-90){c[q].z=-99;continue;}if(d->left==4){purseLast(lroundf(4*expf(d->lnq[q])),c+q);continue;}scaled(d,q,f);purseChance(&slow,f,d->lnq[q],d->left-1,c+q,0);}
 float m=purseDeal(c,b*b,x,p,30),bb=sqrtf(fmaxf(0,b*b-m));for(int q=0;q<7;q++)t+=p[q]*chance(c+q,bb);if(plain)*plain=t;
 if(d->left>4){int k=d->piece;float v=0;if(d+1<deals+count&&d[1].game==d->game&&d[1].left==d->left-1){scaled(d+1,7,f);purseChance(&slow,f,d[1].lnq[7],d->left-1,&on,0);v=chance(&on,bb);}t+=fminf(p[k]/d->odds,20)*(v-chance(c+k,bb));} // may be below 0 or above 1: cut to size, it came out too hopeful
 return t;}
static void back(const Purse*d,const PurseCache*c,const float*dz,Purse*g){
 float e2[PurseH],e1[PurseH]={0};for(int j=0;j<PurseH;j++){float s=0;for(int k=0;k<PurseOut;k++)s+=dz[k]*d->o[j][k],g->o[j][k]+=dz[k]*c->h2[j];float a=1-fabsf(c->h2[j]);e2[j]=s*a*a;}for(int k=0;k<PurseOut;k++)g->o[PurseH][k]+=dz[k];
 for(int i=0;i<PurseH;i++){float s=0;
#pragma omp simd reduction(+:s)
  for(int j=0;j<PurseH;j++){s+=e2[j]*d->b[i][j];g->b[i][j]+=e2[j]*c->h1[i];}
  float a=1-fabsf(c->h1[i]);e1[i]=s*a*a;}
 for(int j=0;j<PurseH;j++)g->b[PurseH][j]+=e2[j],g->a[PurseIn][j]+=e1[j];
 for(int i=0;i<PurseIn;i++)
#pragma omp simd
  for(int j=0;j<PurseH;j++)g->a[i][j]+=e1[j]*c->x[i];}
static int*order;static long upto[102];
static void start(PurseCurve*c){static Deal*d;if(!d)for(d=deals;d->left!=100;d++);float f[64];scaled(d,7,f);purseChance(&now,f,d->lnq[7],100,c,0);}
int main(int argc,char**argv){
 assert(argc>4);long steps=atol(argv[2]),seed=atol(argv[3]);float lr=getenv("LR")?atof(getenv("LR")):.001f,follow=getenv("SLOW")?atof(getenv("SLOW")):.005f,own=getenv("OWN")?atof(getenv("OWN")):.75f;int from=getenv("FROM")!=0;
 for(int i=4;i<argc;i++){FILE*f=fopen(argv[i],"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f)/sizeof(Deal);rewind(f);deals=realloc(deals,(count+n)*sizeof(Deal));assert(deals&&fread(deals+count,sizeof(Deal),n,f)==(size_t)n);fclose(f);count+=n;}
 float*w=now.a[0],*v=slow.a[0];if(from)assert(purseRead(&now,getenv("FROM")));else{
  double a[64]={0},b[64]={0};long n=0;for(long i=0;i<count;i+=7,n++)for(int j=0;j<64;j++){double z=deals[i].f[7][j];a[j]+=z;b[j]+=z*z;}
  for(int j=0;j<64;j++){double z=b[j]/n-a[j]*a[j]/n/n;now.mean[j]=a[j]/n;now.scale[j]=getenv("BLIND")?0:fmin(10,1/sqrt(z+1e-9));}
  for(int i=0;i<PurseIn*PurseH;i++)now.a[i/PurseH][i%PurseH]=(unit(seed*1000003+i)*2-1)*sqrtf(3.f/PurseIn);for(int i=0;i<PurseH*PurseH;i++)now.b[i/PurseH][i%PurseH]=(unit(seed*1000003+99999+i)*2-1)*sqrtf(6.f/PurseH);for(int j=0;j<Curves;j++)now.o[PurseH][j]=-1;}
 slow=now;omp_set_num_threads(Threads);double t0=omp_get_wtime(),seen=0;printf("%ld deals, %d weights\n",count,Weights);
 order=malloc(count*sizeof*order);for(int h=0;h<=100;h++){long n=h?upto[h-1]:0;if(h>3)for(long i=0;i<count;i++)if(deals[i].left==h)order[n++]=i;upto[h]=n;}
 for(long s=1;s<=steps;s++){int far=from?100:4+(int)(96*fminf(1,s/(.6f*steps))),near=far>12?far-8:3;
  memset(grad,0,sizeof grad);float rate=lr*powf(.1f,(float)s/steps);double miss=0;
#pragma omp parallel for schedule(dynamic,32) reduction(+:miss)
  for(int i=0;i<Batch;i++){uint64_t z=mix(seed*7919+s*Batch+i);int at=0;if(i%4==1&&far<100)at=near+1+z%(far-near);else if(i%2)at=4*powf((far+.99f)/4,unit(z+2));const Deal*d=deals+order[at?upto[at-1]+z/128%(upto[at]-upto[at-1]):z%upto[far]];float b=d->purse>0&&unit(z+3)<own?fminf(9.4f,sqrtf(d->purse)*expf(.2f*(unit(z+1)+unit(z+4)-1))):9.4f*powf(unit(z+1),1.5f),f[64],h[Curves],g[PurseOut];
   float t=aim(d,b,0);PurseCurve c;PurseCache k;scaled(d,7,f);purseChance(&now,f,d->lnq[7],d->left,&c,&k);float p=chance(&c,b),P=1/(1+expf(4.8f-2.4f*b)),e=(p-t)/(P*(1-P)+.01f)/(1+b); // the weight goes by b alone, about the spread of V at the start of a hunt. By p itself, V came out too high on average
   purseBasis(b,h,g);for(int j=0;j<Curves;j++)g[j]=fmaxf(-100,fminf(100,e))*h[j]/(1+expf(-k.o[j]))/Batch;g[Curves]=fmaxf(-100,fminf(100,e))/Batch;
   back(&now,&k,g,(Purse*)grad[omp_get_thread_num()]);miss+=(p-t)*(p-t);}
  float c1=1/(1-powf(.9f,s)),c2=1/(1-powf(.999f,s));
  for(int i=0;i<Weights;i++){float g=0;for(int t=0;t<Threads;t++)g+=grad[t][Skip+i];m1[i]=.9f*m1[i]+.1f*g;m2[i]=.999f*m2[i]+.001f*g*g;w[i]-=rate*m1[i]*c1/(sqrtf(m2[i]*c2)+1e-8f);}
  float fast=fmaxf(follow,1.f/(s+1));for(int i=0;i<Weights;i++)v[i]+=fast*(w[i]-v[i]);seen+=miss/Batch;
  if(s%(steps/8)==0){long n=steps/8;PurseCurve c;start(&c);printf("%ld %.0f s, rms miss %.4f, tens %%:",s,omp_get_wtime()-t0,sqrt(seen/n));seen=0;for(int l=0;l<=20;l+=l<2?1:l<3?1:l<5?2:5)printf("  +%d %.2f",l,100*chance(&c,.425f*l));puts("");fflush(stdout);}}
 puts("V less its target (mean, rms; without what the search adds: rms), by pieces to come:");for(int l=1;l<=20;l+=l<2?4:l<6?5:10){printf("+%d's purse",l);for(int k=0;k<5;k++){int lo[]={3,10,25,50,75,100};double a=0,b=0,q=0,n=20000;for(int i=0;i<n;i++){const Deal*d=deals+order[upto[lo[k]]+mix(i)%(upto[lo[k+1]]-upto[lo[k]])];float f[64],y;PurseCurve c;float t=aim(d,.425f*l,&y);scaled(d,7,f);purseChance(&now,f,d->lnq[7],d->left,&c,0);double e=chance(&c,.425f*l),r=e-y;e-=t;a+=e;b+=e*e;q+=r*r;}printf("  %d-%d: %.4f %.4f %.4f",lo[k]+1,lo[k+1],a/n,sqrt(b/n),sqrt(q/n));}puts("");}
 FILE*f=fopen(argv[1],"wb");assert(f&&fwrite(&now,sizeof now,1,f)==1&&!fclose(f));}
