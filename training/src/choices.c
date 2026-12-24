/* What does a search choose at given positions, and at what cost? For comparing pruners (PLAN.md, "A pruner that knows boards with holes").
     choices MODEL < positions      a line in: race left rows piece, rows as 60 hex digits, as tools/holelook.py writes them
   A line out: race left piece holes evaluations microseconds score finished rows, the last three of the landing chosen, as src/playout.c wants them. Each from an empty memory.
   PRUNE, PRUNER_NET, ADAPT, PRICE: the player, as in race.c. Build as tools/holelook.sh builds race.c. */
#define main race_main
#include "race.c"
#undef main
#if !PRUNER || !ADAPTIVE || !MEMO
#error "build with -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DMEMO=18"
#endif
int main(int argc,char **argv){
 assert(argc==2);loadNetwork(argv[1]);pruneSetup();adaptiveSetup();int race,left,piece;char rows[64];
 while(scanf("%d %d %63s %d",&race,&left,rows,&piece)==4){
  Board b={0};assert(strlen(rows)==60);for(int i=0;i<20;i++){unsigned v;assert(sscanf(rows+3*i,"%3x",&v)==1);for(int j=0;j<10;j++)if(v>>(9-j)&1)flip(&b,i,j);}
  int holes=0;for(int j=0;j<10;j++)holes+=bitLength(b.cols[j])-__builtin_popcount(b.cols[j]);
  memset(memo,0,sizeof memo);int plan=left<PLAN?left:PLAN;
#if LATER // races longer than the plan, as race.c plays them
  laterWorth=(left-plan)*(getenv("LATER_WORTH")?atof(getenv("LATER_WORTH")):0);
#endif
  long before=networkCalls;struct timespec t0,t1;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t0);Board c=decide(b,piece,plan);clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t1);
  printf("%d %d %d %d %ld %.0f %d %d ",race,left,piece,holes,networkCalls-before,(t1.tv_sec-t0.tv_sec)*1e6+(t1.tv_nsec-t0.tv_nsec)*1e-3,c.score,c.finished);for(int y=0;y<20;y++)printf("%03x",c.rows[y]);putchar('\n');
 }
}
