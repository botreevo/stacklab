/* Trains the worth of priceworth.h: pricetrain OUT PASSES SEED FILE...     FILE: games kept by price.c, whatever dealt them. From random weights, or FROM=file.
   A pass cuts every game into runs of 100 deals from a new place, n counting down, each run at a strength near its game's own (any at all in 3 of 10). A board's target is priceDeal's V over the seven pieces, exact as the player's landing is known, + TRACE (.95) x how far the rest of the run
   went beyond what was said of its next board, less where this dealer would deal the piece less often than it was dealt. Then every deal is learned from once, its error judged by its share of what could be lost or won. A game that got to 130 lines was cut off, not over.
   env: NES, LR (.001 at first, a tenth at the end). Build: gcc -std=gnu11 -O3 -march=native -ffast-math -fopenmp -w -Isrc src/pricetrain.c -lm */
#define APPLUCK_PARTS
#include "appluck.c"
#include "push.h"
#include "dealer.h"
#include "priceworth.h"
#include <omp.h>
enum{Skip=2*HIDDENS,Weights=sizeof(Price)/4-Skip,Batch=1024,Threads=4};
static Price net;static float m1[Weights],m2[Weights],grad[Threads][Skip+Weights];static PriceRec*D;static long T;
static float unit(uint64_t z){return (mix64(z*0x9e3779b97f4a7c15ull+1)>>40)*0x1p-24f;}
static void before(long t,int i,float*h){for(int k=0;k<64;k++)h[k]=D[t].f[i][k];}
static void back(const Price*d,const PriceCache*c,const float*dz,Price*g){
 float e2[PH],e1[PH]={0};for(int j=0;j<PH;j++){float s=0;for(int k=0;k<PC;k++)s+=dz[k]*d->o[j][k],g->o[j][k]+=dz[k]*c->h2[j];float a=1-fabsf(c->h2[j]);e2[j]=s*a*a;}for(int k=0;k<PC;k++)g->o[PH][k]+=dz[k];
 for(int i=0;i<PH;i++){float s=0;for(int j=0;j<PH;j++){s+=e2[j]*d->b[i][j];g->b[i][j]+=e2[j]*c->h1[i];}float a=1-fabsf(c->h1[i]);e1[i]=s*a*a;}
 for(int j=0;j<PH;j++)g->b[PH][j]+=e2[j],g->a[PIn][j]+=e1[j];for(int i=0;i<PIn;i++)for(int j=0;j<PH;j++)g->a[i][j]+=e1[j]*c->x[i];}
