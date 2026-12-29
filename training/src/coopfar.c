/* Co-op to any number of Tetrises, 1 to 100: two seats placing a piece each in turn on one board, to the GOAL-th Tetris or a top-out. PLAN.md, "Co-op to a hundred Tetrises".
     coopfar GOAL LEVEL_A LEVEL_B FIRST GAMES PIECES       at most PIECES pieces a game
   A line a game: game, pieces, 1 if the goal was reached, Tetrises made, the piece that made the 10th, 15th, 25th and 50th (0: never); for each seat its deals, the push spent, the most in a deal, the most it was ever over; the deals with no push
   In the environment:
   NET=FILE, PRICE=644     src/anyrace.c's player, told that a top-out costs so many Tetrises whatever the goal. LOOK=3 BOTH=1 SAFE=1 as there: the app's search
   SWIFT=NET.bin:FILE.rule HANDTO=k     today's race network plays once k or fewer are to go. Over ten to go it's told ten, and a Tetris is worth what the tenth is, as src/races.c's OLD=1
   HEADS=FILE  the pieces still needed, made by tools/coopneeds.py: doubles: H, then H x 65 weights of the last hidden sums, H x 101 shares by the Tetrises to go, 101 constants
   TABLE=FILE  src/luckpurse.h's table: each seat saves (.0425 x level)^2 a deal and the deal spends from that, a piece's worth being less the fewest pieces still needed after it, over 14.5. Without it every deal is even,
               and the pieces are src/anyrace.c's own, so its games repeat
   DUMP=FILE, EVERY=n      src/anyrace.c's, one board in n with the network's sums
   BOARDS=FILE, NTH=n      writes one board in n: Tetrises to go, 20 rows of 3 hex digits
               ANY=1: some landing of that piece, whichever, in place of the one played
   DEALS=FILE  every deal: game, piece, to go, seat, savings, cost, the spread of the seven worths, seven x
   JUMPS=FILE  on one deal in NTH with 2 to 31 to go, the same deal worked out as if one Tetris fewer were: to go, game, level, how far the seven x move (root mean square), how large they are
   EXAMPLES=n  prints one deal in n instead of the games: rows, to go, goal, level, savings, seven worths, seven x, cost, 1 for each piece that can't live
   CHECK=1     each game's deals are worked out again from its boards alone and have to be the same to the last bit
   Build as src/anyrace.c */
#define main anyraceMain
#include "anyrace.c"
#undef main
#include "luckpurse.h"
static uint64_t mixed(uint64_t z){z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;return z^z>>31;}
static Net quick;static Table quickTable;static float each=12.9f,base[11],tenth,down;static int handto; // today's race network
static float quickSays(const Board*b,int k){Board x=*b,m=flipped(x);x.horizon=m.horizon=(k-1)*Steps+1;Cache c;return fmaxf(forward(&x,&quick,&quickTable,&c),forward(&m,&quick,&quickTable,&c));}
static float quickWorth(const Board*b,int k){if(!k)return 0;int t=k<10?k:10;return quickSays(b,t)-base[t]-(k>10?(k-10)*tenth:0);}
static float quickGone(int k){return down-(k>10?(k-10)*tenth:0);}
static void quickOpen(const char*text){
 char t[900];snprintf(t,sizeof t,"%s",text);char*c=strchr(t,':');assert(c);*c++=0;FILE*f=fopen(t,"rb");long head=offsetof(Net,dense)+sizeof quick.dense[0]*(Spatial+16);
 assert(f&&fread(&quick,head,1,f)==1&&fread((char*)&quick+head+16*sizeof quick.dense[0],sizeof quick-head-16*sizeof quick.dense[0],1,f)==1&&fgetc(f)==EOF);fclose(f);
 // its clock goes where the dial's lowest price would be told, which nobody is
 f=fopen(c,"r");assert(f&&fscanf(f,"%f",&each)==1);for(int k=1;k<=10;k++){int n;assert(fscanf(f,"%d %f",&n,base+k)==2);float*x=basis[(k-1)*Steps+1];memset(x,0,sizeof basis[0]);double at=13*log1p(n)/log1p(340);for(int j=0;j<14;j++)x[j]=exp(-.5*(j-at)*(j-at));x[14]=n/340.;x[15]=1;}fclose(f);
 build(&quick,&quickTable);Board b={0};tenth=base[10]-base[9]-(quickSays(&b,10)-quickSays(&b,9));down=quickSays(&b,10)-base[10]-150/each;}
