/* A points network with a survival network as its brake. Of the landings that are safe enough, take the one
   the points network likes best.
   usage: brake POINTS RISK FACTOR FLOOR SEED PIECES DEATHS
   A landing is safe enough if its log risk is within log(FACTOR) of the safest landing's, or below FLOOR
   (a log risk, or -inf for no floor). FACTOR 1 with no floor is the survival network alone, inf the points
   network alone. POINTS was trained by src/zen.c with this CAP and plans CAP pieces ahead. RISK is from
   src/live.c, built with START if that was. Output is as src/survive.c, then the share of moves on which
   the brake refused the points network's favourite. */
#define main unused_main
#include "zen.c"
#undef main
#ifndef START
#define START 0
#endif
static Net risk;static Table riskTable;
static void load(const char *name,Net *net,Table *table){
 FILE *f=fopen(name,"rb");assert(f&&fread(net,sizeof *net,1,f)==1&&fgetc(f)==EOF);fclose(f);build(net,table);
}
int main(int argc,char **argv){
 if(argc!=8){fprintf(stderr,"usage: %s POINTS RISK FACTOR FLOOR SEED PIECES DEATHS\n",argv[0]);return 2;}
 initTables();initBasis();load(argv[1],&s.target,&slow);load(argv[2],&risk,&riskTable);
 // live.c builds with CAP=1 and always shows the network a clock of 1. At n=CAP the clock inputs are the same.
 double slack=log(atof(argv[3])),floor=atof(argv[4]);int seed=atoi(argv[5]);long most=atol(argv[6]),limit=atol(argv[7]);
 Pieces rng={seed*2654435761u+12345};Board b={0};long pieces=0,died=0,points=0,braked=0,clears[5]={0};clock_t start=clock();
 while(pieces<most&&died<limit){
  Base p,r;Cache scratch;Board c[MAXC];float danger[MAXC];int n=choices(&b,nextPiece(&rng),c),best=-1,want=-1;pieces++;
  b.horizon=CAP;prepare(&b,&risk,&riskTable,&r,&scratch);
  double low=INFINITY;
  for(int i=0;i<n;i++)if(!c[i].finished){c[i].horizon=CAP;danger[i]=nearby(&r,c+i,&risk,&riskTable)+START;if(danger[i]<low)low=danger[i];}
  if(low==INFINITY){died++;b=(Board){0};continue;}
  double cut=low+slack>floor?low+slack:floor;
  b.horizon=CAP-1;prepare(&b,&s.target,&slow,&p,&scratch);
  float top=-INFINITY,most_wanted=-INFINITY;
  for(int i=0;i<n;i++)if(!c[i].finished){
   c[i].horizon=CAP-1;float v=c[i].score+1000*nearby(&p,c+i,&s.target,&slow);
   if(v>most_wanted){most_wanted=v;want=i;}
   if(danger[i]<=cut&&v>top){top=v;best=i;}
  }
  braked+=best!=want;b=c[best];clears[b.linesCleared]++;points+=LINE_SCORES[b.linesCleared];
  b.linesCleared=b.score=b.tetrises=0;
 }
 printf("brake,%d,%d,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%.2f,%.4f\n",CEILING,seed,pieces,died,points,clears[1],clears[2],clears[3],clears[4],(double)(clock()-start)/CLOCKS_PER_SEC,(double)braked/pieces);
}
