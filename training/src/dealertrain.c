/* Trains the dealer of dealernet.h: dealertrain OUT KIND STEPS SEED FILE...     KIND 0: by ln P_L, 1: by P_L. FILE: deals kept by pushten.c (KEEP). FROM=file goes on from another, else random weights with the last layer 0, which for KIND 0 is the approved design. STEPS=0 writes just that.
   A step: 1,024 kept deals, each at a level of its own from .5 to 22. P_L for a board should be the sum over the seven pieces of the odds this dealer gives each times P_L after it, by a copy that follows slowly (SLOW=.005). The copy deals too, so the estimate feeds back into itself. No price on push, and it waits for no luck: one set of hunts serves every level.
   It works back from the end of the hunt, where the chances are known, over the first 60% of the steps (not with FROM). The strength starts at what tools/selfdeal.py finds on paper and stays there; tools/dealerpush.py sets it from the push in real hunts. TURN=.003 moves it while training instead, by two more outputs, the push and the choices still to come at the empty board; that ran away for KIND 1.
   BLIND=1: without the 64 numbers, by the network's chance, pieces to come and level alone.
   LR=.001 at first, a tenth of it at the end.
   The seven boards are after the network's own best landing, but the player searches. What that gains is seen on the piece that really came, and counts by its odds here over its odds then.
   Build: gcc -O3 -march=native -ffast-math -fopenmp src/dealertrain.c -lm */
#include "dealernet.h"
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <omp.h>
static uint64_t mix(uint64_t z){z+=0x9e3779b97f4a7c15ull;z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;return z^z>>31;}
static float unit(uint64_t z){return (mix(z)>>40)*0x1p-24f;}
enum{Weights=((DealIn+1)+(DealH+1))*DealH+(DealH+1)*DealOut,Skip=129,Batch=1024,Threads=4};
static Dealer now,slow;static float m1[Weights],m2[Weights],grad[Threads][Skip+Weights+Terms];static Deal*deals;static long count;
static void scaled(const Deal*d,int i,float*f){for(int j=0;j<64;j++)f[j]=((float)d->f[i][j]-now.mean[j])*now.scale[j];}
typedef struct{float p,m,n;}Aim;
static Aim aim(const Deal*d,float level,float s){ // for the board before this deal, by the slow copy
 float u[7],m[7],n[7],x[7],p[7],f[64];DealCache c;Aim t={0};
 for(int q=0;q<7;q++){u[q]=m[q]=n[q]=0;if(d->lnq[q]<-90)continue;
  if(d->left==4){float gap;int w=lroundf(4*expf(d->lnq[q]));u[q]=dealLast(&slow,w,s,&gap,m+q);n[q]=w>0;continue;}
  scaled(d,q,f);u[q]=dealChance(&slow,f,d->lnq[q],d->left-1,level,&c);m[q]=c.m;n[q]=c.n;}
 t.m=dealOdds(&slow,u,s,x,p);t.n=1;for(int q=0;q<7;q++)t.p+=p[q]*u[q],t.m+=p[q]*m[q],t.n+=p[q]*n[q];
 if(d->left>4){int k=d->piece,on=d+1<deals+count&&d[1].game==d->game&&d[1].left==d->left-1;float v=0;if(on){scaled(d+1,7,f);v=dealChance(&slow,f,d[1].lnq[7],d->left-1,level,&c);}t.p=fmaxf(0,fminf(1,t.p+fminf(p[k]/d->odds,5)*(v-u[k])));} // what the player's search adds, seen on the piece that came
 return t;}