static float quickBest(const Board*b,int piece,int go,int look,Board*to){
 Board a[MAXC],x=*b;float u[MAXC];x.score=x.linesCleared=x.tetrises=x.finished=0;x.horizon=1;int n=choices(&x,piece,a),k=0;if(!n){if(to){*to=*b;to->finished=1;to->tetrises=to->score=0;}return quickGone(go);}
 int live=0;for(int j=0;j<n;j++){u[j]=a[j].finished?quickGone(go):quickWorth(a+j,go-(a[j].tetrises>0));live|=!a[j].finished;}if(to&&live)for(int j=0;j<n;j++)if(a[j].finished)u[j]=-INFINITY;
 for(int j=1;j<n;j++)if(u[j]>u[k])k=j;if(go==1)for(int j=0;j<n;j++)if(a[j].tetrises)k=j;
 if(to&&look>1&&!(go==1&&a[k].tetrises)){float top=-INFINITY;int pick=k;
  for(int c=0;c<look&&c<n;c++){int i=0;for(int j=1;j<n;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY)break;u[i]=-INFINITY;float v=0;int then=go-(a[i].tetrises>0);if(a[i].finished)v=quickGone(go);else{for(int p=0;p<7;p++)v+=quickBest(a+i,p,then,0,0)/7;v-=1/each;}if(v>top)top=v,pick=i;}k=pick;}
 if(to)*to=a[k];return u[k];}
enum{Heads=8};static int heads,goal;static double headOf[Heads][65],part_[Heads][101],flatly[101];
static double needed(const Board*b,int go){ // pieces still needed, read from the side the player would
 if(!go)return 0;Board m=flipped(*b),x=*b;Cache c,d;int spot=spotOf(go,goal);x.horizon=m.horizon=spot;float y=cached(&x,&s.target,&c),z=cached(&m,&s.target,&d);Pair p={y,fminf(logit(&s.target,&c),0)},q={z,fminf(logit(&s.target,&d),0)};const float*h=worth(q,spot)>worth(p,spot)?d.sum:c.sum;
 double v=flatly[go];for(int i=0;i<heads;i++){double w=headOf[i][64];for(int j=0;j<64;j++)w+=h[j]*headOf[i][j];v+=part_[i][go]*w;}return fmax(1,v);}
static Purse purse;static int lucky;static double nothing;
static double odds(const Board*b,int go,double level,double*left,double*w,double*x,int*dies){ // one whole deal, from the board on
 double low=-nothing;memset(x,0,56);if(!lucky||!level)return 0;*left+=.0425*.0425*level*level;
 for(int i=0;i<7;i++){Board a[MAXC],z=*b;z.score=z.linesCleared=z.tetrises=z.finished=0;z.horizon=1;int n=choices(&z,i,a);double few=INFINITY;for(int j=0;j<n;j++)if(!a[j].finished)few=fmin(few,needed(a+j,go-(a[j].tetrises>0)));dies[i]=few==INFINITY;w[i]=-few;if(!dies[i])low=fmin(low,w[i]);}
 for(int i=0;i<7;i++){if(dies[i])w[i]=low;w[i]/=14.5;}
 double m=purseDeal(&purse,w,*left,level,x);*left-=m;return m;}
