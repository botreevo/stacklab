/* Trains the dealer of pointpurse.h: pointpursetrain OUT PASSES SEED FILE...     FILE: games kept by pointpurse.c, or by dealer.c (then OLD=1: s is a strength, not a level). From random weights, or FROM=file.
   A pass cuts every game into runs of 100 deals from a new place, n counting down. A run starts with a purse near its game's own (any at all in 3 of 10), and the dealer so far spends it along the run. What a board should be worth: the sum over the seven of this
   dealer's odds x (points now + V after it), exact as the player's landing is known, + TRACE (.95) x how far the rest of the run went beyond what was said of its next board, less where this dealer would deal the piece less often than it was dealt.
   Then every deal is learned from once. A game that got to 130 lines was cut off, not over. env: NES, LR (.001 at first, a tenth at the end), MEAN=1: keep the average of the weights over the second half of the steps, which is steadier. Build: gcc -std=gnu11 -O3 -march=native -ffast-math -fopenmp -w -Isrc src/pointpursetrain.c -lm */
#define APPLUCK_PARTS
#include "appluck.c"
#include "push.h"
#include "dealer.h"
#include "pointpurse.h"
#include <omp.h>
enum{Skip=2*HIDDENS,Weights=sizeof(Purse)/4-Skip,Batch=1024,Threads=4};
static Purse net;static double kept[Weights];static float m1[Weights],m2[Weights],grad[Threads][Skip+Weights];static PurseDeal*D;static long T;
static int*cells; // on each deal's board, from the game so far
static int cleared(int gain){return gain==40?1:gain==100?2:gain==300?3:gain==1200?4:(assert(!gain),0);}
static float unit(uint64_t z){return (mix64(z)>>40)*0x1p-24f;}
static void before(long t,int i,float*h){for(int k=0;k<64;k++)h[k]=D[t].f[i][k];}
static void back(const Purse*d,const PurseCache*c,const float*dz,Purse*g){
 float e2[PurseH],e1[PurseH]={0};for(int j=0;j<PurseH;j++){float s=0;for(int k=0;k<Curves;k++)s+=dz[k]*d->o[j][k],g->o[j][k]+=dz[k]*c->h2[j];float a=1-fabsf(c->h2[j]);e2[j]=s*a*a;}for(int k=0;k<Curves;k++)g->o[PurseH][k]+=dz[k];
 for(int i=0;i<PurseH;i++){float s=0;for(int j=0;j<PurseH;j++){s+=e2[j]*d->b[i][j];g->b[i][j]+=e2[j]*c->h1[i];}float a=1-fabsf(c->h1[i]);e1[i]=s*a*a;}
 for(int j=0;j<PurseH;j++)g->b[PurseH][j]+=e2[j],g->a[PurseIn][j]+=e1[j];for(int i=0;i<PurseIn;i++)for(int j=0;j<PurseH;j++)g->a[i][j]+=e1[j]*c->x[i];}
