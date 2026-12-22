// What several networks' values say, against the points really scored after. For calibrating them: see tools/cohort.py.
// usage: cohort FIRST LAST model [model ...]   build with SYM=2 and CACHES at least the number of models.
// The networks' average, each asked both ways and its larger answer taken, plays 256 races a block from empty, greedily.
// Every STEP=7 pieces from a random start it prints: race, pieces left, points still to come, each network's value.
static float saw_[64];
#define SAW(j,v) saw_[j]=(v)
#define main race_main
#include "race.c"
#undef main
#define STEP 7
int main(int argc,char **argv){
 assert(argc>3);setup(argc-1,argv+1);
 for(int j=atoi(argv[1]);j<=atoi(argv[2]);j++)for(int i=0;i<256;i++){
  Pieces r={47319980+j*256+i};Board b={0};static struct {int left,score;float v[64];} at[RACE_H];int n=0,next=RACE_H-1-i%STEP;
  for(int h=RACE_H;h>0&&!b.finished;h--){
   b=play(b,nextPiece(&r),h);
   if(h-1==next&&next>0){next-=STEP;if(b.finished)break;value(b,h-1);at[n].left=h-1;at[n].score=b.score;memcpy(at[n++].v,saw_,sizeof saw_);}
  }
  for(int k=0;k<n;k++){printf("%d,%d,%d",j*256+i,at[k].left,b.score-at[k].score);for(int m=0;m<count;m++)printf(",%.1f",at[k].v[m]);puts("");}
 }
}
