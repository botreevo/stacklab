/* How much does the next piece matter? Deal each of the seven on the same boards and play on, many times.

   orders PLAYER SEED BOARDS TIMES LENGTH GAP   with the player's settings in the environment, as for mode.c
   Boards come from the player's own games with ordinary pieces, GAP pieces apart, a new game after each death. From each
   board every piece is dealt in turn, then LENGTH-1 ordinary ones, with the same later pieces for all seven.
   JUDGE=lib and JUDGE_MODEL with ABOVE=x take only boards where the judge's average risk of the seven has a log above x.

   In a build with BUDGETS, BUDGET=b, MODIFIER=file and BUDGET_RULE have the modifier (modifier.h) deal every piece but the one
   tried, in the games the boards come from too, to a player that is told b. The seven share exponential draws instead.

   A line for each board: seed,board,pieces into its game,rows, then for each of 20 batches (TIMES in all) and each piece
   (IOJLSZT) the Tetrises and the deaths, as 20 x 7 pairs. tools/orders.py compares judges with them. */
#define PLAYERS_ONLY
#include "mode.c"
enum {Batches=20};
#if BUDGETS
static int modified;
static int next(const Board *b,LongPieces *rng){
 if(!modified)return endlessPiece(rng);
 double p[7],low=INFINITY;int k=0;modOdds(b,p);
 for(int i=0;i<7;i++){rng->state+=0x9e3779b97f4a7c15ull;double e=-log(((mix64(rng->state)>>11)+.5)*0x1p-53)/p[i];if(e<low){low=e;k=i;}}
 return k;
}
static Board empty(void){Board b={0};b.budget=modified;return b;}
#else
#define next(b,rng) endlessPiece(rng)
static Board empty(void){return (Board){0};}
#endif
int main(int argc,char **argv){
 assert(argc==7);openPlayer(argv[1]);int seed=atoi(argv[2]),boards=atoi(argv[3]),each=atoi(argv[4])/Batches,length=atoi(argv[5]),gap=atoi(argv[6]);assert(each>0);
 lapse=getenv("LAPSE")?atof(getenv("LAPSE")):0;const char *m=getenv("MISTAKE");mistake=!m||!strcmp(m,"random")?Random:!strcmp(m,"near")?Near:Lesser;
 slips.state=(uint32_t)seed*2654435761u^0x51a95e11u;
#if BUDGETS
 if(getenv("BUDGET")){modified=1;budgetTo(atof(getenv("BUDGET")));rule=ruleOf(getenv("BUDGET_RULE"));modRead(getenv("MODIFIER"));}
#endif
 void (*risks)(const uint16_t*,double*)=0;double above=-INFINITY;
 if(getenv("ABOVE")){
  above=atof(getenv("ABOVE"));void *lib=dlopen(getenv("JUDGE"),RTLD_NOW|RTLD_LOCAL);if(!lib){fprintf(stderr,"%s\n",dlerror());return 1;}
  ((void(*)(const char*))dlsym(lib,"judgeOpen"))(getenv("JUDGE_MODEL"));risks=(void(*)(const uint16_t*,double*))dlsym(lib,"judgeRisks");
 }
 ENDLESS(rng,seed);Board b=empty();long age=0;int wait=gap;
 for(int i=0;i<boards;){
  b=place(b,next(&b,&rng));age++;if(b.finished){b=empty();age=0;}b.linesCleared=b.score=b.tetrises=0;
  if(--wait>0)continue;
  if(risks){double x[7],t=0;risks(b.rows,x);for(int q=0;q<7;q++)t+=x[q];if(log(t/7)<=above)continue;}
  wait=gap;printf("%d,%d,%ld,",seed,i,age);for(int r=0;r<20;r++)printf("%03x",b.rows[r]);
  for(int g=0;g<Batches;g++)for(int q=0;q<7;q++){
   long tetrises=0,deaths=0;
   for(int k=0;k<each;k++){
    LongPieces later={mix64(mix64((uint64_t)seed*1000003+i)+(uint64_t)g*each+k)};Board c=b;
    for(int n=0;n<length;n++){c=place(c,n?next(&c,&later):q);if(c.finished){deaths++;break;}tetrises+=c.linesCleared==4;c.linesCleared=c.score=c.tetrises=0;}
   }
   printf(",%ld,%ld",tetrises,deaths);
  }
  puts("");fflush(stdout);i++;
 }
}
