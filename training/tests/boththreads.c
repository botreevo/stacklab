// Training of src/both.c, src/live.c and src/selfprice.c with THREADS=4 against one thread: the same boards, targets and
// measurements bit for bit, and the same step up to rounding. Built twice, each writes a file: boththreads OUT, then boththreads A B compares.
#define CHECKING
#include "../src/selfprice.c"
typedef struct {Example a[N],b[N];double told[6];Board games[Games];Net risk,both;} Result;
static Result r;
int main(int argc,char **argv){
 if(argc==3){
  static Result q;FILE *f=fopen(argv[1],"rb"),*g=fopen(argv[2],"rb");assert(f&&g&&fread(&r,sizeof r,1,f)==1&&fread(&q,sizeof q,1,g)==1);
  assert(!memcmp(r.a,q.a,sizeof r.a)&&!memcmp(r.b,q.b,sizeof r.b)&&!memcmp(r.told,q.told,sizeof r.told)&&!memcmp(r.games,q.games,sizeof r.games));
  double most=0,size=0;for(float *x=(float*)&r.risk,*y=(float*)&q.risk,*end=x+2*sizeof(Net)/4;x<end;x++,y++){most=fmax(most,fabs(*x-*y));size=fmax(size,fabs(*x));}
  printf("4 threads: boards, targets and measurements identical, weights within %.2g (largest %.2g)\n",most,size);assert(most<1e-3);return 0;
 }
 init(7);chance.state=5;store.dice.state=6;meanRisk=1;setPrice(20000);for(int j=0;j<Last;j++)s.net.win[j]=.1f*(float)(uniform(&shuffle)-.5);build(&s.net,&online);s.target=s.net;build(&s.target,&slow);
 for(int g=0;g<Games;g++)m.rng[g].state=mix64(900000ull+g);
#if DIAL
 for(int j=0;j<Streams;j++)live[j].horizon=dialDraw();
#endif
 for(int k=0;k<5;k++)collectBoth();
 memcpy(r.a,buf,sizeof r.a);measure();double told[]={m.pieces,m.points,m.risk,m.expected,m.total,m.tetrises};memcpy(r.told,told,sizeof told);memcpy(r.games,m.b,sizeof m.b);
 static __typeof__(s) now;now=s;learnBoth();r.both=s.net;s=now;build(&s.net,&online);build(&s.target,&slow);
 for(int k=0;k<5;k++)gather();
 memcpy(r.b,buf,sizeof r.b);learn();r.risk=s.net;
 FILE *f=fopen(argv[1],"wb");assert(f&&fwrite(&r,sizeof r,1,f)==1&&!fclose(f));
}