static void back(const Dealer*d,const DealCache*c,const float*dz,Dealer*g){
 float e2[DealH],e1[DealH]={0};for(int j=0;j<DealH;j++){float s=0;for(int k=0;k<DealOut;k++)s+=dz[k]*d->o[j][k],g->o[j][k]+=dz[k]*c->h2[j];float a=1-fabsf(c->h2[j]);e2[j]=s*a*a;}for(int k=0;k<DealOut;k++)g->o[DealH][k]+=dz[k];
 for(int i=0;i<DealH;i++){float s=0;
#pragma omp simd reduction(+:s)
  for(int j=0;j<DealH;j++){s+=e2[j]*d->b[i][j];g->b[i][j]+=e2[j]*c->h1[i];}
  float a=1-fabsf(c->h1[i]);e1[i]=s*a*a;}
 for(int j=0;j<DealH;j++)g->b[DealH][j]+=e2[j],g->a[DealIn][j]+=e1[j];
 for(int i=0;i<DealIn;i++)
#pragma omp simd
  for(int j=0;j<DealH;j++)g->a[i][j]+=e1[j]*c->x[i];}
static int*order;static long upto[102]; // the deals by pieces to come: order[0..upto[h]) have h or fewer
static void start(float level,DealCache*c){static Deal*d;if(!d)for(d=deals;d->left!=100;d++);float f[64];scaled(d,7,f);dealChance(&now,f,d->lnq[7],100,level,c);}
int main(int argc,char**argv){
 assert(argc>5&&sizeof(Dealer)==4*(Skip+Weights+Terms));long steps=atol(argv[3]),seed=atol(argv[4]);float lr=getenv("LR")?atof(getenv("LR")):.001f,turn=getenv("TURN")?atof(getenv("TURN")):0,follow=getenv("SLOW")?atof(getenv("SLOW")):.005f;
 for(int i=5;i<argc;i++){FILE*f=fopen(argv[i],"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f)/sizeof(Deal);rewind(f);deals=realloc(deals,(count+n)*sizeof(Deal));assert(deals&&fread(deals+count,sizeof(Deal),n,f)==(size_t)n);fclose(f);count+=n;}
 float*w=(float*)&now+Skip,*v=(float*)&slow+Skip;
 if(getenv("FROM"))assert(dealRead(&now,getenv("FROM"))&&now.kind==atoi(argv[2]));else{now.kind=atoi(argv[2]);
  double a[64]={0},b[64]={0};long n=0;for(long i=0;i<count;i+=7,n++)for(int j=0;j<64;j++){double z=deals[i].f[7][j];a[j]+=z;b[j]+=z*z;}
  for(int j=0;j<64;j++){double z=b[j]/n-a[j]*a[j]/n/n;now.mean[j]=a[j]/n;now.scale[j]=getenv("BLIND")?0:fmin(10,1/sqrt(z+1e-9));}
  for(int i=0;i<DealIn*DealH;i++)now.a[i/DealH][i%DealH]=(unit(seed*1000003+i)*2-1)*sqrtf(3.f/DealIn);for(int i=0;i<DealH*DealH;i++)now.b[i/DealH][i%DealH]=(unit(seed*1000003+99999+i)*2-1)*sqrtf(6.f/DealH);
  float*t=now.strength;if(now.kind)t[0]=.8704f,t[1]=.8923f,t[2]=-.0409f;else t[0]=-1.5498f,t[1]=1.9719f,t[2]=-.0543f;}
 slow=now;omp_set_num_threads(Threads);double t0=omp_get_wtime(),seen[3]={0};printf("%ld deals, %d weights\n",count,Weights);
 order=malloc(count*sizeof*order);for(int h=0;h<=100;h++){long n=h?upto[h-1]:0;if(h>3)for(long i=0;i<count;i++)if(deals[i].left==h)order[n++]=i;upto[h]=n;}
 for(long s=1;s<=steps;s++){int far=getenv("FROM")?100:4+(int)(96*fminf(1,s/(.6f*steps))),near=far>12?far-8:3; // half of them from the last 8 it has got back to
  memset(grad,0,sizeof grad);float rate=lr*powf(.1f,(float)s/steps);double miss[3]={0};
#pragma omp parallel for schedule(static) reduction(+:miss[:3])
  for(int i=0;i<Batch;i++){uint64_t z=mix(seed*7919+s*Batch+i);const Deal*d=deals+order[far<100&&i%2?upto[near]+z%(upto[far]-upto[near]):z%upto[far]];float level=.5f*powf(44,unit(z+1)),P2=dealSquare(level),f[64];
   Aim t=aim(d,level,dealStrength(&slow,level));DealCache c;scaled(d,7,f);dealChance(&now,f,d->lnq[7],d->left,level,&c);
   float e=(c.p-t.p)/(c.p+.01f),sm=P2*50+c.m,em=(c.m-t.m)/sm,en=(c.n-t.n)/50,g[3]; // the chance is judged by its share, down to about .01. No factor 1 - p in the slope: with it an estimate near 1 never came back
   g[0]=e*c.fade;g[1]=.1f*em*c.m/sm;g[2]=.1f*en*(d->left-2)/50;for(int j=0;j<3;j++)g[j]=fmaxf(-50,fminf(50,g[j]))/Batch;
   back(&now,&c,g,(Dealer*)grad[omp_get_thread_num()]);miss[0]+=e*e;miss[1]+=em*em;miss[2]+=en*en;}
  float c1=1/(1-powf(.9f,s)),c2=1/(1-powf(.999f,s));
  for(int i=0;i<Weights;i++){float g=0;for(int t=0;t<Threads;t++)g+=grad[t][Skip+i];m1[i]=.9f*m1[i]+.1f*g;m2[i]=.999f*m2[i]+.001f*g*g;w[i]-=rate*m1[i]*c1/(sqrtf(m2[i]*c2)+1e-8f);}
  float fast=fmaxf(follow,1.f/(s+1));for(int i=0;i<Weights;i++)v[i]+=fast*(w[i]-v[i]);
  if(turn>0&&far==100){float up[Terms]={0};for(int i=0;i<8;i++){float level=.5f*powf(44,(i+unit(mix(s)+7*i))/8),t[Terms];DealCache c;start(level,&c);float e=fmaxf(-1,fminf(1,logf(c.m/fmaxf(c.n,1)/dealSquare(level))));dealTerms(level,t);for(int j=0;j<Terms;j++)up[j]+=e*t[j]/8;}
   for(int j=0;j<Terms;j++)slow.strength[j]=now.strength[j]-=turn*rate/lr*up[j];}
  for(int j=0;j<3;j++)seen[j]+=miss[j]/Batch;
  if(s%(steps/8)==0){long n=steps/8;printf("%ld %.0f s, misses %.4f %.4f %.5f:",s,omp_get_wtime()-t0,sqrt(seen[0]/n),seen[1]/n,seen[2]/n);seen[0]=seen[1]=seen[2]=0;
   for(int l=1;l<=20;l+=l<2?1:l<5?3:5){DealCache c;start(l,&c);printf("  +%d s %.4g push %.4f/%.4f n %.0f tens %.1f%%",l,dealStrength(&now,l),sqrtf(c.m/c.n),.0425*l,c.n,100*c.p);}puts("");fflush(stdout);}}
 puts("how far off a step is, in ln of the chance (mean, rms), by pieces to come, where the chance is over .003:");for(int l=1;l<=20;l+=l<2?4:l<6?5:10){printf("+%d",l);for(int k=0;k<5;k++){int lo[]={3,10,25,50,75,100};double a=0,b=0,n=0;for(int i=0;i<20000;i++){const Deal*d=deals+order[upto[lo[k]]+mix(i)%(upto[lo[k+1]]-upto[lo[k]])];float f[64];DealCache c;Aim t=aim(d,l,dealStrength(&slow,l));scaled(d,7,f);dealChance(&now,f,d->lnq[7],d->left,l,&c);if(c.p<.003)continue;double e=(c.p-t.p)/c.p;a+=e;b+=e*e;n++;}printf("  %d-%d: %.3f %.3f",lo[k]+1,lo[k+1],a/n,sqrt(b/n));}puts("");}
 FILE*f=fopen(argv[1],"wb");assert(f&&fwrite(&now,sizeof now,1,f)==1&&!fclose(f));}
