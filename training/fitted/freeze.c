// Freeze decisions valued by a strong player, for fitting many networks to one set.
// usage: freeze SEED DECISIONS ZEN.bin > chunk
//   Without PRUNER the value of a landing is value() as race.c plays it: build with WITHGEN=1 for the mean of the
//   generator (GENERATOR_NET) and the Zen network. With PRUNER=1 SEARCH=K REPLIES=R every surviving landing is
//   searched one piece ahead and the best K of those two pieces ahead, with the pruner (PRUNER_NET, PRUNE) picking replies.
//   PLAYER=file: that Zen network's own greedy play makes half the boards. RANDOM_MOVES=.05 is the share of random moves in
//   half of the teacher's races.
// Every chunk plays its own races, 256 at once, from empty boards at random clocks, after WARM=60 moves in each that aren't
// kept. A race is numbered seed*2^16 + its order in the chunk.
//
// Little-endian. Header: char[4] "TSF1", u32 kind (0 plain, 1 searched), u64 decisions. Record: u16 rows[20] before the move
// (top first, bit 9-x for column x), u16 pieces left counting this one, u8 piece, u8 n landings, u32 race, f32 top, f16 below[n].
// top is the largest value of a surviving landing in thousands of points, without the points this move scores, and
// top-below[i] the value of landing i in the order of choices(). Kind 1 then has f16 own[n], top minus the network's own
// value, u8 depth[n], pieces searched, and a zero byte if n is odd. Entries of landings that die mean nothing.
#ifndef PRUNER
#define PRUNER 0
#endif
#define main race_main
#include "../src/race.c"
#undef main
enum { Races=256, Most=128 };
_Static_assert(RACE_H==CAP,"sets are for races the network was trained on");
typedef struct { Board b; int n; Pieces p; int by; uint32_t id; } Slot; // by: 0 teacher, 1 teacher with random moves, 2 PLAYER
static Slot slot[Races]; static Net player; static Table playerTable;
static void put(const void *p,size_t n){ assert(fwrite(p,1,n,stdout)==n); }
static double seconds(void){ struct timespec t; clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t); return t.tv_sec+1e-9*t.tv_nsec; }
int main(int argc,char **argv){
  assert(argc==4); unsigned seed=atoi(argv[1]); uint64_t want=atoll(argv[2]); assert(seed<65536); char *args[]={"","0",argv[3]}; setup(3,args);
#if PRUNER
  pruneSetup();
#endif
  int own=0,warm=getenv("WARM")?atoi(getenv("WARM")):60; double randomly=getenv("RANDOM_MOVES")?atof(getenv("RANDOM_MOVES")):.05;
  if(getenv("PLAYER")){ FILE *f=fopen(getenv("PLAYER"),"rb"); assert(f&&fread(&player,sizeof player,1,f)==1); fclose(f); build(&player,&playerTable); own=1; }
  // Set apart from race.c's streams, which start at 47,319,980: seeds are hashed.
  Pieces g={(uint32_t)mix64(seed+0x7a11ull)}; uint32_t races=0;
  #define STREAM (Pieces){(uint32_t)mix64(((uint64_t)seed<<32)+races+1)}
  for(int i=0;i<Races;i++){ slot[i]=(Slot){.n=1+(int)(uniform(&g)*RACE_H),.p=STREAM,.by=own?i%4<2?2:i%2:i%2,.id=seed*65536u+races}; races++; }
  int kind=PRUNER?1:0; put("TSF1",4); put(&kind,4); put(&want,8);
  uint64_t kept=0,values=0,moves=0; double t0=seconds();
  for(uint64_t at=0;kept<want;at++){
    if(at==(uint64_t)Races*warm) t0=seconds();
    Slot *z=slot+at%Races; Pieces *p=&z->p; int piece=nextPiece(p),keep=at>=(uint64_t)Races*warm; Board a[MAXC]; int n=choices(&z->b,piece,a),alive=0,k=-1; assert(n<=Most);
    float r[Most],y[Most],net[Most]; uint8_t depth[Most]={0};
    showGame(&z->b,z->n);
    for(int i=0;i<n;i++){ r[i]=a[i].score-z->b.score; y[i]=net[i]=0; if(!a[i].finished&&z->n>1){ net[i]=y[i]=value(a[i],z->n-1); alive=1; } }
#if PRUNER
    if(keep||z->by<2){
      for(int i=0;i<n;i++) if(!a[i].finished&&z->n>1){ y[i]=ahead(a[i],z->n-1,0); depth[i]=1; }
      for(int j=0;j<SEARCH;j++){ // the best of those not yet searched deeper, by their one-piece values
        int m=-1; for(int i=0;i<n;i++) if(depth[i]==1&&(m<0||r[i]+y[i]>r[m]+y[m])) m=i;
        if(m<0) break; depth[m]=3; }
      for(int i=0;i<n;i++) if(depth[i]==3){ y[i]=ahead(a[i],z->n-1,1); depth[i]=2; }
    }
#endif
    float top=-INFINITY,best=-INFINITY,mine=-INFINITY; int deepest=0;
    for(int i=0;i<n;i++) if(!a[i].finished){ if(y[i]>top) top=y[i]; if(depth[i]>deepest) deepest=depth[i]; }
    for(int i=0;i<n;i++) if(!a[i].finished&&depth[i]==deepest&&r[i]+y[i]>best){ best=r[i]+y[i]; k=i; }
    if(alive&&keep){
      top*=.001f; _Float16 below[Most],base[Most]; for(int i=0;i<n;i++){ below[i]=a[i].finished?0:fmaxf(0,top-.001f*y[i]); base[i]=a[i].finished?0:top-.001f*net[i]; }
      uint16_t left=z->n; uint8_t q[2]={piece,n}; put(z->b.rows,40); put(&left,2); put(q,2); put(&z->id,4); put(&top,4); put(below,2*n);
      if(kind){ put(base,2*n); put(depth,n); if(n&1) put("",1); }
      kept++; values+=n;
    }
    moves++;
    if(z->by==2){ k=-1; for(int i=0;i<n;i++){ float v=r[i]; if(!a[i].finished&&z->n>1){ Cache c; a[i].horizon=z->n-1; v+=1000*forward(a+i,&player,&playerTable,&c); } else if(a[i].finished) v=-INFINITY; if(k<0||v>mine){ mine=v; k=i; } } }
    if(z->by==1&&n&&uniform(p)<randomly) k=(int)(uniform(p)*n);
    if(k<0||a[k].finished||--z->n==0){ z->b=(Board){0}; z->n=RACE_H; z->p=STREAM; z->id=seed*65536u+races++; assert(races<65536); } else z->b=a[k];
  }
  double t=seconds()-t0; fflush(stdout); assert(!ferror(stdout));
  fprintf(stderr,"%lu decisions, %.1f landings each, %u races begun, %.1f s, %.3f ms each\n",(unsigned long)kept,(double)values/kept,races,t,1000*t/kept);
}
