/* Where the deaths, long games and close calls of a both.c network are, for replays.

   closecalls MODEL PRICE SEED PIECES

   death,SEED,PIECE,AGE        the game that dies placing piece PIECE of the stream (from 1), after AGE pieces
   close,SEED,PIECE,AGE,RISK   the riskiest landing of a spell that got to log risk CLOSE and was survived by WITHIN pieces
   chance,SEED,BIN,LANDINGS,DIED   landings with log risk from -BIN-1 to -BIN, and how many died within WITHIN pieces */
#define TESTING
#include "both.c"
#undef TESTING
#ifndef CLOSE
#define CLOSE -2
#endif
enum {Within=200,Levels=20};
int main(int argc,char **argv){
 assert(argc==5);initTables();initBasis();price=atof(argv[2]);int seed=atoi(argv[3]);long most=atol(argv[4]);
 FILE *f=fopen(argv[1],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
 static long count[Levels],died[Levels];static int past[Within];float peak=-INFINITY;long peakAt=0,peakAge=0;
 ENDLESS(rng,seed);Board b={0};long age=0;
 for(long n=1;n<=most;n++){
  Base base;Cache c;Board a;b.horizon=1;ready(&b,&s.target,&slow,&base,&c);
  Pair x=pick(&b,endlessPiece(&rng),&s.target,&slow,&base,&a);
  if(a.finished){
   printf("death,%d,%ld,%ld\n",seed,n,age);fflush(stdout);
   for(long k=1;k<=age&&k<=Within;k++)died[past[(age-k)%Within]]++;
   age=0;b=(Board){0};peak=-INFINITY;continue;
  }
  int bin=(int)floor(-x.risk);if(bin>Levels-1)bin=Levels-1;count[bin]++;past[age++%Within]=bin;
  if(x.risk>=CLOSE&&x.risk>peak){peak=x.risk;peakAt=n;peakAge=age;}
  if(peak>=CLOSE&&n-peakAt>=Within){printf("close,%d,%ld,%ld,%.2f\n",seed,peakAt,peakAge,peak);fflush(stdout);peak=-INFINITY;}
  b=a;b.linesCleared=b.score=b.tetrises=0;
 }
 printf("end,%d,%ld,%ld\n",seed,most,age);
 for(int i=0;i<Levels;i++)if(count[i])printf("chance,%d,%d,%ld,%ld\n",seed,i,count[i],died[i]);
}
