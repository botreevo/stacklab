/* Trains the dealer of dealv.h: dealvtrain OUT STEPS SEED FILE...     FILE: deals kept by pushten.c (KEEP), whatever dealt them. From random weights, or FROM=file.
   A step: 1,024 kept deals, each with a purse. V for a board should be the sum over the seven pieces of the odds this dealer gives x V after it with what's then left, by a copy that follows slowly (SLOW=.005). The copy deals too, so the estimate feeds back into itself. Exact with three pieces to come. DOWN=.4 of the steps' deals are below level 0.
   The purse: b up to 9.4, or 4.2 for COST=1, with small ones more often, or, for three in four of the deals this rule dealt itself (OWN=.75), about what was really left. The boards it reaches with little left are ones it picked, and picking favours what V overrates. Trained on any board with any purse, it never finds out.
   Half of the deals are any kept ones, half have the end of the hunt more often: pieces to come even on a log scale. It works back from the end over the first 60% of the steps (not with FROM), a quarter of the deals from the last 8 pieces it has got to.
   An error counts by b alone, about the spread of V at the start of a hunt. Weighed by V itself, V came out too high on average.
   The seven boards are after the network's own best landing, but the player searches. What that gains or loses is seen on the piece that really came, and counts by its odds here over its odds then, 20 at most.
   COST=1: a deal costs its unlikeliness, not its push (dealv.h). Only files named with a + in front were dealt by this rule; the push left in the others isn't used.
   LR=.002 at first, a tenth of it at the end.
   Build: gcc -O3 -march=native -ffast-math -fopenmp src/dealvtrain.c -lm */
#include "dealernet.h"
#include "dealv.h"
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <omp.h>
static uint64_t mix(uint64_t z){z+=0x9e3779b97f4a7c15ull;z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;return z^z>>31;}
static float unit(uint64_t z){return (mix(z)>>40)*0x1p-24f;}
enum{Weights=573,Batch=1024,Threads=4};
typedef struct{int game;short left,piece;float odds,purse,lnq[8];}Slim;
static DealV now,slow;static float m1[Weights],m2[Weights],grad[Threads][Weights+16];static int cost;static Slim*deals;static long count;
static float chance(const VCurve*c,float b){float f[VC],g[VC];if(c->z<-90)return 0;vBasis(b,f,g);return 1/(1+expf(-vOdds(c,f)));}
static float aim(const Slim*d,float b,int sign){ // for the board before this deal, by the slow copy
 VCurve c[7],on;float x[7],p[7],t=0;for(int q=0;q<7;q++){if(d->lnq[q]<-90)vDead(c+q);else if(d->left==4)vLast(lroundf(4*expf(d->lnq[q])),sign,cost,c+q);else vCurve(&slow,d->lnq[q],d->left-1,sign,c+q,0);}
 float m=vDeal(c,b*b,sign,cost,x,p,30),bb=sqrtf(fmaxf(0,b*b-m));for(int q=0;q<7;q++)t+=p[q]*chance(c+q,bb);
 if(d->left>4){int k=d->piece;float v=0;if(d+1<deals+count&&d[1].game==d->game&&d[1].left==d->left-1){vCurve(&slow,d[1].lnq[7],d->left-1,sign,&on,0);v=chance(&on,bb);}t+=fminf(p[k]/d->odds,20)*(v-chance(c+k,bb));} // may be below 0 or above 1: cut to size, it came out too hopeful
 return t;}
static void back(const DealV*d,const VCache*c,const float*dz,DealV*g){
 float e2[VH],e1[VH];for(int j=0;j<VH;j++){float s=0;for(int k=0;k<VOut;k++)s+=dz[k]*d->o[j][k],g->o[j][k]+=dz[k]*c->h2[j];float a=1-fabsf(c->h2[j]);e2[j]=s*a*a;}for(int k=0;k<VOut;k++)g->o[VH][k]+=dz[k];
 for(int i=0;i<VH;i++){float s=0;for(int j=0;j<VH;j++)s+=e2[j]*d->b[i][j],g->b[i][j]+=e2[j]*c->h1[i];float a=1-fabsf(c->h1[i]);e1[i]=s*a*a;}
 for(int j=0;j<VH;j++)g->b[VH][j]+=e2[j],g->a[VIn][j]+=e1[j];for(int i=0;i<VIn;i++)for(int j=0;j<VH;j++)g->a[i][j]+=e1[j]*c->x[i];}