int main(int argc,char**argv){
 assert(argc>4);int passes=atoi(argv[2]);long seed=atol(argv[3]);float lr=getenv("LR")?atof(getenv("LR")):.001f,trace=getenv("TRACE")?atof(getenv("TRACE")):.95f;initTables();judge("nes");omp_set_num_threads(Threads);double t0=omp_get_wtime();
 for(int i=4;i<argc;i++){FILE*f=fopen(argv[i],"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f)/sizeof*D;rewind(f);D=realloc(D,(T+n)*sizeof*D);assert(D&&fread(D+T,sizeof*D,n,f)==(size_t)n);fclose(f);T+=n;}
 long*first=malloc((T+1)*sizeof*first),G=0;for(long t=0;t<T;t++)if(!t||D[t].game!=D[t-1].game)first[G++]=t;first[G]=T;
 if(getenv("FROM"))assert(priceRead(&net,getenv("FROM")));else{double a[HIDDENS]={0},b[HIDDENS]={0};long n=0;for(long t=0;t<T;t+=7,n++){float h[64],e[HIDDENS];before(t,0,h);nesHidden(h,100-t%100,e);for(int j=0;j<HIDDENS;j++)a[j]+=e[j],b[j]+=e[j]*e[j];}
  for(int j=0;j<HIDDENS;j++){net.mean[j]=a[j]/n;net.scale[j]=fmin(10,1/sqrt(b[j]/n-a[j]*a[j]/n/n+1e-6));}
  for(int i=0;i<PIn*PH;i++)net.a[i/PH][i%PH]=(unit(seed*1000003+i)*2-1)*sqrtf(3.f/PIn);for(int i=0;i<PH*PH;i++)net.b[i/PH][i%PH]=(unit(seed*1000003+99999+i)*2-1)*sqrtf(6.f/PH);for(int j=0;j<PC;j++)net.o[PH][j]=-3;}
 float*w=net.a[0],*y=malloc(T*4),*S=malloc(T*4);uint8_t*N=malloc(T);long*order=malloc(T*sizeof*order),learn=0;for(long g=0;g<G;g++)if(D[first[g]].game%10)for(long t=first[g];t<first[g+1];t++)order[learn++]=t;
 long steps=passes*(learn/Batch),s=0;printf("%ld games, %ld deals, %d weights\n",G,T,Weights);
 for(int pass=0;pass<=passes;pass++){double E[9][4]={0};
#pragma omp parallel for schedule(dynamic,16)
  for(long g=0;g<G;g++){uint64_t z=seed*77777+pass*1000003ull+g*1000033ull;long at=first[g],end=first[g+1];int cut=pass==passes?0:unit(z)*100;float q=asinhf(D[at].s/2),st=0,basis[PC];static __thread float now[400],nxt[400],rat[400],said[400];if(end-at>400)end=at+400;
   for(long t=at;t<end;t++){int n=100-(t-at+cut)%100;N[t]=n;if(t==at||n==100){float u=unit(z+t*3+1);st=pass==passes?D[at].s:2*sinhf(fmaxf(-3,fminf(5,unit(z+t*3+3)<.3?-2.7f+7.2f*u:q+.6f*(u-.5f))));priceBasis(priceB(st),basis);}
    S[t]=st;const PriceRec*d=D+t;float v[7],p[7],h[64];before(t,0,h);said[t-at]=priceWorth(&net,h,d->cells[0],n,basis,0,0);
    for(int i=0;i<7;i++){v[i]=d->gain[i]/1000.f;if(!d->over[i+1]&&n>1){before(t,i+1,h);v[i]+=priceWorth(&net,h,d->cells[i+1],n-1,basis,0,0);}}
    int k=d->dealt;now[t-at]=priceDeal(v,st,p);nxt[t-at]=v[k]-d->gain[k]/1000.f;rat[t-at]=fminf(1,p[k]/fmaxf(d->p[k],1e-9f));}
   float go=0;for(long t=end-1;t>=at;t--){y[t]=now[t-at]+(D[t].last||N[t]==1||t==end-1?0:trace*rat[t-at]*go);go=y[t]-(t>at?nxt[t-at-1]:0);
    if(D[at].game%10==0){int c=fmaxf(0,fminf(8,roundf(q)+3));double r=said[t-at]-y[t],o=said[t-at]-now[t-at];
#pragma omp critical
     {E[c][0]++;E[c][1]+=r;E[c][2]+=r*r;E[c][3]+=o*o;}}}}
  printf("pass %d: %.0f s, held-out by asinh(s/2), points: mean error, its size, one step's |",pass,omp_get_wtime()-t0);for(int q=0;q<9;q++)if(E[q][0])printf(" %d %+.0f %.0f %.0f |",q-3,1000*E[q][1]/E[q][0],1000*sqrt(E[q][2]/E[q][0]),1000*sqrt(E[q][3]/E[q][0]));puts("");fflush(stdout);if(pass==passes)break;
  for(long i=learn-1;i>0;i--){long j=mix64(seed*31+pass*T+i+0x9e3779b97f4a7c15ull)%(i+1),o=order[i];order[i]=order[j];order[j]=o;}
  for(long at=0;at+Batch<=learn;at+=Batch){s++;memset(grad,0,sizeof grad);float rate=lr*powf(.1f,(float)s/steps);
#pragma omp parallel for schedule(static)
   for(int i=0;i<Batch;i++){long t=order[at+i];float h[64],f[PC],g[PC],q;PriceCache k;before(t,0,h);priceBasis(priceB(S[t]),f);float v=priceWorth(&net,h,D[t].cells[0],N[t],f,&k,&q),most=priceMost(D[t].cells[0],N[t]),e=(v-y[t])/most/(q*(1-q)+.01f);
    e=fmaxf(-2,fminf(2,e))/Batch;for(int j=0;j<PC;j++)g[j]=e*f[j]/(1+expf(-fmaxf(-40,k.o[j])));back(&net,&k,g,(Price*)grad[omp_get_thread_num()]);}
   float c1=1/(1-powf(.9f,s)),c2=1/(1-powf(.999f,s));for(int i=0;i<Weights;i++){float g=0;for(int t=0;t<Threads;t++)g+=grad[t][Skip+i];m1[i]=.9f*m1[i]+.1f*g;m2[i]=.999f*m2[i]+.001f*g*g;w[i]-=rate*m1[i]*c1/(sqrtf(m2[i]*c2)+1e-8f);}}}
 FILE*f=fopen(argv[1],"wb");assert(f&&fwrite(&net,sizeof net,1,f)==1&&!fclose(f));Price check;assert(priceRead(&check,argv[1]));}
