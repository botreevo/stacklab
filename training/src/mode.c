/* A game of fixed difficulty: pieces dealt by designs.h (DESIGN, rank by default) at strength s, ranked by one fixed judge whoever is playing.
   Can short, hard games tell how a player would do in ordinary endless play?

   mode JUDGE.so JUDGE.bin PLAYER STRENGTH SEED PIECES GAMES
   PLAYER for KIND=0 is a both.c network (built with the TETRIS_ONLY it was trained with; PRICE in the environment, SEARCH and SEARCH_ABOVE as in both.c), for KIND=1
   a live.c one, for KIND=2 0 or 1 as in survive.c, and for KIND=3 a points network with CAP ahead on its clock.

   A line for each game: strength,seed,game,pieces,tetrises,died, then for each stretch L three sums over its pieces:
   w, w x tetrises, w x died. w is the chance of the last L pieces in the ordinary game over their chance here, so
   total(w died) / total(w) estimates ordinary deaths a piece, and total(w tetrises) / total(w died) ordinary Tetrises
   a life. In a game's first L pieces that is exact, as games start empty. Later it needs L to cover what matters.
   LAPSE=e in the environment is a careless player: with chance e a piece goes wrong. MISTAKE says how:
     random  to any legal landing (the default)
     near    one column off, or in another rotation at the same column, dropped straight down
     lesser  to the player's own 2nd, 3rd or 4th choice (KIND 0 and 3)
   Then, for the last 20 pieces of the game: the average stack height and holes, I pieces, S and Z pieces, and the
   pieces since the last I when it ended.
   With CLEARS=1 in the environment, singles, doubles and triples follow at the end of the line.
   With NEAR=file (KIND 0), each death also writes one board from each of live.c's shelves of distance: distance,rows,
   to start a bank from.
   STRENGTH 0 deals the ordinary stream of that seed, so it repeats `play`. */
