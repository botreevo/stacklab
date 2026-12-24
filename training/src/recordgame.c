/* The record player for 340 pieces, with its own search, in the TurboStack app's games: its piece sequences, NES points.
   recordgame NET FIRST LAST     games FIRST to LAST, a line each, as appgame.c's:
                                 seed,points,pieces,lines,tetrises,topped,boards valued,pruner passes,seconds,points after 250, 500 and 750 pieces
   PIECES=n: a match with no end in lines, n pieces. HOLD=340 is the pieces left it's told all along; COUNT=1 tells it the truth instead (n at most 340).
   Built with -DLINES=130 -DMEMO=0 the game ends at 130 lines, and pieces left are (10 x lines left + LEFTOVER (84) - cells on the board) / 4.
   BOARDS=file writes the board before each move and the choice: seed,move,pieces told,piece,rows,rows after.
   ADAPT, PRICE, PRUNE and PRUNER_NET set the search, as for race.c. tools/recordgame.sh builds and runs it. */
#define main static raceMain
#include "race.c"
#undef main
static int from(const char *name,int otherwise){return getenv(name)?atoi(getenv(name)):otherwise;}
static void put(FILE *f,const Board *b){for(int y=0;y<20;y++)fprintf(f,"%03x",b->rows[y]);}
int main(int argc,char **argv){
 assert(argc==4);char *a[]={"","0",argv[1]};setup(3,a);pruneSetup();adaptiveSetup();
 int pieces=from("PIECES",0),hold=from("HOLD",CAP),count=from("COUNT",0),leftover=from("LEFTOVER",84);static const int rule[5]={0,40,100,300,1200};
 FILE *boards=getenv("BOARDS")?fopen(getenv("BOARDS"),"w"):0;
#ifdef LINES
 assert(!pieces);
#else
 assert(pieces);
#endif
 for(int seed=atoi(argv[2]);seed<=atoi(argv[3]);seed++){
  Pieces r={(uint32_t)seed};Board b={0};int moves=0,nes=0,over=0,part[3]={0};long before=networkCalls,passed=passes;clock_t t=clock();
  while(pieces?moves<pieces:b.linesCleared<130){
   int h=count?pieces-moves:hold,piece=nextPiece(&r);
#ifdef LINES
   h=10*(130-b.linesCleared)+leftover;for(int i=0;i<20;i++)h-=__builtin_popcount(b.rows[i]);h=h/4<1?1:h/4>CAP?CAP:h/4;
#endif
   Board c=decide(b,piece,h);
   if(c.finished&&c.linesCleared==b.linesCleared&&!memcmp(c.rows,b.rows,sizeof b.rows)){over=1;break;} // nowhere to put it
   if(boards){fprintf(boards,"%d,%d,%d,%d,",seed,moves+1,h,piece);put(boards,&b);fputc(',',boards);put(boards,&c);fputc('\n',boards);}
   nes+=rule[c.linesCleared-b.linesCleared];b=c;moves++;
   for(int i=0;i<3;i++)if(moves==250*(i+1))part[i]=nes;
   if(b.finished){over=pieces||b.linesCleared<130;break;}
  }
  for(int i=0;i<3;i++)if(moves<250*(i+1))part[i]=nes;
  printf("%d,%d,%d,%d,%d,%d,%ld,%ld,%.3f,%d,%d,%d\n",seed,nes,moves,b.linesCleared,b.tetrises,over,networkCalls-before,passes-passed,(double)(clock()-t)/CLOCKS_PER_SEC,part[0],part[1],part[2]);fflush(stdout);
 }
 return 0;
}
