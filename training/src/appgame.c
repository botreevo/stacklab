/* The TurboStack app's own game (voltrevo/turbostack, branch wac): 130 lines from an empty board, NES points, the app's piece sequences, played
   by the app's network or one of ours with the app's search: the SEARCH=3 landings best by value are judged again one piece ahead.
   appgame play PLAYER FIRST LAST     games FIRST to LAST, a line each: seed,points,pieces,lines,tetrises,topped,boards valued,pruner passes,seconds
   appgame value PLAYER < BOARDS      a line a board, LINES_LEFT,ROWS (20 x 3 hex digits from the top, bit 9-x for column x): points still to come,
                                      without search and, for the app's networks, with it
   PLAYER is app:FILE.weights, a dual network of the app's (docs in src/value.wac there), or ours:FILE.bin, SPATIAL=1 WIDTH=16 CAP=340.
   Built with -DWIDTH=32 -DCAP=100 -DSPATIAL=0 -DDELTA=0 and PIECES=1 it values boards as the app's race score does, with models/38.bin.
   Ours take pieces left: (10 x lines left + LEFTOVER (60) - cells on the board) / 4, at least 1 and at most 340. PAY=tetris counts Tetrises only.
   PIECES=n plays n pieces with no end in lines, as in the app's matches: 130 lines are always left, and HOLD=340 pieces.
   AHEAD=1 or 2 with PRUNER_NET=file plays our own search instead: the SEARCH best landings are judged that many pieces ahead, with only the replies the
   pruner favours (KEEP=.8 of its probability), and two ahead goes on from the REPLIES (1) best of those to each piece.
   BOARDS=file also writes every board after a landing: seed,piece number,lines left,points so far,tetrises so far,finished,rows. */
