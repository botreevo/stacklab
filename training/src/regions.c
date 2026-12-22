/* Lifetimes from how a player moves between regions of boards. Build as src/doom.c for networks of live.c, or with
   -DBOTH=1 and PRICE in the environment for those of both.c, and always LONG_CYCLE=1. See tools/regions.py.

   regions split MODEL SEED PIECES RUNS BY TRACE   one round of staged splitting of greedy play. BY is what the levels
        are made of: height, holes (height and a third of the holes) or risk (the network's log risk).
        With JUDGE=MODEL and JUDGE_LIB=judge.so (src/judge.c), risk is that network's opinion and not the player's own.
        PIECES of ordinary play find the first level: what at most 1.5% of boards reach. A spell starts when a board
        reaches it, having been GAP below it since the last one. Then RUNS plays go on, on fresh pieces, from boards
        that started spells, until they are back GAP below the first level, or reach the second, and so on up. Prints
        stage,level,runs,reached,died,pieces; stage 0 has the spells started as reached,
        and the deaths outside any spell.
        Deaths a piece = sum over stages of (spells a piece) x (shares that reached each stage before) x (share that died there).
        With ANY=1 in the environment, the runs from a level start from any boards met there, not only those that
        have just reached it: the Markov version, true only if a level forgets how it was reached.
        LAST=n plays n times as many from the last level, whose deaths may be rare. TRACE can be - for none.
        Otherwise no assumption about regions is made in that, so it is unbiased whatever the levels.
   regions play MODEL SEED PIECES TRACE            ordinary play only
   TRACE gets four bytes a board: height, holes, log risk x 100 as int16. Height 254 opens a run (holes is its stage),
   255 is a death and 253 the end of a run that didn't die. A run's first board is where it starts from. */
