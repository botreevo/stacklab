// The ten-Tetris table (ten.h): on random boards of play from an empty board with 10 pieces to come, each value is the mean
// over seven pieces of the best next one. Lost boards are 0, and the value of the empty board matches the chance measured by play.
#define ONLYVAL 1
#include "../src/eval.c"
int main(void){
 initTables();tenSetup();Pieces r={11};long boards=0,alive=0;double sum=0,sq=0;int wins=0;enum {G=400000};
 Board zero={0};float start;assert(tenKnown(&zero,10,&start));
 for(int g=0;g<G;g++){
  Board b={0};int explore=g%2; // odd games try landings at random, to reach more boards
  for(int h=10;h>0;h--){
   float v;int known=tenKnown(&b,h,&v);assert(known);
   if(g<20000){double mean=0;for(int q=0;q<(h==1?1:7);q++){Board a[MAXC];int n=choices(&b,q,a);double top=0;for(int j=0;j<n;j++){float u=0;if(h==1)u=a[j].linesCleared-b.linesCleared==4&&!maxHeight(a+j);else tenKnown(a+j,h-1,&u);if(u>top)top=u;}mean+=top/(h==1?1:7);}
    boards++;alive+=v>0;assert(fabs(mean-v)<1e-6);}
   if(v==0)break;
   int p=h==1?0:nextPiece(&r);Board a[MAXC];int n=choices(&b,p,a),best=0,alivers=0;float top=-1;
   for(int j=0;j<n;j++){float u=0;if(h==1)u=a[j].linesCleared-b.linesCleared==4;else tenKnown(a+j,h-1,&u);if(explore&&u>0&&uniform(&r)<1./++alivers){best=j;top=2;}else if(u>top&&!(explore&&top==2)){top=u;best=j;}}
   if(h==1&&!explore)wins+=top==1;
   b=a[best];if(b.finished)break;
  }
 }
 double p=2.*wins/G,e=sqrt(start*(1-start)/(G/2));printf("%ld boards agree, %ld of them alive; from empty %.5f by the table, %.5f by play (error %.5f)\n",boards,alive,start,p,e);
 assert(fabs(p-start)<4*e);
}
