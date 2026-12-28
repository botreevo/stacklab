/* Moves for matches between AIs (tools/matches.py): a process that answers what a player does with a piece on a board, with the app's search:
   every landing by value, then the three best one piece further, over the best reply to each of the seven next pieces.

     matchmove FILE.bin X        reads lines, a count and then that many of ROWS,PIECE (20 x 3 hex digits from the top; 0-6)
                                 answers each with the two best landings by searched value: ROWS,TETRIS,DEAD,ROWS,TETRIS,DEAD, the second all "-,0,0" without one
   Built as appgame.c is (tools/matches.py build): a race network, SPATIAL=1 WIDTH=16 CAP=340, told X pieces are left whatever the board. It counts
     Tetrises only, and what's to come is softened near zero as in the app. PIECE 7 asks for the forecast of the board instead, in Tetrises.
   Built with -DTWO=1: a network of points and risk (both.c), at the price X on dying, in points. */
#if TWO
#define NOMAIN
#include "both.c"
static void open_(const char *path,double x){initTables();initBasis();readNet(path,&s.target);setPrice(x);
#ifdef TOLD_LEAST // a dial never told less than it was trained for, though it's charged x
 setPrice(x<TOLD_LEAST?TOLD_LEAST:x);price=x;
#endif
 build(&s.target,&slow);if(REBORN)refresh();}
static float rank(Board *a,int n,double *v,const Board *b){ // each landing's worth without search
 Base base;Cache c;ready(b,&s.target,&slow,&base,&c);
 for(int i=0;i<n;i++){Pair p={0,0};a[i].horizon=b->horizon;if(!a[i].finished)p.points=bothAt(&base,a+i,&s.target,&slow,&p.risk);v[i]=a[i].finished?-INFINITY:a[i].score-b->score+1000.*p.points-price*exp(p.risk);}
 return 0;
}
static double searchedWorth(const Board *a,const Board *b){return a->score-b->score+aheadBoth(a,1);}
static double outlook(const Board *b){Base base;Cache c;ready(b,&s.target,&slow,&base,&c);float risk;return bothAt(&base,b,&s.target,&slow,&risk)/1.2;}
#else
#define NOMAIN
#include "appgame.c"
static float soft(float x){return .5f*(x+sqrtf(x*x+.01f));}
static float told;
static double to_come(Board b){if(b.finished)return 0;Cache c;b.horizon=told;return soft(network(&b,0,&c))/1.2;}
static void open_(const char *path,double x){initTables();initBasis();char *a[]={"","0",(char*)path};setup(3,a);told=x;pieces=1;}
static void rank(Board *a,int n,double *v,const Board *b){for(int i=0;i<n;i++)v[i]=a[i].tetrises-b->tetrises+to_come(a[i]);}
static double searchedWorth(const Board *a,const Board *b){
 double sum=0;if(a->finished)return a->tetrises-b->tetrises;
 for(int q=0;q<7;q++){Board c[MAXC];int m=choices(a,q,c);double top=0;for(int i=0;i<m;i++){double w=c[i].tetrises-a->tetrises+to_come(c[i]);if(!i||w>top)top=w;}sum+=top;}
 return a->tetrises-b->tetrises+sum/7;
}
static double outlook(const Board *b){return to_come(*b);}
#endif
static void put(const Board *a,const Board *b){for(int y=0;y<20;y++)printf("%03x",a->rows[y]);printf(",%d,%d",a->linesCleared-b->linesCleared==4,a->finished);}
int main(int argc,char **argv){
 assert(argc==3);open_(argv[1],atof(argv[2]));int count;
 while(scanf("%d",&count)==1){
  for(;count--;){
   char rows[80];int piece;assert(scanf(" %60[^,],%d",rows,&piece)==2);
   Board b={0};for(int y=0;y<20;y++){int r;assert(sscanf(rows+3*y,"%3x",&r)==1);for(int x=0;x<10;x++)if(r>>(9-x)&1)flip(&b,y,x);}
   b.horizon=1;if(piece==7){printf("%.5f\n",outlook(&b));continue;}
   Board a[MAXC];double v[MAXC],w[3];int n=choices(&b,piece,a),k=0,top[3];
   if(!n){printf("%s,0,1,-,0,0\n",rows);continue;}
   rank(a,n,v,&b);
   for(;k<3&&k<n;k++){int j=-1;for(int i=0;i<n;i++){int used=0;for(int l=0;l<k;l++)used|=top[l]==i;if(!used&&(j<0||v[i]>v[j]))j=i;}top[k]=j;a[j].horizon=1;w[k]=a[j].finished?v[j]:searchedWorth(a+j,&b);}
   int first=0,second=-1;for(int i=1;i<k;i++)if(w[i]>w[first])first=i;
   for(int i=0;i<k;i++)if(i!=first&&(second<0||w[i]>w[second]))second=i;
   put(a+top[first],&b);putchar(',');if(second<0)printf("-,0,0");else put(a+top[second],&b);putchar('\n');
  }
  fflush(stdout);
 }
}
