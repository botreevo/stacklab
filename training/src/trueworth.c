// How far a network's values are from what really happens next, on the boards different players meet.
// trueworth SEED SECONDS model > samples.csv, built and run like the adaptive player (PRUNER=1 ADAPTIVE=1).
// Kinds: 0 greedy player's own boards, 1 the searching player's own boards, 2 boards its search valued as the
// best reply to some piece, 3 any board its search valued. All are after a placement, with `left` pieces to come.
// Each is played on twice by the searching player and four times by the greedy one, always on fresh pieces.
#define SEARCH 1
#define PRUNER 1
#define ADAPTIVE 1
static void valued();
#define VALUED(b,a,u,n,future,root) valued(b,a,u,n,future,root)
#define main race_main
#include "race.c"
#undef main
typedef struct {Board b;int left;float v;} Sample;
static Pieces dice;static int sampling;static long calls,boards;static Sample top,any;
static void valued(const Board *b,Board *a,float *u,int n,int future,int root){
 if(!sampling||root||future<1)return;
 int best=-1;
 for(int j=0;j<n;j++){
  if(best<0||u[j]>u[best])best=j;
  if(!a[j].finished&&uniform(&dice)*++boards<1)any=(Sample){a[j],future,u[j]-(a[j].score-b->score)};
 }
 if(best>=0&&!a[best].finished&&uniform(&dice)*++calls<1)top=(Sample){a[best],future,u[best]-(a[best].score-b->score)};
}
static Board greedy(Board b,int piece,int h){
 Board a[MAXC];float u[MAXC];int o[1];
 if(!ranked(&b,piece,h-1,a,u,o,1,0,1)){b.finished=1;return b;}
 return a[o[0]];
}
static Board next(Board b,int piece,int h,int search){showGame(&b,h);return search?decide(b,piece,h):greedy(b,piece,h);}
static void report(int kind,int game,int h,Sample s){
 int holes=0;for(int j=0;j<10;j++)holes+=bitLength(s.b.cols[j])-__builtin_popcount(s.b.cols[j]);
 printf("%d,%d,%d,%d,%d,%d,%.1f",kind,game,h,s.left,maxHeight(&s.b),holes,s.v);
 for(int k=0;k<6;k++){
  Board b=s.b;int n=s.left;
  for(;n>0&&!b.finished;n--)b=next(b,nextPiece(&dice),n,k<2);
  printf(",%d,%d",b.score-s.b.score,b.finished);
 }
 putchar('\n');fflush(stdout);
}
int main(int argc,char **argv){
 assert(argc==4);loadNetwork(argv[3]);pruneSetup();adaptiveSetup();
 dice=(Pieces){(uint32_t)atoll(argv[1])};time_t end=time(0)+atoi(argv[2]);
 puts("kind,game,h,left,height,holes,value,s1,d1,s2,d2,g1,e1,g2,e2,g3,e3,g4,e4");
 for(int game=0;time(0)<end;game++)for(int search=0;search<2;search++){
  Board b={0};
  for(int h=RACE_H;h>1&&!b.finished;h--){
   int pick=uniform(&dice)*RACE_H<4;sampling=pick&&search;calls=boards=0;
   b=next(b,nextPiece(&dice),h,search);sampling=0;
   if(!pick)continue;
   Sample t=top,x=any;long c=calls,m=boards;
   if(!b.finished)report(search,game,h,(Sample){b,h-1,value(b,h-1)});
   if(c)report(2,game,h,t);
   if(m)report(3,game,h,x);
  }
 }
}
