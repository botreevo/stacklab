// Teach a dial (src/both.c) what its search finds behind the boards its look ends on: points and risk, from src/diallabels.c.
// usage: dialfit SEED STEPS IN.bin OUT.bin VALID.taught TRAIN.taught...     build with the dial's own flags, -Isrc, THREADS=4 and EXPECT=1
// Each step takes PER (256) boards at random. Points are fitted by their square error in thousands, risk as LOSS=mean does in both.c, one part
// each, as when the dial was trained. HOLD (.03) x the same keeps a random landing on each board near what the network said before.
// RATE (2e-4) is the highest learning rate; it falls to a twentieth along a cosine. Every EVERY steps it writes OUT.bin.STEP and prints, by kind of
// board, how much of the squared correction is learned: of points, of log risk, and of the two together at the board's price, in Tetrises.
// OLD=1 fits the network's own values instead of the labels: a check that nothing then moves.
#define NOMAIN
#include "both.c"
#include <sys/mman.h>
typedef struct {uint16_t rows[20];int16_t setting,kind;float own[2],label[2];} Taught;
static Board board(const Taught *t){Board b={0};for(int i=0;i<20;i++)for(int j=0;j<10;j++)if(t->rows[i]>>(9-j)&1)flip(&b,i,j);b.horizon=t->setting;return b;}
static float setting(const char *name,float other){char *v=getenv(name);return v?atof(v):other;}
enum{Most=1024};
static double seconds(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
int main(int argc,char **argv){
 assert(argc>6);unsigned seed=atoi(argv[1]);long steps=atol(argv[2]);initTables();initBasis();init(seed);meanRisk=1;
 float peak=setting("RATE",2e-4f),hold=setting("HOLD",.03f);int per=setting("PER",256),same=setting("OLD",0);long every=setting("EVERY",10000);assert(per<=Most);
 FILE *f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);memset(&s.m,0,sizeof s.m);memset(&s.v,0,sizeof s.v);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);
 Taught *part[64];long size[64],n=0;int parts=argc-5;assert(parts<=64); // the first is the held-out one
 for(int i=0;i<parts;i++){f=fopen(argv[5+i],"rb");assert(f);fseek(f,0,SEEK_END);size[i]=ftell(f)/sizeof(Taught);assert(size[i]*(long)sizeof(Taught)==ftell(f));part[i]=mmap(0,ftell(f),PROT_READ,MAP_SHARED,fileno(f),0);assert(part[i]!=MAP_FAILED);fclose(f);if(i)n+=size[i];}
 const Taught **all=malloc(n*sizeof*all);long k=0;for(int i=1;i<parts;i++)for(long j=0;j<size[i];j++)all[k++]=part[i]+j;
 Pieces g={seed*7919u+18};double off=0;
 for(long i=0;i<size[0]&&i<2000;i++){Cache c;Board b=board(part[0]+i);off=fmax(off,fabs(forward(&b,&s.net,&online,&c)-part[0][i].own[0])*1000);off=fmax(off,fabs(fminf(0,logit(&s.net,&c))-part[0][i].own[1])*1000);}
 printf("%ld boards, %ld held out; own values agree to %.3f points or thousandths of log risk\n",n,size[0],off);assert(off<5);
 double begun=seconds();k=n;
 for(long step=0;step<=steps;step++){
  if(step%every==0||step==steps){
   static double part4[4][3][8];memset(part4,0,sizeof part4);long count[3]={0};for(long i=0;i<size[0];i++)count[part[0][i].kind]++;
   EACH(i,(int)size[0],"omp for schedule(static)"){
    const Taught *t=part[0]+i;Cache c;Board b=board(t);double q=forward(&b,&s.net,&online,&c),r=fminf(0,logit(&s.net,&c)),p=dialPrice[t->setting]/1200;double *z=part4[omp_get_thread_num()][t->kind];
    double dq=t->label[0]-t->own[0],eq=t->label[0]-q,dr=t->label[1]-t->own[1],er=t->label[1]-r;
    double dv=dq/1.2-p*(exp(t->label[1])-exp(t->own[1])),ev=eq/1.2-p*(exp(t->label[1])-exp(r));
    z[0]+=dq*dq;z[1]+=eq*eq;z[2]+=dr*dr;z[3]+=er*er;z[4]+=dv*dv;z[5]+=ev*ev;
   }DONE
   printf("step %ld %.0fs",step,seconds()-begun);
   for(int d=0;d<3;d++)if(count[d]){double z[8]={0};for(int t=0;t<4;t++)for(int j=0;j<8;j++)z[j]+=part4[t][d][j];
    printf(" | %s points %.1f%% risk %.1f%% worth %.1f%% (%.3f to %.3f)",(char*[]){"race","danger","prices"}[d],100*(1-z[1]/z[0]),100*(1-z[3]/z[2]),100*(1-z[5]/z[4]),sqrt(z[4]/count[d]),sqrt(z[5]/count[d]));}
   puts("");fflush(stdout);
   if(step){char name[600];if(step<steps)snprintf(name,sizeof name,"%s.%ld",argv[4],step);else snprintf(name,sizeof name,"%s",argv[4]);f=fopen(name,"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1);fclose(f);}
   if(step==steps)break;
  }
  static const Taught *now[Most];static double u[Most][2];
  for(int i=0;i<per;i++){if(k>=n)k=0;long at=k+(long)(uniform(&g)*(n-k));const Taught *t=all[at];all[at]=all[k];all[k++]=t;now[i]=t;u[i][0]=uniform(&g);u[i][1]=uniform(&g);}
  static Table dts[THREADS];static Net gs[THREADS];
  EACH(w,THREADS,"omp for schedule(static,1)"){
   memset(dts+w,0,sizeof(Table));memset(gs+w,0,sizeof(Net));
   for(int i=w*per/THREADS;i<(w+1)*per/THREADS;i++){
    const Taught *t=now[i];Cache c,o;Board b=board(t);const float *y=same?t->own:t->label;
    float a=forward(&b,&s.net,&online,&c)-y[0],d=logit(&s.net,&c)-y[1];backBoth(&c,100.f/per*a,100.f/per*riskSlope(d),gs+w,dts+w,&b);
    if(hold<=0)continue;
    Board m[MAXC];int count=choices(&b,(int)(u[i][0]*7),m);if(!count)continue;Board *x=m+(int)(u[i][1]*count);if(x->finished)continue;x->horizon=t->setting;
    float q0=forward(x,&s.target,&slow,&o),r0=fminf(0,logit(&s.target,&o));a=forward(x,&s.net,&online,&c)-q0;d=logit(&s.net,&c)-r0;
    backBoth(&c,hold*100.f/per*a,hold*100.f/per*riskSlope(d),gs+w,dts+w,x);
   }
  }
  POOL(gs,dts);DONE
  learningRate=peak*(step<200?(step+1)/200.f:1)*(.05f+.95f*.5f*(1+cosf((float)M_PI*step/steps)));kernelGradient(gs,dts);update(gs);
 }
}
