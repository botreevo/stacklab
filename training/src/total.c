// Plays 130-line games and records positions with the Tetrises still to come from each, as `points`, 1200 a Tetris. With
// GENERATOR=1 the player is the 27K network, without search.
// usage: total FIRST_SEED GAMES KEEP DAMAGED NET > records       (GENERATOR=1, linked with turbostack-gen's value.c)
// KEEP positions are kept from each game, chosen evenly over it. A share DAMAGED of the games starts from a board spoiled
// by random landings, with 1 to 130 lines left; the rest start empty with 130.
// Without GENERATOR it is the searching player of searcher.c, whose settings are in the environment, on the network NET.
#if GENERATOR
#define main raceMain
#include "race.c"
#undef main
#else
#include "searcher.c"
#endif
typedef struct {uint32_t game;uint16_t rows[20];uint8_t lines,damaged,topped,slips;int32_t points;uint32_t piece;} Record; // 56 bytes
_Static_assert(sizeof(Record)==56,"record size");
static Board best130(Board b,int p,int end){ // end: the game stops once linesCleared reaches it
#if !GENERATOR
 Board to;searcherMove(&b,p,end,&to);return to;
#else
 Board a[MAXC];int n=choices(&b,p,a),best=0;if(!n){b.finished=1;return b;}
 float top=-INFINITY;
 for(int j=0;j<n;j++){
  int left=end-a[j].linesCleared;
  float u=(a[j].score-b.score)+(a[j].finished||left<=0?0:fastValue(a+j,left));if(u>top){top=u;best=j;}
 }
 return a[best];
#endif
}
static Board quick(Board b,int p){ // play on the way to a spoiled board
#if GENERATOR
 return best130(b,p,b.linesCleared+130);
#else
 gameEnd=b.linesCleared+130;return play(b,p,CAP);
#endif
}
int main(int argc,char **argv){
 assert(argc==6);uint32_t first=strtoul(argv[1],0,10);int games=atoi(argv[2]),keep=atoi(argv[3]);double damaged=atof(argv[4]);
#if GENERATOR
 initTables();assert(gen_load(argv[5]));fastSetup();
#else
 searcherOpen(argv[5]);
#endif
 double total=0;long tops=0,full=0;
 for(int g=0;g<games;g++){
  Pieces rng={first+g},dice={(first+g)^0x9e3779b9u};
  Record r[2048];int n=0,left=130,slips=0,bad=uniform(&dice)<damaged;Board b={0};
  if(bad){
   static const double rates[]={0,.03,.1,.3,1};
   left=1+(int)(uniform(&dice)*130);
   do{
    double rate=rates[(int)(uniform(&dice)*5)];int calm=(int)(uniform(&dice)*60),rough=1+(int)(uniform(&dice)*30);slips=0;b=(Board){0};
    for(int i=0;i<calm+rough&&!b.finished;i++){
     int p=nextPiece(&dice);
     if(i>=calm&&uniform(&dice)<rate){Board a[MAXC];int m=choices(&b,p,a);if(m)b=a[(int)(uniform(&dice)*m)];else b.finished=1;slips++;}
     else b=quick(b,p);
    }
   }while(b.finished);
   b.score=b.linesCleared=b.tetrises=0;
  }
  int end=left;
  while(!b.finished&&b.linesCleared<end){
   assert(n<2048);
   r[n]=(Record){.game=first+g,.lines=end-b.linesCleared,.damaged=bad,.slips=slips,.points=1200*b.tetrises,.piece=n};
   memcpy(r[n].rows,b.rows,sizeof r[n].rows);n++;
   b=best130(b,nextPiece(&rng),end);
  }
  if(!bad){total+=b.tetrises;tops+=b.finished;full++;}
  // The first position always, then a random choice of the rest.
  for(int i=0;i<n&&i<keep;i++){
   int k=i?i+(int)(uniform(&dice)*(n-i)):0;Record t=r[i];r[i]=r[k];r[k]=t;
   r[i].points=1200*b.tetrises-r[i].points;r[i].topped=b.finished;
   assert(fwrite(r+i,sizeof *r,1,stdout)==1);
  }
 }
 fprintf(stderr,"%ld games from empty: %.2f Tetrises, %.2f%% topped out\n",full,total/full,100.*tops/full);
}