static int*order;static long upto[102];
int main(int argc,char**argv){
 assert(argc>4);long steps=atol(argv[2]),seed=atol(argv[3]);float lr=getenv("LR")?atof(getenv("LR")):.002f,follow=getenv("SLOW")?atof(getenv("SLOW")):.005f,own=getenv("OWN")?atof(getenv("OWN")):.75f,down=getenv("DOWN")?atof(getenv("DOWN")):.4f;int from=getenv("FROM")!=0;cost=getenv("COST")?atoi(getenv("COST")):0;vLastSetup();
 for(int i=4;i<argc;i++){int ours=argv[i][0]=='+';FILE*f=fopen(argv[i]+ours,"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f)/sizeof(Deal);rewind(f);deals=realloc(deals,(count+n)*sizeof(Slim));static Deal part[512];long got;while((got=fread(part,sizeof(Deal),512,f))>0)for(long k=0;k<got;k++){memcpy(deals+count,part+k,sizeof(Slim));if(!ours)deals[count].purse=-1;count++;}fclose(f);}
 float*w=now.a[0],*v=slow.a[0];if(from)assert(vRead(&now,getenv("FROM")));else{for(int i=0;i<VIn*VH;i++)now.a[i/VH][i%VH]=(unit(seed*1000003+i)*2-1)*2;for(int j=0;j<VH;j++)now.a[VIn][j]=unit(seed*1000003+500+j)*2-1;for(int i=0;i<VH*VH;i++)now.b[i/VH][i%VH]=(unit(seed*1000003+99999+i)*2-1)*sqrtf(6.f/VH);for(int j=1;j<VOut;j++)now.o[VH][j]=-1;}
 now.cost=cost;now.tied=1;slow=now;omp_set_num_threads(Threads);double t0=omp_get_wtime(),seen=0;printf("%ld deals, %d weights\n",count,Weights);
 order=malloc(count*sizeof*order);for(int h=0;h<=100;h++){long n=h?upto[h-1]:0;if(h>3)for(long i=0;i<count;i++)if(deals[i].left==h)order[n++]=i;upto[h]=n;}
 const Slim*first=deals;while(first->left!=100)first++;
 for(long s=1;s<=steps;s++){int far=from?100:4+(int)(96*fminf(1,s/(.6f*steps))),near=far>12?far-8:3;
  memset(grad,0,sizeof grad);float rate=lr*powf(.1f,(float)s/steps);double miss=0;
#pragma omp parallel for schedule(dynamic,32) reduction(+:miss)
  for(int i=0;i<Batch;i++){uint64_t z=mix(seed*7919+s*Batch+i);int at=0;if(i%4==1&&far<100)at=near+1+z%(far-near);else if(i%2)at=4*powf((far+.99f)/4,unit(z+2));const Slim*d=deals+order[at?upto[at-1]+z/128%(upto[at]-upto[at-1]):z%upto[far]];
   int sign=unit(z+5)<down?-1:1,mine=d->purse!=-1&&unit(z+3)<own;if(mine)sign=d->purse<0?-1:1;float b=mine?fminf(9.4f,sqrtf(fabsf(d->purse))*expf(.2f*(unit(z+1)+unit(z+4)-1))):(cost?4.2f:9.4f)*powf(unit(z+1),1.5f),h[VC],f[VC],g[VOut]={0};
   float t=aim(d,b,sign);VCurve c;VCache k;vCurve(&now,d->lnq[7],d->left,sign,&c,&k);float p=chance(&c,b),P=1/(1+expf(4.8f-2.4f*sign*b)),e=(p-t)/(P*(1-P)+(sign>0?.01f:.003f))/(1+b);e=fmaxf(-100,fminf(100,e));
   vBasis(b,h,f);int o=1+(sign<0?VC:0);for(int j=0;j<VC;j++)g[o+j]=sign*e*h[j]/(1+expf(-k.o[o+j]))/Batch;
   if(sign<0){float up=0,down=0,all=0,u[VC-1];for(int j=0;j<VC-1;j++)up+=vSoft(k.o[1+j]),down+=u[j]=vSoft(k.o[o+j]);for(int j=0;j<VC-1;j++)all+=e*h[j]*u[j]/down;for(int j=0;j<VC-1;j++)g[o+j]=-up/down*(e*h[j]-all)/(1+expf(-k.o[o+j]))/Batch,g[1+j]=-all/(1+expf(-k.o[1+j]))/Batch;} // tied: below 0 the first five share out the slope at 0 from above
   g[0]=e/Batch;
   back(&now,&k,g,(DealV*)grad[omp_get_thread_num()]);miss+=(p-t)*(p-t);}
  float c1=1/(1-powf(.9f,s)),c2=1/(1-powf(.999f,s));
  for(int i=0;i<Weights;i++){float g=0;for(int t=0;t<Threads;t++)g+=grad[t][i];m1[i]=.9f*m1[i]+.1f*g;m2[i]=.999f*m2[i]+.001f*g*g;w[i]-=rate*m1[i]*c1/(sqrtf(m2[i]*c2)+1e-8f);}
  float fast=fmaxf(follow,1.f/(s+1));for(int i=0;i<Weights;i++)v[i]+=fast*(w[i]-v[i]);seen+=miss/Batch;
  if(s%(steps/8)==0){long n=steps/8;VCurve c;printf("%ld %.0f s, rms miss %.4f, tens %%:",s,omp_get_wtime()-t0,sqrt(seen/n));seen=0;for(int k=0;k<13;k++){int l=(int[]){-20,-10,-5,-2,-1,0,1,2,3,5,10,15,20}[k];vCurve(&now,first->lnq[7],100,l<0?-1:1,&c,0);printf(" %+d %.3g",l,100*chance(&c,.425f*abs(l)));}puts("");fflush(stdout);}}
 FILE*f=fopen(argv[1],"wb");assert(f&&fwrite(&now,sizeof now,1,f)==1&&!fclose(f));}
