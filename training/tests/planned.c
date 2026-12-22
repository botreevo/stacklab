// In a race longer than the network's plan, the search must show the pruner the planned game. It was once told
// that one line was left until the plan reached the end of the race, and kept four times too many replies.
// usage: planned model pruner
#include <stdlib.h>
#include "board.h"
#include "pruner.h"
enum {MOST=1<<22};
static int lines[MOST],cells[MOST],passed;
static void spy(const uint32_t *cols,const uint16_t *rows,int linesLeft,float *z){
 if(passed<MOST){lines[passed]=linesLeft;for(int i=0;i<20;i++)cells[passed]+=__builtin_popcount(rows[i]);passed++;}
 prunerPass(cols,rows,linesLeft,z);
}
#define prunerPass spy
#define PRUNER 1
#define SEARCH 3
#define RACE_H 1000
#define main race_main
#include "race.c"
#undef main
int main(int argc,char **argv){
 assert(argc==3&&RACE_H>2*PLAN);
 setenv("PRUNER_NET",argv[2],1);setenv("PRUNE","99,.8",1);setenv("RACES","0-0",1);
 char *args[]={"race","0","0",argv[1]};race_main(4,args);
 assert(passed>1000&&passed<MOST);
 int early=passed/2; // the plan is full for the first 900 pieces
 for(int i=0;i<early;i++){
  int most=(4*PLAN+cells[i]-LEFTOVER)/10,least=(4*(PLAN-3)+cells[i]-LEFTOVER)/10;
  if(most>MOSTLINES)most=MOSTLINES;if(least>MOSTLINES-2)least=MOSTLINES-2;
  if(lines[i]<least||lines[i]>most){printf("pass %d: the pruner was shown %d lines, not %d to %d\n",i,lines[i],least,most);return 1;}
 }
 printf("%d of %d passes checked: the pruner sees the planned game\n",early,passed);
}
