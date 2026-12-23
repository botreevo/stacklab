/* What chance of living through the plan does a network give the boards of recorded races? By its own survival output, for a plan
   of CAP pieces, on every tenth board with at least 2*CAP pieces left. tools/alive.py sets that beside what happened.

   alive GAMES MODEL        GAMES is what race.c writes with TIMES=file. Build it in the network's shape and scoring, as race.c

   A line for each board: block,race,left,height,dies. dies is one less the chance.
   SPREAD=n in the environment gives n random boards one or two landings after each instead, as a search meets them, the same ones in every
   build. FEATURES=file writes the last layer the survival output reads, D floats a board, to refit that output on it. */
#define main race_main
#include "race.c"
#undef main
#ifndef FROM_LEFT
#define FROM_LEFT (2*CAP)
#endif
int main(int argc,char **argv){
 assert(argc==3);loadNetwork(argv[2]);FILE *f=fopen(argv[1],"r");assert(f);static char line[400];puts("block,race,left,height,dies");
 int spread=getenv("SPREAD")?atoi(getenv("SPREAD")):0;FILE *features=getenv("FEATURES")?fopen(getenv("FEATURES"),"wb"):0;
 while(fgets(line,sizeof line,f)){
  int block,race,left,piece,height,got,at;double us;if(!strncmp(line,"block",5))continue;
  assert(sscanf(line,"%d,%d,%d,%d,%d,%lf,%d,%n",&block,&race,&left,&piece,&height,&us,&got,&at)==7);
  if(left<FROM_LEFT||left%10)continue;
  Board b={0};for(int y=20-height,k=at;y<20;y++,k+=3){int r;assert(sscanf(line+k,"%3x",&r)==1);for(int j=0;j<10;j++)if(r>>(9-j)&1)flip(&b,y,j);}
Board from=b;Pieces r={(uint32_t)(block*256+race)*1009u+(uint32_t)left};
  for(int k=0;k<(spread?spread:1);k++){
  if(spread){
   Board a[MAXC];int n=choices(&from,piece,a);if(!n)break;
   b=a[(int)(uniform(&r)*n)];if(k%2&&(n=choices(&b,nextPiece(&r),a)))b=a[(int)(uniform(&r)*n)];
   if(b.finished)continue;
  }
#if DIALRACE // a dial's own chance of dying, as many pieces ahead as its discount reaches, with a life priced for the pieces left
  (void)features;turnTo(left);float risk;b.horizon=1;bothAt(0,&b,&s.target,&slow,&risk);printf("%d,%d,%d,%d,%.4g\n",block,race,left,maxHeight(&b),exp(risk));
#else
  b.horizon=CAP;Cache c;network(&b,0,&c);printf("%d,%d,%d,%d,%.6f\n",block,race,left,maxHeight(&b),1-probability(nets,&c));
  if(features)fwrite(c.sum,sizeof(float),D,features);
#endif
  }
 }
}
