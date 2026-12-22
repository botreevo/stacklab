// Where a training update goes. usage: profile state.bin UPDATES, built with the trainer's flags.
// The body of zen.c is included with its calls wrapped in cycle counters, whose own cost is measured and taken off.
#include "net.h"
#include <time.h>
#include <x86intrin.h>
enum {Moves,Values,Forward,Back,Fold,Update,Ema,Whole,Collect,Parts};
static double cycles[Parts];static long calls[Parts],placed;
#define TIMED(part,expr) ({unsigned long long t0_=__rdtsc();__auto_type v_=(expr);cycles[part]+=__rdtsc()-t0_;calls[part]++;v_;})
#define DONE(part,stmt) do{unsigned long long t0_=__rdtsc();stmt;cycles[part]+=__rdtsc()-t0_;calls[part]++;}while(0)
#define choices(...) ({int n_=TIMED(Moves,(choices)(__VA_ARGS__));placed+=n_;n_;})
#if DELTA==2
#define cached(...) TIMED(Values,(cached)(__VA_ARGS__))
#endif
#define forward(...) TIMED(Forward,(forward)(__VA_ARGS__))
#define back(...) DONE(Back,(back)(__VA_ARGS__))
#define kernelGradient(...) DONE(Fold,(kernelGradient)(__VA_ARGS__))
#define update(...) DONE(Update,(update)(__VA_ARGS__))
#define ema() DONE(Ema,(ema)())
#include "zen-body.c"
// The state is of the usual size (16 filters, 24 a row, 16 a column, 64 hidden). A wider build plays the same
// game, with the state's weights in its first units and nothing in the rest, so that it meets the same boards.
typedef struct {float kernel[Bits+1][16],rows[161][24],cols[289][16],dense[608][64],residual[65][64],out[65],win[65];} Usual;
static void place(Net *n,const Usual *u){
 memset(n,0,sizeof *n);
 for(int i=0;i<=Bits;i++)for(int j=0;j<16;j++)n->kernel[i][j]=u->kernel[i][j];
 for(int j=0;j<24;j++){n->rows[10*H][j]=u->rows[160][j];for(int x=0;x<10;x++)for(int k=0;k<16;k++)n->rows[x*H+k][j]=u->rows[x*16+k][j];}
 for(int j=0;j<16;j++){n->cols[18*H][j]=u->cols[288][j];for(int y=0;y<18;y++)for(int k=0;k<16;k++)n->cols[y*H+k][j]=u->cols[y*16+k][j];}
 for(int j=0;j<64;j++){
  for(int y=0;y<18;y++)for(int k=0;k<24;k++)n->dense[y*R+k][j]=u->dense[y*24+k][j];
  for(int x=0;x<10;x++)for(int k=0;k<16;k++)n->dense[18*R+x*C+k][j]=u->dense[432+x*16+k][j];
  for(int k=0;k<16;k++)n->dense[Spatial+k][j]=u->dense[592+k][j];
  n->residual[D][j]=u->residual[64][j];for(int k=0;k<64;k++)n->residual[k][j]=u->residual[k][j];
  n->out[j]=u->out[j];n->win[j]=u->win[j];
 }
 n->out[D]=u->out[64];n->win[D]=u->win[64];
}
int main(int argc,char **argv){
 assert(argc==3);initTables();initBasis();int done;FILE *f=fopen(argv[1],"rb");assert(f);
 static Usual u[4];assert(fread(u,sizeof u,1,f)==1&&fread(live,sizeof live,1,f)==1&&fread(stream,sizeof stream,1,f)==1&&fread(&shuffle,sizeof shuffle,1,f)==1&&
  fread(&donors,sizeof donors,1,f)==1&&fread(phase,sizeof phase,1,f)==1&&fread(&cursor,sizeof cursor,1,f)==1&&fread(&done,sizeof done,1,f)==1);fclose(f);
 Net *to[]={&s.net,&s.target,&s.m,&s.v};for(int i=0;i<4;i++)place(to[i],u+i);
 build(&s.net,&online);build(&s.target,&slow);for(int i=0;i<5;i++)train(); // warm up
 double pair=0;for(int i=0;i<100000;i++){unsigned long long a=__rdtsc();pair+=__rdtsc()-a;}pair/=100000;
 memset(cycles,0,sizeof cycles);memset(calls,0,sizeof calls);placed=0;int n=atoi(argv[2]);
 struct timespec a,b;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&a);unsigned long long c=__rdtsc();
 for(int i=0;i<n;i++)train();
 double all=__rdtsc()-c;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&b);double ms=(b.tv_sec-a.tv_sec)*1e3+(b.tv_nsec-a.tv_nsec)*1e-6;
 const char *name[]={"move generation","target network values","learner forward","learner backward","filter gradient","optimiser, tables","target average, tables"};
 double sum=0,counters=0;for(int i=0;i<Whole;i++)counters+=2*pair*calls[i];
 printf("%zu weights, %.0f multiply-adds an evaluation. ",sizeof(Net)/4,180.*Bits*H+18.*10*H*R+10.*18*H*C+(double)F*D+(double)D*D+D);
 printf("%.1f ms an update, %.0f evaluations and %.0f landings an update, counters cost %.1f%%\n",ms/n,(double)calls[Values]/n,(double)placed/n,100*counters/all);
 all-=counters;ms*=all/(all+counters);
 for(int i=0;i<Whole;i++){double z=cycles[i]-pair*calls[i];sum+=z;if(calls[i])printf("%-24s %7.2f ms %5.1f%% %9.0f calls %8.3f us each\n",name[i],z/all*ms/n,100*z/all,(double)calls[i]/n,z/all*ms/calls[i]*1000);}
 printf("%-24s %7.2f ms %5.1f%%\n","the rest",(all-sum)/all*ms/n,100*(all-sum)/all);
}