#define main eval_main
#include "eval.c"
#undef main
#include <time.h>
#define WN appTrunk_
#define WH 16
#define WR 24
#define WD 64
#define WL .01f
#include "window.h"
#include "pruner.h"
enum {Joined=18*24+10*16+3};
static struct {float conv[12][16],conv0[16],rows[160][24],rows0[24],cols[288][16],cols0[16],dense[Joined][64],dense0[64],residual[64][64],residual0[64],out[64][2],out0[2];} app;
static int ours,leftover=60,tetrisPay,pieces,hold=CAP;static long valued,passes;static int ahead,replies=1;static float keepMass=.8;
static uint32_t word(FILE *f){uint32_t x;assert(fread(&x,4,1,f)==1);return x;}
static void readApp(const char *path){ // WTCK, 1, how many; then for each: the name's length, name, dimensions, sizes, numbers
 FILE *f=fopen(path,"rb");char s[64];assert(f&&fread(s,4,1,f)==1&&!memcmp(s,"WTCK",4)&&word(f)==1&&word(f)==12);float *to=(float*)&app;
 for(int i=0;i<12;i++){int n=word(f);assert(n<64&&fread(s,n,1,f)==1);long k=1;for(int d=word(f);d;d--)k*=word(f);assert(fread(to,4,k,f)==(size_t)k);to+=k;}
 assert(to==(float*)(&app+1)&&fgetc(f)==EOF);fclose(f);
 appTrunk_setup(app.conv[0],app.conv0,app.rows[0],app.rows0,app.cols[0],app.cols0,app.dense[0],app.dense0,app.residual[0],app.residual0);
}
static int linesLeft(const Board *b){int n=130-(pieces?0:b->linesCleared);return n<0?0:n;}
static int piecesLeft(const Board *b,int lines){if(pieces)return hold;int cells=10*lines+leftover;for(int j=0;j<10;j++)cells-=__builtin_popcount(b->cols[j]);int n=cells/4;return n<1?1:n>CAP?CAP:n;}
static float later(Board b,int lines,int head){ // points still to come
 if(b.finished)return 0;
 valued++;
 if(ours){Cache c;b.horizon=piecesLeft(&b,lines);return 1000*network(&b,0,&c);}
 float g[64],v=app.out0[head];appTrunk_hidden(b.cols,b.rows,lines,g);for(int i=0;i<64;i++)v+=g[i]*app.out[i][head];return 1000*v;
}
static float earned(const Board *b){return tetrisPay?1200*b->tetrises:b->score;}
static int landings(const Board *b,int piece,Board *a){int n=choices(b,piece,a);if(!pieces)for(int i=0;i<n;i++)if(a[i].linesCleared>=130)a[i].finished=1;return n;}
static float worth(const Board *b,int head){return earned(b)+later(*b,linesLeft(b),head);}
static int choose(Board *a,int n,int look){
 float v[MAXC];int best=0;for(int i=0;i<n;i++){v[i]=worth(a+i,0);if(v[i]>v[best])best=i;}
 if(look<1)return best;
 float top=-INFINITY;int first=0;
 for(int k=0;k<look&&k<n;k++){
  int j=0;for(int i=1;i<n;i++)if(v[i]>v[j])j=i;
  v[j]=-INFINITY;double sum=0;
  if(a[j].finished)sum=7*earned(a+j);
  else for(int q=0;q<7;q++){Board c[MAXC];int m=landings(a+j,q,c);float u=m?-INFINITY:earned(a+j);for(int i=0;i<m;i++){float w=worth(c+i,1);if(w>u)u=w;}sum+=u;}
  float w=sum/7;if(w>top||(w==top&&j<first)){top=w;first=j;}
 }
 return first;
}
static float further(const Board *b,int depth){ // the average over the next piece of the best reply, less what b has earned
 float z[LANDINGS],sum=0;if(b->finished)return 0;
 passes++;prunerPass(b->cols,b->rows,linesLeft(b),z);
 for(int q=0;q<7;q++){
  int pg[MAXC],pr[MAXC],pc[MAXC],h[10],kept[MAXC],m=placements(b,q,pg,pr,pc,h);float y[MAXC],v[MAXC],top=0;Board c[MAXC];if(!m)continue;
  for(int i=0;i<m;i++)y[i]=z[landing(h,q,pg[i],pr[i],pc[i])];
  int k=prunerKeep(y,m,99,keepMass,kept);
  for(int i=0;i<k;i++){c[i]=after(b,pg[kept[i]],pr[kept[i]],pc[kept[i]]);if(!pieces&&c[i].linesCleared>=130)c[i].finished=1;v[i]=worth(c+i,1)-earned(b);if(!i||v[i]>top)top=v[i];}
  if(depth>1){
   top=-INFINITY;
   for(int r=0;r<replies&&r<k;r++){int j=0;for(int i=1;i<k;i++)if(v[i]>v[j])j=i;float w=earned(c+j)-earned(b)+further(c+j,depth-1);if(w>top)top=w;v[j]=-INFINITY;}
  }
  sum+=top;
 }
 return sum/7;
}
static int chooseAhead(Board *a,int n,int look){
 float v[MAXC],top=-INFINITY;int best=0;for(int i=0;i<n;i++)v[i]=worth(a+i,0);
 for(int k=0;k<look&&k<n;k++){int j=0;for(int i=1;i<n;i++)if(v[i]>v[j])j=i;v[j]=-INFINITY;float w=earned(a+j)+further(a+j,ahead);if(w>top){top=w;best=j;}}
 return best;
}
int main(int argc,char **argv){
 assert(argc>=3);initTables();initBasis();ours=!strncmp(argv[2],"ours:",5);const char *path=strchr(argv[2],':')+1;
 if(ours){char *a[]={"","0",(char*)path};setup(3,a);}else{assert(!strncmp(argv[2],"app:",4));readApp(path);}
 int look=getenv("SEARCH")?atoi(getenv("SEARCH")):3;if(getenv("LEFTOVER"))leftover=atoi(getenv("LEFTOVER"));tetrisPay=getenv("PAY")&&!strcmp(getenv("PAY"),"tetris");
 if(getenv("AHEAD")&&(ahead=atoi(getenv("AHEAD"))))assert(prunerLoad(getenv("PRUNER_NET")));
 if(getenv("REPLIES"))replies=atoi(getenv("REPLIES"));
 if(getenv("KEEP"))keepMass=atof(getenv("KEEP"));
 if(getenv("PIECES"))pieces=atoi(getenv("PIECES"));
 if(getenv("HOLD"))hold=atoi(getenv("HOLD"));
 if(!strcmp(argv[1],"value")){
  int lines;char rows[80];
  while(scanf("%d,%60s",&lines,rows)==2){
   Board b={0};for(int y=0;y<20;y++){int r;assert(sscanf(rows+3*y,"%3x",&r)==1);for(int x=0;x<10;x++)if(r>>(9-x)&1)flip(&b,y,x);}
   printf("%.2f,%.2f\n",later(b,lines,0),later(b,lines,1));
  }
  return 0;
 }
 assert(argc==5);FILE *boards=getenv("BOARDS")?fopen(getenv("BOARDS"),"w"):0;
 for(int seed=atoi(argv[3]);seed<=atoi(argv[4]);seed++){
  Pieces p={(uint32_t)seed};Board b={0},a[MAXC];int moves=0,over=0;clock_t t=clock();valued=passes=0;
  while(pieces?moves<pieces:b.linesCleared<130){
   int n=landings(&b,nextPiece(&p),a);if(!n){over=1;break;}
   b=a[ahead?chooseAhead(a,n,look):choose(a,n,look)];moves++;
   if(boards){fprintf(boards,"%d,%d,%d,%d,%d,%d,",seed,moves,linesLeft(&b),b.score,b.tetrises,b.finished);for(int y=0;y<20;y++)fprintf(boards,"%03x",b.rows[y]);fputc('\n',boards);}
   if(b.finished){over=pieces||b.linesCleared<130;break;}
  }
  printf("%d,%d,%d,%d,%d,%d,%ld,%ld,%.3f\n",seed,b.score,moves,b.linesCleared,b.tetrises,over,valued,passes,(double)(clock()-t)/CLOCKS_PER_SEC);fflush(stdout);
 }
 return 0;
}
