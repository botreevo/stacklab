// Greedy fixed-length races from empty, on the evaluator's race streams, for Zen networks or
// (GENERATOR=1, linked with turbostack-gen's value.c) the older position-aware network.
// usage: race FIRST_BLOCK LAST_BLOCK model [model ...]; 256 races a block, RACE_H pieces each.
#define ONLYVAL
#ifndef RACE_H
#define RACE_H 340
#endif
#ifndef PLAY_H // plan to the end of the race, or as far as the model was trained
#if CAP<RACE_H
#define PLAY_H CAP
#else
#define PLAY_H RACE_H
#endif
#endif
#if GENERATOR
#include "board.h"
#include <assert.h>
int gen_load(const char *);float gen_value(const uint32_t *,const uint16_t *,int);
static long evaluations;
// That network was trained on lines left in a 130-line game, so its input must stay within 1..130.
// A race is matched to such a game by assuming LEFTOVER cells are still on the board at the end:
// with n pieces left, (4n + cells on the board - LEFTOVER) / 10 lines are still to come. The
// default makes a RACE_H-piece race start at 130.
#ifndef LEFTOVER
#define LEFTOVER (4*RACE_H>1300?4*RACE_H-1300:0)
#endif
static float value(Board b,int n){
 if(b.finished||!n)return 0;
 int cells=4*n-LEFTOVER;for(int i=0;i<20;i++)cells+=__builtin_popcount(b.rows[i]);
 int lines=cells/10;if(lines>130)lines=130;if(lines<1)lines=1;
 evaluations++;return gen_value(b.cols,b.rows,lines);
}
static Board play(Board b,int p,int h){
 Board a[MAXC];int n=choices(&b,p,a),best=0;if(!n){b.finished=1;return b;}
#if ONE_ACTION
 n=placedOneAction;if(!n){b.finished=1;return b;}
#endif
 float top=-INFINITY;
 for(int j=0;j<n;j++){float u=(a[j].score-b.score)+value(a[j],h-1);if(u>top){top=u;best=j;}}
 return a[best];
}
#else
#include "eval.c"
#endif
#include <time.h>
// SEARCH=K looks further ahead, the same way for both networks. The K best placements by greedy
// value are each revalued as the mean over the seven next pieces of the best reply. REPLIES=R looks
// one piece further still: the R best replies are revalued the same way before the best is taken.
#ifndef SEARCH
#define SEARCH 0
#endif
#ifndef REPLIES
#define REPLIES 0
#endif
static long networkCalls;
static int ranked(const Board *b,int piece,int future,Board *a,float *u,int *order,int keep){
 int n=choices(b,piece,a);
#if ONE_ACTION
 n=placedOneAction;
#endif
 for(int j=0;j<n;j++){
  u[j]=(a[j].score-b->score)+value(a[j],future);
  networkCalls+=!a[j].finished&&future>0;
 }
 if(keep>n)keep=n;
 for(int i=0;i<keep;i++){
  int best=-1;
  for(int j=0;j<n;j++){
   int used=0;for(int k=0;k<i;k++)used|=order[k]==j;
   if(!used&&(best<0||u[j]>u[best]))best=j;
  }
  order[i]=best;
 }
 return keep;
}
// Expected points from here with h pieces still to place, looking one piece ahead, or two with deeper set.
static float ahead(Board b,int h,int deeper){
 if(b.finished||h<=0)return 0;
 float sum=0;
 for(int q=0;q<7;q++){
  Board a[MAXC];float u[MAXC];int order[MAXC];
  int plan=h<PLAY_H?h:PLAY_H,k=ranked(&b,q,plan-1,a,u,order,deeper?REPLIES:1);
  if(!k)continue;
  float top=-INFINITY;
  for(int i=0;i<k;i++){
   Board *c=a+order[i];
   float v=deeper?(c->score-b.score)+ahead(*c,plan-1,0):u[order[i]];
   if(v>top)top=v;
  }
  sum+=top;
 }
 return sum/7;
}
static Board decide(Board b,int piece,int h){
#if SEARCH
 Board a[MAXC];float u[MAXC];int order[MAXC];
 int k=ranked(&b,piece,h-1,a,u,order,SEARCH),best=0;if(!k){b.finished=1;return b;}
 float top=-INFINITY;
 for(int i=0;i<k;i++){
  Board *c=a+order[i];float v=(c->score-b.score)+ahead(*c,h-1,REPLIES>0);
  if(v>top){top=v;best=order[i];}
 }
 return a[best];
#else
 return play(b,piece,h);
#endif
}
#if GENERATOR
enum {PLAN=RACE_H};
#else
enum {PLAN=PLAY_H};
#endif
int main(int argc,char **argv){
 if(argc<4){fprintf(stderr,"usage: %s first last model [model ...]\n",argv[0]);return 2;}
#if GENERATOR
 initTables();assert(argc==4&&gen_load(argv[3]));
#else
 setup(argc-1,argv+1);
#endif
 long moves=0;clock_t start=clock();
 printf("block,race,points,topped,tetrises,lines,pieces\n");
 for(int j=atoi(argv[1]);j<=atoi(argv[2]);j++)for(int i=0;i<256;i++){
  Pieces r={47319980+j*256+i};Board b={0};int h=RACE_H;
  for(;h>0&&!b.finished;h--){b=decide(b,nextPiece(&r),h<PLAN?h:PLAN);moves++;}
  printf("%d,%d,%d,%d,%d,%d,%d\n",j,i,b.score,b.finished,b.tetrises,b.linesCleared,RACE_H-h);
 }
 fprintf(stderr,"%.2f us/move, %.1f networks/move (search only), %ld moves\n",1e6*(clock()-start)/CLOCKS_PER_SEC/moves,(double)networkCalls/moves,moves);
}
