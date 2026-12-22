/* Does a both.c network's risk match what happens to it? Clean play, no random spells.

   calibrate MODEL PRICE SEED PIECES

   Every landing it chooses has a predicted risk R, meant to be the expected DISCOUNT^(pieces until death).
   For each unit of log R this prints how many landings there were, the sum of their predictions and the sum of
   what followed. In steady play the last two sums should agree, in every row and overall. A row with a larger
   outcome than prediction is a risk the player underprices. Rows can be added over seeds:
   seed, pieces, log risk, landings, predicted, real, died on the next piece. A last row has the deaths and
   the singles, doubles, triples and Tetrises. tools/tetris_score.py runs it and adds up. */
#define TESTING
#include "both.c"
#undef TESTING
enum {Bins=41,Past=1500}; // DISCOUNT^1500 is under a millionth
int main(int argc,char **argv){
 assert(argc==5);initTables();initBasis();price=atof(argv[2]);int seed=atoi(argv[3]);long most=atol(argv[4]);
 FILE *f=fopen(argv[1],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
 static long count[Bins],died[Bins];static double said[Bins],was[Bins];static int past[Past];
 ENDLESS(rng,seed);Board b={0};long age=0,deaths=0,clears[5]={0};
 for(long n=0;n<most;n++){
  Base base;Cache c;Board a;b.horizon=1;ready(&b,&s.target,&slow,&base,&c);
  Pair x=pick(&b,endlessPiece(&rng),&s.target,&slow,&base,&a);
  if(a.finished){
   deaths++;double w=1;
   for(long k=1;k<=age&&k<=Past;k++){w*=DISCOUNT;was[past[(age-k)%Past]]+=w;if(k==1)died[past[(age-1)%Past]]++;}
   age=0;b=(Board){0};continue;
  }
  int bin=(int)floor(-x.risk);if(bin>Bins-1)bin=Bins-1;
  count[bin]++;said[bin]+=exp(x.risk);past[age++%Past]=bin;clears[a.linesCleared]++;
  b=a;b.linesCleared=b.score=b.tetrises=0;
 }
 for(int i=0;i<Bins;i++)if(count[i])printf("%d,%ld,%d,%ld,%.6g,%.6g,%ld\n",seed,most,-i,count[i],said[i],was[i],died[i]);
 printf("total,%d,%ld,%ld,%ld,%ld,%ld,%ld\n",seed,most,deaths,clears[1],clears[2],clears[3],clears[4]);
}
