// trouble SEED RACES PLAYOUTS MODEL NES_MODEL : does the player overrate boards in trouble, and does another way of choosing there save it?
// A board is in trouble when it has a hole and its second-lowest column is 10 or more. The player (ADAPT, PRICE, PRUNER_NET) plays
// 340-piece races. The first board in trouble with 60 or more pieces left is kept, chosen before its piece is known and never by what
// followed. For comparison, the next race gives its board with the same pieces left, if that one isn't in trouble.
// From each, every way of playing goes on to the end with the same fresh pieces. They differ only on boards in trouble:
//   0 the player   1 its price / 10 there   2 / 100   3 the NES-trained network with its own search there (NES_ADAPT, NES_PRICE, NES_PRUNER)
//   4 the player without search   5 the same, with the NES-trained network without search there.      Ordinary boards get only 0 and 4.
// A line a playout: seed,race,trouble,left,height,second-lowest,holes,value,way,playout,points from here,luck in them,pieces lived,moves in trouble
// Points are 1200 a Tetris. Luck is as in headroom.c, by MODEL without search. Build it twice, for each network's scoring: see tools/trouble.sh.
#define main static race_main // unused
#include "race.c"
#undef main
#if !PRUNER || !ADAPTIVE
#error "build with -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3"
#endif
void nesOpen(const char*);void nesMove(const Board*,int,int,int,Board*);
#if NES_HALF
void nesOpen(const char *path){loadNetwork(path);pruneSetup();adaptiveSetup();}
void nesMove(const Board *b,int piece,int h,int search,Board *to){showGame(b,h);*to=search?adaptive(*b,piece,h):play(*b,piece,h);}
#else
static int second,holes;
static int trouble(const Board *b){
 int low=99;second=99;holes=0;
 for(int j=0;j<10;j++){int t=bitLength(b->cols[j]);holes+=t-__builtin_popcount(b->cols[j]);if(t<low){second=low;low=t;}else if(t<second)second=t;}
 return holes&&second>=10;
}
static float pieceValues(const Board *b,int left,float *f){ // as in headroom.c
 float z[Scores],*scores=0,sum=0;if(b->finished||left<=0){memset(f,0,7*sizeof*f);return 0;}
 if(pruneReplies)prunePass(b,left,scores=z);
 for(int q=0;q<7;q++){Board a[MAXC];float u[MAXC];int o[1];f[q]=ranked(b,q,left-1,a,u,o,1,scores,0)?u[o[0]]:0;sum+=f[q];}
 return sum/7;
}
static float usual;
static Board choose(Board b,int piece,int h,int way,int bad){
 if(bad&&(way==3||way==5)){Board a;nesMove(&b,piece,h,way==3,&a);a.score=b.score+1200*(a.tetrises-b.tetrises);return a;}
 showGame(&b,h);if(way>=4)return play(b,piece,h);
 price=bad&&way==1?usual/10:bad&&way==2?usual/100:usual;Board a=adaptive(b,piece,h);price=usual;return a;
}
static void judge(uint32_t seed,int race,int bad,Board b,int h,int playouts){
 trouble(&b);int height=maxHeight(&b),s0=second,h0=holes;showGame(&b,h);float v=value(b,h);b.score=0;
 for(int r=0;r<playouts;r++)for(int way=0;way<6;way++){
  if(!bad&&way&&way!=4)continue;
  Pieces q={(uint32_t)mix64(((uint64_t)(seed*4096u+race)<<32)+2*r+bad+0x7b1ull)};Board c=b;int left=h,in=0;float luck=0,f[7];
  for(;left>0&&!c.finished;left--){
   int piece=nextPiece(&q),t=trouble(&c);showGame(&c,left);float mean=pieceValues(&c,left,f);luck+=f[piece]-mean;in+=t;c=choose(c,piece,left,way,t);
  }
  printf("%u,%d,%d,%d,%d,%d,%d,%.1f,%d,%d,%d,%.1f,%d,%d\n",seed,race,bad,h,height,s0,h0,v,way,r,c.score,luck,c.finished?h-left:h+1,in);
 }
 fflush(stdout);
}
int main(int argc,char **argv){
 assert(argc==6);loadNetwork(argv[4]);pruneSetup();adaptiveSetup();usual=price;
 setenv("ADAPT",getenv("NES_ADAPT"),1);setenv("PRICE",getenv("NES_PRICE"),1);setenv("PRUNER_NET",getenv("NES_PRUNER"),1);nesOpen(argv[5]);
 uint32_t seed=atoi(argv[1]);int races=atoi(argv[2]),playouts=atoi(argv[3]),want=0,died=0,found=0;
 for(int race=0;race<races;race++){
  Pieces p={(uint32_t)mix64(((uint64_t)seed<<32)+race+0x7a0ull)};Board b={0},kept={0},other={0};int at=0,same=0,h=RACE_H;
  for(;h>0&&!b.finished;h--){
   int bad=trouble(&b);
   if(!at&&bad&&h>=60){kept=b;at=h;}
   if(h==want&&!bad){other=b;same=h;}
   b=choose(b,nextPiece(&p),h,0,0);
  }
  want=at?at:want&&!same?want:0;died+=b.finished;found+=at>0;
  if(at)judge(seed,race,1,kept,at,playouts);
  if(same)judge(seed,race,0,other,same,playouts);
 }
 fprintf(stderr,"seed %u races %d in trouble %d topped out %d\n",seed,races,found,died);
}
#endif