#include <dlfcn.h>
#define NO_MAIN
#if BOTH
#include "doomboth.c"
#else
#include "doom.c"
#endif
typedef struct {uint8_t height,holes;int16_t risk;} Mark;
typedef struct {Board b;float v;} At;
static int any;static double stride;static FILE *trace;static int by;static double gap;
enum {Low=-20}; // the log risk written for an empty board
static Mark mark(const Board *b,float v){
 int h=0;for(int j=0;j<10;j++)h+=bitLength(b->cols[j])-__builtin_popcount(b->cols[j]);
 return (Mark){maxHeight(b),h>250?250:h,(int16_t)lrintf(100*(v<-300?-300:v))};
}
static void put(Mark m){if(trace)assert(fwrite(&m,sizeof m,1,trace)==1);}
static double level(Mark m){return by==0?m.height:by==1?m.height+m.holes/3:m.risk/100.;}
// Another network's log risk of a board, averaged over the next piece: src/judge.c built as a library.
static void (*judged)(const uint16_t *,double *);
static float opinion(const Board *b){double x[7],sum=0;judged(b->rows,x);for(int q=0;q<7;q++)sum+=x[q];return log(DISCOUNT*sum/7);}
static void openJudge(void){
 void *lib=dlopen(getenv("JUDGE_LIB"),RTLD_NOW);if(!lib){fprintf(stderr,"%s\n",dlerror());exit(1);}
 void (*start)(const char *)=(void(*)(const char *))dlsym(lib,"judgeOpen");judged=(void(*)(const uint16_t *,double *))dlsym(lib,"judgeRisks");assert(start&&judged);start(getenv("JUDGE"));
}
static At onward(At x,int piece){Board o;float v=greedy(&x.b,piece,&o);o.linesCleared=o.score=o.tetrises=0;return (At){o,judged&&!o.finished?opinion(&o):v};}
static const At Empty={{0},Low};
// Ordinary play. Counts boards at each whole level; with starts, keeps the board that opens each spell above first.
enum {Levels=64};static long seenAt[Levels],below; // below: deaths outside any spell
static void keep(At **list,long k,At x){if(!(k&(k-1)))assert(*list=realloc(*list,(k?2*k:1)*sizeof(At)));(*list)[k]=x;}
static long pool; // with ANY, the boards kept to start from
static long ordinary(uint64_t seed,long n,double first,At **starts){
 LongPieces rng={mix64(seed)};At x=Empty;int inside=0;long k=0;pool=0;put((Mark){254,0,0});put(mark(&x.b,x.v));
 for(long i=0;i<n;i++){
  x=onward(x,nextLongPiece(&rng));
  if(x.b.finished){below+=!inside;put((Mark){255,0,0});x=Empty;inside=0;put((Mark){254,0,0});put(mark(&x.b,x.v));continue;}
  Mark m=mark(&x.b,x.v);put(m);double l=level(m);
  if(!starts){int q=(int)floor(l)+(by==2?Levels-1:0);seenAt[q<0?0:q>=Levels?Levels-1:q]++;continue;}
  if(l>=first&&!inside){inside=1;if(!any)keep(starts,k,x);k++;}
  else if(l<=first-gap)inside=0;
  if(any&&l>=first&&l<first+stride)keep(starts,pool++,x);
 }
 if(starts&&!any)pool=k;
 put((Mark){253,0,0});return k;
}
static void split(char **a){
 openNet(a[2]);uint64_t seed=mix64(atoi(a[3])+77000000ull);long n=atol(a[4]);int runs=atoi(a[5]);
 any=getenv("ANY")&&atoi(getenv("ANY"));if(getenv("JUDGE"))openJudge();by=!strcmp(a[6],"height")?0:!strcmp(a[6],"holes")?1:2;assert(by<2||!strcmp(a[6],"risk"));gap=by==2?1:2;stride=by==2?1.5:1;
 // the first level comes from play of its own, so that it doesn't depend on the spells counted
 long look=n/5;ordinary(seed+1,look,0,0);long above=0;int q=Levels;while(q>0&&above+seenAt[q-1]<=.015*look)above+=seenAt[--q];
 double first=q-(by==2?Levels-1:0),top=by==0?CEILING:by==1?CEILING+8:-.5;
 if(strcmp(a[7],"-")){trace=fopen(a[7],"wb");assert(trace);}int more=getenv("LAST")?atoi(getenv("LAST")):1;
 At *from=0,*to=0;below=0;long k=ordinary(seed+2,n,first,&from);printf("0,%.1f,1,%ld,%ld,%ld\n",first,k,below,n+look);
 LongPieces luck={mix64(seed+3)};
 for(int stage=1;k;stage++){
  double up=first+stage*stride;int last=up>top;long reached=0,died=0,pieces=0,kept=0;to=0;k=pool;assert(k);
  if(last)runs*=more;
  uint64_t shift=mix64(luck.state+stage)%k;
  for(int r=0;r<runs;r++){
   At x=from[((uint64_t)r*k/runs+shift)%k];LongPieces rng={mix64(seed+1000003ull*stage+r)};
   int up_=0;put((Mark){254,stage,0});Mark m=mark(&x.b,x.v);put(m);
   for(;;){
    if(!last&&level(m)>=up){
     if(any){reached+=!up_;up_=1;if(level(m)<up+stride)keep(&to,kept++,x);}
     else{keep(&to,reached++,x);put((Mark){253,1,0});break;}
    }
    x=onward(x,nextLongPiece(&rng));pieces++;
    if(x.b.finished){died+=!up_;put((Mark){255,0,0});break;}
    m=mark(&x.b,x.v);put(m);if(level(m)<=first-gap){put((Mark){253,0,0});break;}
   }
  }
  printf("%d,%.1f,%d,%ld,%ld,%ld\n",stage,first+(stage-1)*stride,runs,reached,died,pieces);free(from);from=to;k=pool=any?kept:reached;
  if(last||!k)break;
 }
 assert(!trace||!fclose(trace));
}
int main(int argc,char **argv){
 if(argc==8&&!strcmp(argv[1],"split"))split(argv);
 else if(argc==6&&!strcmp(argv[1],"play")){openNet(argv[2]);trace=fopen(argv[5],"wb");assert(trace);ordinary(mix64(atoi(argv[3])+88000000ull),atol(argv[4]),0,0);assert(!fclose(trace));}
 else{fprintf(stderr,"see the top of src/regions.c\n");return 2;}
}
