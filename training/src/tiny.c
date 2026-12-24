/* Trains a tiny goals network in which only some weights are on; the rest stay 0. For finer steps between no units and one (tools/tiny.py).
     tiny START MASK OUT SEED SECONDS      START and OUT: Net and Head as in a model file, in this build's small shape. MASK: the same size, 1 for a weight that's on
   Learns as goals.c does, the rate falling from PEAK (.001) to a thirtieth on a cosine. OUT is the slow average of the playing network. */
#define main goalsMain
#define MASKED
#include "goals.c"
#undef main
typedef struct {Net n;Head h;} Player;enum{Count=sizeof(Player)/4};static Player on,mean;
static void masked(Net *g,Head *h){for(int i=0;i<(int)(sizeof *g/4);i++)((float*)g)[i]*=((float*)&on.n)[i];for(int i=0;i<(int)(sizeof *h/4);i++)((float*)h)[i]*=((float*)&on.h)[i];}
static void take(const char *f,Player *w){FILE *h=fopen(f,"rb");assert(h&&fread(w,sizeof *w,1,h)==1&&fgetc(h)==EOF);fclose(h);}
int main(int argc,char **argv){
 assert(argc==6);uint32_t seed=strtoul(argv[4],0,10);double limit=atof(argv[5]);float peak=getenv("PEAK")?atof(getenv("PEAK")):.001f;initTables();initBasis();tableSetup();
 static Player w;take(argv[1],&w);take(argv[2],&on);for(int i=0;i<Count;i++)((float*)&w)[i]*=((float*)&on)[i];
 s.net=s.target=w.n;head.net=head.target=w.h;mean=w;build(&s.net,&online);build(&s.target,&slow);shuffle.state=seed^0xd7b82ae1u;donors.state=seed^0xa3cf7125u;for(int j=0;j<Streams;j++){stream[j].state=seed+11111111u*(j+1);begin(j);}
 struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);long u=0;
 for(;;){
  clock_gettime(CLOCK_MONOTONIC,&b);double t=(b.tv_sec-a.tv_sec)+1e-9*(b.tv_nsec-a.tv_nsec);if(t>=limit)break;
  learningRate=peak*(.033f+.967f*.5f*(1+cosf((float)M_PI*t/limit)));train();u++;float k=1.f/(u<300?u:300);
  for(int i=0;i<(int)(sizeof(Net)/4);i++)((float*)&mean.n)[i]+=k*(((float*)&s.target)[i]-((float*)&mean.n)[i]);for(int i=0;i<(int)(sizeof(Head)/4);i++)((float*)&mean.h)[i]+=k*(((float*)&head.target)[i]-((float*)&mean.h)[i]);
 }
 for(int i=0;i<Count;i++)assert(((float*)&on)[i]||!((float*)&mean)[i]);
 FILE *f=fopen(argv[3],"wb");assert(f&&fwrite(&mean,sizeof mean,1,f)==1);assert(!fclose(f));fprintf(stderr,"%ld updates, last loss %.4f\n",u,loss);
}