#ifndef KIND
#define KIND 0
#endif
#if KIND==0
#define TESTING
#include "both.c"
#undef TESTING
#elif KIND==1
#define TEST
#include "live.c"
#undef TEST
#elif KIND==2
#define TEST
#include "survive.c"
#undef TEST
#else
#define main unused_main
#include "zen.c"
#undef main
#endif
#include <dlfcn.h>
#include "designs.h"
static const int LENGTHS[]={12,25,50,100,200,400};
enum {Lengths=6,Longest=400};
static int hand,search;static double lapse;static Pieces slips;static int mistake;enum {Random,Near,Lesser};
static void openPlayer(const char *name){
 initTables();hand=atoi(name);search=getenv("SEARCH")?atoi(getenv("SEARCH")):0;
#if KIND!=2
 initBasis();FILE *f=fopen(name,"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
#endif
#if KIND==0
 setPrice(atof(getenv("PRICE")));if(getenv("SEARCH_ABOVE"))searchAbove=atof(getenv("SEARCH_ABOVE"));
#else
 assert(!search);
#endif
}
static int ahead=CAP-1; // KIND 3's pieces still to come after this one
static Board place(Board b,int piece){
 Board a;
 int wrong=lapse&&uniform(&slips)<lapse;
 if(wrong&&mistake==Random){Board all[MAXC];int n=choices(&b,piece,all);if(n)return all[(int)(uniform(&slips)*n)];}
#if KIND==0 || KIND==1
 Base base;Cache c;b.horizon=1;ready(&b,&s.target,&slow,&base,&c);
#endif
#if KIND==0
 if(search)pickAhead(&b,piece,&base,search,&a);else pick(&b,piece,&s.target,&slow,&base,&a);
#elif KIND==1
 safest(&b,piece,&s.target,&slow,&base,&a);
#elif KIND==2
 int g[MAXC],r[MAXC],c[MAXC],h[10],n=placements(&b,piece,g,r,c,h);double top=-INFINITY;a.finished=1;
 for(int k=0;k<n;k++){
  Board x=after(&b,g[k],r[k],c[k]);if(x.finished)continue;
  double v=judge(&b,&x,g[k],r[k],WEIGHTS[hand]);if(v>top){top=v;a=x;}
 }
#else
 a=move(b,piece,ahead);
#endif
 if(wrong&&!a.finished){
#if KIND==0 || KIND==3
  if(mistake==Lesser){
   Board all[MAXC];double v[MAXC];int n=choices(&b,piece,all),skip=1+(int)(uniform(&slips)*3);
   for(int i=0;i<n;i++){
#if KIND==0
    Pair p={0,0};if(!all[i].finished)p.points=bothAt(&base,all+i,&s.target,&slow,&p.risk);
    v[i]=all[i].finished?-INFINITY:all[i].score-b.score+1000.*p.points-price*exp(p.risk);
#else
    v[i]=all[i].score-b.score+forecast(all[i],ahead,NULL);
#endif
   }
   for(;;){int k=0;for(int i=1;i<n;i++)if(v[i]>v[k])k=i;if(v[k]==-INFINITY)break;a=all[k];v[k]=-INFINITY;if(!skip--)break;}
   return a;
  }
#endif
  int g[MAXC],r[MAXC],c[MAXC],h[10],n=placements(&b,piece,g,r,c,h),meant=-1,near[MAXC],found=0;
  for(int i=0;i<n&&meant<0;i++){Board x=after(&b,g[i],r[i],c[i]);if(!memcmp(x.rows,a.rows,sizeof x.rows))meant=i;}
  assert(meant>=0);
  for(int i=0;i<n;i++)if(g[i]==g[meant]?abs(c[i]-c[meant])==1:c[i]==c[meant]){
   int top=1;for(int j=0;j<n;j++)if(g[j]==g[i]&&c[j]==c[i]&&r[j]<r[i])top=0; // a straight drop stops at the highest landing
   if(top)near[found++]=i;
  }
  if(found){int i=near[(int)(uniform(&slips)*found)];a=after(&b,g[i],r[i],c[i]);}
 }
 return a;
}
#ifndef PLAYERS_ONLY
int main(int argc,char **argv){
 assert(argc==8);
 void *lib=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);if(!lib){fprintf(stderr,"%s\n",dlerror());return 1;}
 void (*open)(const char*)=(void(*)(const char*))dlsym(lib,"judgeOpen");
 void (*risks)(const uint16_t*,double*)=(void(*)(const uint16_t*,double*))dlsym(lib,"judgeRisks");
 int design=designOf(getenv("DESIGN")?getenv("DESIGN"):"rank"),burst=getenv("BURST")?atoi(getenv("BURST")):10;
 open(argv[2]);openPlayer(argv[3]);
 double strength=atof(argv[4]);int seed=atoi(argv[5]),games=atoi(argv[7]);long most=atol(argv[6]),total=0;
 assert(strength>=0&&strength<=1);
 ENDLESS(rng,seed);lapse=getenv("LAPSE")?atof(getenv("LAPSE")):0;if(getenv("MISTAKE")){const char *m=getenv("MISTAKE");mistake=!strcmp(m,"near")?Near:!strcmp(m,"lesser")?Lesser:Random;assert(mistake||!strcmp(m,"random"));assert(mistake!=Lesser||KIND==0||KIND==3);}
 slips.state=(uint32_t)seed*2654435761u^0x51a95e11u;
 Pieces dealer={(uint32_t)seed*2654435761u^0x7f4a7c15u};
#if KIND==0
 FILE *near=getenv("NEAR")?fopen(getenv("NEAR"),"w"):0;Pieces nearLuck={(uint32_t)seed^0x91e10da5u};
#endif
 for(int game=0;game<games&&total<most;game++){
  Board b={0};long n=0,tetrises=0,clears[5]={0};int died=0;double sum[Lengths]={0},sums[Lengths][3]={{0}},past[Longest]={0};int last=-1,recent[20][4]={{0}},sinceI=0;
#if KIND==0
  static uint16_t trail[Trail][20];
#endif
  while(!died&&total<most){
   int piece;double ratio=0;
   if(strength>0){
    double x[7]={0},p[7];if(needsJudge(design))risks(b.rows,x);
    odds(design,strength,burst,x,n,last,p);piece=dealBy(p,&dealer);ratio=-log(7*p[piece]);
   }
   else piece=endlessPiece(&rng);
   last=piece;sinceI=piece?sinceI+1:0;
#if KIND==0
   if(near)memcpy(trail[n%Trail],b.rows,sizeof *trail);
#endif
   Board a=place(b,piece);died=a.finished;int tetris=!died&&a.linesCleared==4;
   for(int k=0;k<Lengths;k++){
    sum[k]+=ratio-(n>=LENGTHS[k]?past[(n-LENGTHS[k])%Longest]:0);
    double w=exp(sum[k]);sums[k][0]+=w;sums[k][1]+=w*tetris;sums[k][2]+=w*died;
   }
   int height=0,holes=0;for(int j=0;j<10;j++){int h=bitLength(b.cols[j]);if(h>height)height=h;holes+=h-__builtin_popcount(b.cols[j]);}
   int *q=recent[n%20];q[0]=height;q[1]=holes;q[2]=piece==0;q[3]=piece==4||piece==5; // the board it was dealt on
   past[n%Longest]=ratio;n++;total++;tetrises+=tetris;if(!died)clears[a.linesCleared]++;
   b=a;b.linesCleared=b.score=b.tetrises=0;
  }
#if KIND==0
  if(near&&died)for(int k=0;k<Shelves&&shelfEnd[k]<n;k++){
   int lo=shelfEnd[k]+1,hi=shelfEnd[k+1]<n?shelfEnd[k+1]:n,d=lo+(int)(uniform(&nearLuck)*(hi-lo+1));
   fprintf(near,"%d,",d);for(int r=0;r<20;r++)fprintf(near,"%03x",trail[(n-d)%Trail][r]);fputc('\n',near);
  }
#endif
  printf("%g,%d,%d,%ld,%ld,%d",strength,seed,game,n,tetrises,died);
  for(int k=0;k<Lengths;k++)printf(",%.6g,%.6g,%.6g",sums[k][0],sums[k][1],sums[k][2]);
  double end[4]={0};int kept=n<20?n:20;for(int i=0;i<kept;i++)for(int k=0;k<4;k++)end[k]+=recent[i][k];
  printf(",%.4g,%.4g,%g,%g,%d",end[0]/kept,end[1]/kept,end[2],end[3],sinceI);
  if(getenv("CLEARS"))printf(",%ld,%ld,%ld",clears[1],clears[2],clears[3]);puts("");
 }
}
#endif
