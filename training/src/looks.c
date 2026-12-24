/* What different weak players do with the same pieces and on the same boards, for tools/looks.py's pictures. Boards are 60 hex digits, 20 rows from the top.
     looks play DEALS MODEL [SHARE]   a line of 100 letters from IOJLSZT is a game: for every move "game left piece before after made ended", made counting this move
     looks land TIMES MODEL [SHARE]   lines "left made piece rows" on stdin: the landings chosen in TIMES tries, commonest first, as times:rows
   Built with -DDROP=1 and as dropplay.c is, step 1's network going for GOAL (5), then one more, with SHARE of its row and column units dropped.
   Else a points network, as tools/moderacebuild.sh builds them, with LAPSE and MISTAKE from mode.c. */
#if DROP
#define DROP_PARTS
#include "dropplay.c"
static int aimed=5;static uint64_t tries;
static Board landing(const Board *b,int piece,int left,int made){
 Board a[MAXC];int m=choices(b,piece,a);Board none=*b;none.finished=1;if(!m)return none;
 int most=4*left,k=aimed-made;for(int y=0;y<20;y++)most+=__builtin_popcount(b->rows[y]);most=most/40<left?most/40:left;
 if(k<=0)k=1;if(k>most)k=most?most:1;
 whole=!gone;if(gone)draw(mix64(++tries+0x51a95e11ull));return a[choose(b,a,m,left,k)];
}
static void start(int argc,char **argv){units=Features;exactly=0;if(getenv("GOAL"))aimed=atoi(getenv("GOAL"));gone=argc>4?atof(argv[4]):0;initTables();initBasis();tableSetup();model(argv[3]);build(&s.target,&slow);}
#else
#define PLAYERS_ONLY
#include "mode.c"
static Board landing(const Board *b,int piece,int left,int made){(void)made;toCome=left-1;return place(*b,piece);}
static void start(int argc,char **argv){(void)argc;openPlayer(argv[3]);lapse=getenv("LAPSE")?atof(getenv("LAPSE")):0;const char *m=getenv("MISTAKE");mistake=m&&!strcmp(m,"near")?Near:m&&!strcmp(m,"lesser")?Lesser:Random;slips.state=24122026;}
#endif
static void rows(const Board *b){for(int y=0;y<20;y++)printf("%03x",b->rows[y]);}
int main(int argc,char **argv){
 assert(argc>=4);start(argc,argv);
 if(!strcmp(argv[1],"play")){
  char deal[200];FILE *f=fopen(argv[2],"r");assert(f);
  for(int g=0;fscanf(f,"%199s",deal)==1;g++){
   Board b={0};int made=0;
   for(int left=100;left;left--){
    int q=strchr("IOJLSZT",deal[100-left])-"IOJLSZT";Board c=b;c.score=c.tetrises=c.linesCleared=0;Board a=landing(&c,q,left,made);made+=!a.finished&&a.linesCleared==4;
    printf("%d %d %d ",g,left,q);rows(&b);putchar(' ');rows(&a);printf(" %d %d\n",made,a.finished);b=a;if(a.finished)break;
   }
  }
  return 0;
 }
 int left,made,q,times=atoi(argv[2]);char u[80];
 while(scanf("%d %d %d %79s",&left,&made,&q,u)==4){
  Board b={0},seen[MAXC];int n[MAXC]={0},k=0;for(int y=0;y<20;y++){unsigned v;sscanf(u+3*y,"%3x",&v);for(int x=0;x<10;x++)if(v>>(9-x)&1)flip(&b,y,x);}
  for(int t=0;t<times;t++){Board a=landing(&b,q,left,made);int i=0;while(i<k&&memcmp(seen[i].rows,a.rows,sizeof a.rows))i++;if(i==k)seen[k++]=a;n[i]++;}
  for(;;){int c=0;for(int i=1;i<k;i++)if(n[i]>n[c])c=i;if(!n[c])break;printf("%d:",n[c]);rows(seen+c);putchar(' ');n[c]=0;}putchar('\n');
 }
}
