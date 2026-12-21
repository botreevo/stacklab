// Greedy fixed-length races from empty, on the evaluator's race streams, for Zen networks or
// (GENERATOR=1, linked with turbostack-gen's value.c) the older position-aware network.
// usage: race FIRST_BLOCK LAST_BLOCK model [model ...]; 256 races a block, RACE_H pieces each.
#define ONLYVAL
#ifndef RACE_H
#define RACE_H 325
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
// That network was trained on lines left in a 130-line game. With n pieces left, the most lines
// that can still clear is (4n + cells on the board) / 10.
static float value(Board b,int n){
 if(b.finished||!n)return 0;
 int cells=4*n;for(int i=0;i<20;i++)cells+=__builtin_popcount(b.rows[i]);
 evaluations++;return cells<10?0:gen_value(b.cols,b.rows,cells/10);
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
  for(;h>0&&!b.finished;h--){b=play(b,nextPiece(&r),h<PLAN?h:PLAN);moves++;}
  printf("%d,%d,%d,%d,%d,%d,%d\n",j,i,b.score,b.finished,b.tetrises,b.linesCleared,RACE_H-h);
 }
 fprintf(stderr,"%.2f us/move, %ld moves\n",1e6*(clock()-start)/CLOCKS_PER_SEC/moves,moves);
}