static float level(float s){static const float at[]={-20,-10,-5,-2,-1,0,1,2,5,10,20,30},of[]={-8.6455,-4.6306,-2.5969,-1.2079,-.65721,0,.89465,2.0426,6.903,19.469,56.573,120};if(s<=of[0])return -20;for(int i=1;i<12;i++)if(s<=of[i])return at[i-1]+(at[i]-at[i-1])*(s-of[i-1])/(of[i]-of[i-1]);return 30;}
int main(int argc,char**argv){
 assert(argc>4);int passes=atoi(argv[2]);long seed=atol(argv[3]);float lr=getenv("LR")?atof(getenv("LR")):.001f,trace=getenv("TRACE")?atof(getenv("TRACE")):.95f;initTables();judge("nes");omp_set_num_threads(Threads);double t0=omp_get_wtime();
 for(int i=4;i<argc;i++){FILE*f=fopen(argv[i],"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f)/sizeof*D;rewind(f);D=realloc(D,(T+n)*sizeof*D);assert(D&&fread(D+T,sizeof*D,n,f)==(size_t)n);fclose(f);T+=n;}
 long*first=malloc((T+1)*sizeof*first),G=0;for(long t=0;t<T;t++)if(!t||D[t].game!=D[t-1].game)first[G++]=t;first[G]=T;cells=malloc(T*4);for(long t=0;t<T;t++)cells[t]=t&&D[t].game==D[t-1].game?cells[t-1]+4-10*cleared(D[t-1].gain[D[t-1].dealt]):0;
 if(getenv("FROM"))assert(purseRead(&net,getenv("FROM")));else{double a[HIDDENS]={0},b[HIDDENS]={0};long n=0;for(long t=0;t<T;t+=7,n++){float h[64],e[HIDDENS];before(t,0,h);nesHidden(h,100-t%100,e);for(int j=0;j<HIDDENS;j++)a[j]+=e[j],b[j]+=e[j]*e[j];}
  for(int j=0;j<HIDDENS;j++){net.mean[j]=a[j]/n;net.scale[j]=fmin(10,1/sqrt(b[j]/n-a[j]*a[j]/n/n+1e-6));}
  for(int i=0;i<PurseIn*PurseH;i++)net.a[i/PurseH][i%PurseH]=(unit(seed*1000003+i)*2-1)*sqrtf(3.f/PurseIn);for(int i=0;i<PurseH*PurseH;i++)net.b[i/PurseH][i%PurseH]=(unit(seed*1000003+99999+i)*2-1)*sqrtf(6.f/PurseH);for(int j=0;j<Curves;j++)net.o[PurseH][j]=-2.5;}
 float*w=net.a[0],*y=malloc(T*4),*B=malloc(T*4);uint8_t*N=malloc(T);long*order=malloc(T*sizeof*order),learn=0;for(long g=0;g<G;g++)if(D[first[g]].game%10)for(long t=first[g];t<first[g+1];t++)order[learn++]=t;
 long steps=passes*(learn/Batch),s=0;printf("%ld games, %ld deals, %d weights\n",G,T,Weights);int old=getenv("OLD")!=0;
 for(int pass=0;pass<=passes;pass++){double E[11][4]={0}; // held out, by level: deals, error, its square, one step's square
#pragma omp parallel for schedule(dynamic,16)
  for(long g=0;g<G;g++){uint64_t z=mix64(seed*77777+pass*1000003ull+g);long at=first[g],end=first[g+1];int cut=pass==passes?0:unit(z)*100;float L=old?level(D[at].s):D[at].s;float b=0;static __thread float now[400],nxt[400],rat[400],said[400];if(end-at>400)end=at+400;
   for(long t=at;t<end;t++){int n=100-(t-at+cut)%100;N[t]=n;if(t==at||n==100){float u=unit(z+t*3+1),v=unit(z+t*3+2);b=pass<passes&&unit(z+t*3+3)<.3?11*powf(u,1.5f)*(v<.5f?-1:1):.425f*L*(.6f+.8f*u);b=fmaxf(-13,fminf(13,b))*sqrtf(n/100.f);}
    B[t]=b;const PurseDeal*d=D+t;PurseCurve c[7],on;float x[7],p[7],h[64];before(t,0,h);purseWorth(&net,h,cells[t],n,&on,0);on.now=0;said[t-at]=purseV(&on,b);
    for(int i=0;i<7;i++){c[i].now=d->gain[i]/1000.f;c[i].on=0;if(!d->over[i+1]&&n>1){before(t,i+1,h);purseWorth(&net,h,cells[t]+4-10*cleared(d->gain[i]),n-1,c+i,0);}}
    float m=purseDeal(c,b,x,p,30);b=purseLeft(b,m);float e=0;for(int i=0;i<7;i++)e+=p[i]*purseV(c+i,b);int k=d->dealt;now[t-at]=e;nxt[t-at]=purseV(c+k,b)-c[k].now;rat[t-at]=fminf(1,p[k]/d->p[k]);}
   float go=0;for(long t=end-1;t>=at;t--){y[t]=now[t-at]+(D[t].last||N[t]==1||t==end-1?0:trace*rat[t-at]*go);go=y[t]-(t>at?nxt[t-at-1]:0);
    if(D[at].game%10==0){float l=L<0?-1:1;l*=fabsf(L)<3?0:fabsf(L)<7.5?1:fabsf(L)<15?2:3;int q=l+5;double r=said[t-at]-y[t],o=said[t-at]-now[t-at];
#pragma omp critical
     {E[q][0]++;E[q][1]+=r;E[q][2]+=r*r;E[q][3]+=o*o;}}}}
  printf("pass %d: %.0f s, held-out by level, points: mean error, its size, one step's |",pass,omp_get_wtime()-t0);for(int q=2;q<9;q++)if(E[q][0])printf(" %s %+.0f %.0f %.0f |",(char*[]){"","","-20","-10","-5","0","+5","+10","+20"}[q],1000*E[q][1]/E[q][0],1000*sqrt(E[q][2]/E[q][0]),1000*sqrt(E[q][3]/E[q][0]));puts("");fflush(stdout);if(pass==passes)break;
  for(long i=learn-1;i>0;i--){long j=mix64(seed*31+pass*T+i)%(i+1),o=order[i];order[i]=order[j];order[j]=o;}
  for(long at=0;at+Batch<=learn;at+=Batch){s++;memset(grad,0,sizeof grad);float rate=lr*powf(.1f,(float)s/steps);
#pragma omp parallel for schedule(static)
   for(int i=0;i<Batch;i++){long t=order[at+i];float h[64],f[Curves],g[Curves];PurseCurve c;PurseCache k;before(t,0,h);purseWorth(&net,h,cells[t],N[t],&c,&k);c.now=0;purseBasis(B[t],f,g);float v=c.z;for(int j=0;j<Curves;j++)v+=c.c[j]*f[j];float r=1/(1+expf(-v)),e=r-y[t]/c.most; // judged by its share, of what's made or of what's missed, as src/pursetrain.c does
    e=fmaxf(-3,fminf(3,e/(r*(1-r)+.01f)))/(1+fabsf(B[t]))*sqrtf(N[t]/100.f)/Batch;for(int j=0;j<Curves;j++)g[j]=e*f[j]/(1+expf(-k.o[j]));back(&net,&k,g,(Purse*)grad[omp_get_thread_num()]);}
   float c1=1/(1-powf(.9f,s)),c2=1/(1-powf(.999f,s));for(int i=0;i<Weights;i++){float g=0;for(int t=0;t<Threads;t++)g+=grad[t][Skip+i];m1[i]=.9f*m1[i]+.1f*g;m2[i]=.999f*m2[i]+.001f*g*g;w[i]-=rate*m1[i]*c1/(sqrtf(m2[i]*c2)+1e-8f);if(s>steps/2)kept[i]+=w[i];}}}
 if(getenv("MEAN"))for(int i=0;i<Weights;i++)w[i]=kept[i]/(s-steps/2);
 FILE*f=fopen(argv[1],"wb");assert(f&&fwrite(&net,sizeof net,1,f)==1&&!fclose(f));Purse check;assert(purseRead(&check,argv[1]));}
