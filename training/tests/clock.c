/* A dial with a clock (CLOCKED): widened from a dial network it plays as before, values are the same cached and in full,
   the clock runs down and starts again on the same board, and the target for one piece left is the best clear on offer. */
#define CHECKING
#include "selfprice.c"
int main(int argc,char **argv){
 assert(argc==2);char from[500];sprintf(from,"both:%s",argv[1]);init(1);setPrice(1200*100.);begin(from);refresh();
 Pieces r={5};double most=0,worst=0;Board b={0};
 for(int i=0;i<3000;i++){
  int n=1+i%CLOCKED;Cache c;b.horizon=DIAL+1+n;float v=forward(&b,&s.target,&slow,&c),w=cached(&b,&s.target,&c);worst=fmax(worst,fabs(v-w));
  setPrice(fmin(DIAL_HIGH,fmax(DIAL_LOW,1200*CLOCKWORTH*n)));b.horizon=1;most=fmax(most,fabs(v-forward(&b,&s.target,&slow,&c)));
  Base base;Board a;ready(&b,&s.target,&slow,&base,&c);pick(&b,nextPiece(&r),&s.target,&slow,&base,&a);if(a.finished)a=(Board){0};a.score=a.linesCleared=a.tetrises=0;b=a;
 }
 assert(most<2e-5&&worst<2e-5);
 dialLuck.state=9;for(int j=0;j<Streams;j++)live[j].horizon=firstSetting(j);
 long clocks=0,ones=0,restarts=0;static int was[Streams];for(int j=0;j<Streams;j++)was[j]=live[j].horizon;
 for(int u=0;u<200;u++){
  collectBoth();
  for(int i=0;i<N;i++)if(buf[i].b.horizon>DIAL+1){
   clocks++;if(buf[i].b.horizon!=DIAL+2)continue;
   ones++;double sum=0;for(int p=0;p<7;p++){Board c[MAXC];int m=choices(&buf[i].b,p,c),top=0;for(int k=0;k<m;k++)if(c[k].score-buf[i].b.score>top)top=c[k].score-buf[i].b.score;sum+=top;}
   assert(fabs(buf[i].y-sum/7000)<1e-5);
  }
  for(int j=0;j<Streams;j++){int h=live[j].horizon;assert((h>DIAL+1)==onClock(j));if(onClock(j))restarts+=h>was[j];was[j]=h;}
 }
 assert(ones>0&&restarts>0&&fabs(clocks/(200.*N)-(Streams+2)/3/(double)Streams)<.01);
 printf("clock: as the dial within %.0e, cached within %.0e, %ld restarts\n",most,worst,restarts);
}
