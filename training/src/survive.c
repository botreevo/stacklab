/* How long hand-made players live. Greedy, no lookahead, pieces drawn independently.
   usage: survive PLAYER SEED PIECES DEATHS     PLAYER 0 Dellacherie, 1 BCTS (Thiery and Scherrer, 2009)
   Plays whole lives from an empty board, stopping at PIECES pieces or DEATHS top-outs. Prints:
   player,ceiling,seed,pieces,deaths,points,singles,doubles,triples,tetrises,seconds
   Pieces per life is pieces/deaths: the life cut off at the end counts its pieces, not a death. */
#include "board.h"
#include <assert.h>
#include <time.h>
enum {Landing,Eroded,RowTurns,ColTurns,Holes,Wells,Depth,HoleRows,Features};
static const double WEIGHTS[2][Features]={{-1,1,-1,-1,-4,-1,0,0},{-12.63,6.60,-9.22,-19.77,-13.08,-10.49,-1.61,-24.04}};
static void features(const Board *b,double *f){
 int up=0,cover=0,run[10]={0},stack[10]={0};
 f[RowTurns]=f[ColTurns]=f[Holes]=f[Wells]=f[Depth]=f[HoleRows]=0;
 for(int i=0;i<20;i++){
  int r=b->rows[i],w=r<<1|0x801,holes=cover&~r&0x3ff,well=~r&(r<<1|1)&(r>>1|0x200)&0x3ff;
  f[RowTurns]+=__builtin_popcount((w^w>>1)&0x7ff);
  f[ColTurns]+=__builtin_popcount(r^up);
  f[Holes]+=__builtin_popcount(holes);f[HoleRows]+=holes!=0;
  for(int j=0;j<10;j++){
   run[j]=well>>j&1?run[j]+1:0;f[Wells]+=run[j];
   if(holes>>j&1)f[Depth]+=stack[j];            // full cells resting directly on this hole
   stack[j]=r>>j&1?stack[j]+1:0;
  }
  up=r;cover|=r;
 }
 f[ColTurns]+=__builtin_popcount(up^0x3ff);      // the floor counts as full
}
static double judge(const Board *was,const Board *b,int grid,int row,const double *w){
 double f[Features],v=0;int top=9,bottom=0,own=0,lines=b->linesCleared-was->linesCleared;
 for(int i=0;i<4;i++)if(grid>>(12-4*i)&15){if(i<top)top=i;if(i>bottom)bottom=i;}
 f[Landing]=19-(row+bottom)+(bottom-top)/2.;
 if(lines)for(int i=top;i<=bottom;i++){
  int mine=__builtin_popcount(grid>>(12-4*i)&15);
  if(row+i>=0&&__builtin_popcount(was->rows[row+i])+mine==10)own+=mine;
 }
 features(b,f);f[Eroded]=lines*own;
 for(int i=0;i<Features;i++)v+=w[i]*f[i];
 return v;
}
#ifndef TEST
int main(int argc,char **argv){
 assert(argc==5);int player=atoi(argv[1]),seed=atoi(argv[2]);long most=atol(argv[3]),limit=atol(argv[4]);
 assert(player==0||player==1);
 initTables();Pieces rng={seed*2654435761u+12345};Board b={0};
 long pieces=0,deaths=0,points=0,clears[5]={0};clock_t start=clock();
 while(pieces<most&&deaths<limit){
  int g[MAXC],r[MAXC],c[MAXC],h[10],n=placements(&b,nextPiece(&rng),g,r,c,h);double top=-INFINITY;Board best;best.finished=1;
  for(int k=0;k<n;k++){
   Board a=after(&b,g[k],r[k],c[k]);if(a.finished)continue;
   double v=judge(&b,&a,g[k],r[k],WEIGHTS[player]);if(v>top){top=v;best=a;}
  }
  pieces++;
  if(best.finished){deaths++;b=(Board){0};continue;} // no landing survives. Points of a fatal move are not counted
  int lines=best.linesCleared;clears[lines]++;points+=LINE_SCORES[lines];
  b=best;b.linesCleared=b.score=b.tetrises=0;
 }
 printf("%s,%d,%d,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%.2f\n",player?"BCTS":"Dellacherie",CEILING,seed,pieces,deaths,points,clears[1],clears[2],clears[3],clears[4],(double)(clock()-start)/CLOCKS_PER_SEC);
}
#endif
