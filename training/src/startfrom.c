/* What the endless player forecasts from given boards, and what comes when it plays on from them. Built by tools/endlessapp.sh OUT src/startfrom.c.

   startfrom own MODEL SEED BOARDS EVERY      boards from its own endless play, one every EVERY pieces, rows first on a line
   startfrom play MODEL SEED PLAYS OUT < BOARDS     each board (rows first on a line) played on PLAYS times for up to 300 pieces, the same pieces for any model with the same SEED
        OUT gets a Play for each. A line a board: number, height, Tetrises to come as the network's points count them (one n pieces on counts DISCOUNT^n), log risk
        (DISCOUNT^n if it dies in n pieces), and with HEAD=file its forecast of the Tetrises in the next 100 pieces. SHARE=i/n takes only every nth board
   The player is the app's: the best 3 landings by value, each judged by the best reply to all seven next pieces. PRICE is the price on dying in points.
   What's left after 300 pieces is taken from the network's own word on the last board; it counts for a twentieth. */
#define PARTS
#include "closepairs.c"
enum {Far=300};
typedef struct {uint32_t board,play;uint16_t made,died;float soon,risk,luck[Blocks],late;} Played;
// made: Tetrises in 100 pieces. died: the piece that killed, or 0. soon, risk: what came, counted as the network counts. luck: as in closepairs.c, plain sums within 100 pieces. late: the same luck counted by DISCOUNT^n over all of it
int main(int argc,char **argv){
 assert(argc>=6&&getenv("PRICE"));initTables();initBasis();FILE *f=fopen(argv[2],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
 setPrice(atof(getenv("PRICE")));refresh();deeper();if(getenv("HEAD")){f=fopen(getenv("HEAD"),"rb");assert(f&&fread(head,4,D+1,f)==D+1);fclose(f);heads=1;}
 int seed=atoi(argv[3]);float w[7];Board o;
 if(!strcmp(argv[1],"own")){
  ENDLESS(rng,seed);Board b=clean((Board){0});long want=atol(argv[4]),every=atol(argv[5]);
  for(long i=1;want;i++){stepOn(&b,endlessPiece(&rng),&o,w);b=o.finished?clean((Board){0}):o;if(i%every==0){put(&b);putchar('\n');want--;}}
  return 0;
 }
 assert(!strcmp(argv[1],"play"));long plays=atol(argv[4]);f=fopen(argv[5],"wb");assert(f);int i0=0,n0=1;if(getenv("SHARE"))assert(sscanf(getenv("SHARE"),"%d/%d",&i0,&n0)==2);
 char rows[80];
 for(uint32_t id=0;scanf(" %60[0-9a-f]%*[^\n]",rows)==1;id++){
  if((int)(id%n0)!=i0)continue;
  Board start=clean(fromRows(rows));float q,l,first[7];double sum;Cache c;valueOf(&start,&q,&l,&c);worths(&start,first,&sum);
  printf("%u,%d,%.6g,%.6g,%.6g\n",id,maxHeight(&start),q/1.2,l,heads?ofF(&c):-1);fflush(stdout);
  for(long g=0;g<plays;g++){
   LongPieces rng={mix64(((uint64_t)seed<<40)+(uint64_t)id*1000003+g)};Board b=start;Played p={.board=id,.play=g};memcpy(w,first,sizeof w);double weight=1;
   for(int t=1,block=0;t<=Far;t++){
    int piece=endlessPiece(&rng);while(t<=Long&&t>upTo[block])block++;
    float mean=0;for(int j=0;j<7;j++)mean+=w[j]/7;weight*=DISCOUNT;
    if(t<=Long)p.luck[block]+=w[piece]-mean;
    p.late+=weight*(w[piece]-mean);
    stepOn(&b,piece,&o,w);if(o.finished){p.died=t;p.risk=weight;break;}
    if(tetris(&b,&o)){p.soon+=weight;p.made+=t<=Long;}
    b=o;
   }
   if(!p.died){valueOf(&b,&q,&l,&c);p.soon+=weight*q/1.2;p.risk=weight*exp(l);}
   fwrite(&p,sizeof p,1,f);
  }
 }
 fclose(f);
}