int main(int argc,char**argv){
 assert(argc==7);if(!getenv("FLAT"))setenv("FLAT",getenv("PRICE")?getenv("PRICE"):"644",1);settings();init(1);player(getenv("NET"));goal=atoi(argv[1]);double level[2]={atof(argv[2]),atof(argv[3])};int pieces=atoi(argv[6]),nth=getenv("NTH")?atoi(getenv("NTH")):16,ex=getenv("EXAMPLES")?atoi(getenv("EXAMPLES")):0,check=getenv("CHECK")!=0,any=getenv("ANY")!=0;assert(goal>0&&goal<=100&&pieces<=20000);
 if(getenv("SWIFT"))quickOpen(getenv("SWIFT")),handto=getenv("HANDTO")?atoi(getenv("HANDTO")):100;
 if(getenv("HEADS")){FILE*f=fopen(getenv("HEADS"),"rb");double n;assert(f&&fread(&n,8,1,f)==1&&(heads=n)<=Heads&&fread(headOf,520,heads,f)==heads&&fread(part_,808,heads,f)==heads&&fread(flatly,808,1,f)==1);fclose(f);Board b={0};nothing=needed(&b,goal);}
 if(getenv("TABLE"))purseRead(&purse,getenv("TABLE")),lucky=1,assert(heads);
 FILE*jumps=getenv("JUMPS")?fopen(getenv("JUMPS"),"w"):0,*boards=getenv("BOARDS")?fopen(getenv("BOARDS"),"w"):0,*deals=getenv("DEALS")?fopen(getenv("DEALS"),"w"):0;static Board past[20001];static int to[20001];static double given[20001][9];long same=0;static const int at[4]={10,15,25,50};
 for(int g=atoi(argv[4]),end=g+atoi(argv[5]);g<end;g++){
  Pieces r={(unsigned)g*2654435761u+1};uint64_t state=mixed(g+0xc00b100ull);Board b=from?from[g%starts].b:(Board){0};int go=from?from[g%starts].go:goal,began=go,n=0,out=0,mark[4]={0},count[2]={0},silent=0;double left[2]={0},spent[2]={0},most[2]={0},over[2]={-1e9,-1e9};
  while(n<pieces&&go&&!out){
   int k=n&1,dies[7]={0},q=0;double w[7]={0},x[7],p[7],m=odds(&b,go,level[k],left+k,w,x,dies);
   if(check)past[n]=b,to[n]=go,memcpy(given[n],x,56),given[n][7]=m,given[n][8]=left[k];
   spent[k]+=m;count[k]++;most[k]=fmax(most[k],m);silent+=m<1e-12;over[k]=fmax(over[k],-left[k]);
   if(jumps&&go>1&&go<=31&&m>1e-12&&mixed(g*4099ull+n)%nth==0){double y[7],v[7],had=left[k]+m-.0425*.0425*level[k]*level[k],d=0,z=0;int no[7];odds(&b,go-1,level[k],&had,v,y,no);for(int i=0;i<7;i++)d+=(y[i]-x[i])*(y[i]-x[i])/7,z+=x[i]*x[i]/7;fprintf(jumps,"%d,%d,%g,%.6f,%.6f\n",go,g,level[k],sqrt(d),sqrt(z));}
   if(deals||ex){double e=0,v=0;for(int i=0;i<7;i++)e+=w[i]/7;for(int i=0;i<7;i++)v+=(w[i]-e)*(w[i]-e)/7;if(deals){fprintf(deals,"%d,%d,%d,%d,%.6f,%.6f,%.5f",g,n,go,k,left[k]+m,m,sqrt(v));for(int i=0;i<7;i++)fprintf(deals,",%.4f",x[i]);fputs("\n",deals);}}
   if(ex&&level[k]&&(g*7+n)%ex==0){for(int y=0;y<20;y++)printf("%03x",b.rows[y]);printf(",%d,%d,%g,%.17g",go,goal,level[k],left[k]+m);for(int i=0;i<7;i++)printf(",%.17g",w[i]);for(int i=0;i<7;i++)printf(",%.17g",x[i]);printf(",%.17g,",m);for(int i=0;i<7;i++)putchar('0'+dies[i]);puts("");}
   if(lucky){purseOdds(x,p);double u=(mixed(state+=0x9e3779b97f4a7c15ull)>>11)*0x1p-53;for(;q<6&&(u-=p[q])>=0;q++);}else q=nextPiece(&r);
   Board a,past1=b;if(go<=handto)quickBest(&b,q,go,ahead,&a);else best(&b,q,go,goal,&a);
   n++;out=a.finished;if(!out&&a.tetrises){go--;for(int j=0;j<4;j++)if(began-go==at[j])mark[j]=n;}b=a;b.score=b.linesCleared=b.tetrises=0;
   if(dump&&go&&!out&&(g+n)%every==0)keep(&b,g,n,go,goal);
   if(boards&&go&&!out&&(g+n)%nth==0){Board o=b;if(any){Board c[MAXC],z=past1;z.score=z.linesCleared=z.tetrises=z.finished=0;z.horizon=1;int m=choices(&z,q,c);o=c[mixed(g*4099ull+n)%m];if(o.finished)continue;}fprintf(boards,"%d ",go);for(int y=0;y<20;y++)fprintf(boards,"%03x",o.rows[y]);fputs("\n",boards);}}
  if(check){double had[2]={0};for(int i=0;i<n;i++){double w[7],x[7];int dies[7];Board z={0};memcpy(z.rows,past[i].rows,sizeof z.rows);memcpy(z.cols,past[i].cols,sizeof z.cols);double m=odds(&z,to[i],level[i&1],had+(i&1),w,x,dies);assert(m==given[i][7]&&had[i&1]==given[i][8]&&!memcmp(x,given[i],56));same++;}}
  if(!ex){printf("%d,%d,%d,%d,%d,%d,%d,%d",g,n,!go,began-go,mark[0],mark[1],mark[2],mark[3]);for(int k=0;k<2;k++)printf(",%d,%.6f,%.6f,%.3g",count[k],spent[k],most[k],over[k]);printf(",%d\n",silent);fflush(stdout);}}
 if(check)fprintf(stderr,"%ld deals worked out again from the boards alone, all the same to the last bit\n",same);return 0;}
