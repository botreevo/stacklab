/* Perfect tens against luck: ten Tetrises in 100 pieces, which leaves the board empty, for several players and two kinds of dealer.
     tenluck PLAYER DEALER PULL FIRST GAMES     env: UNDER=x: before the last three pieces no piece counts for less than x times the best one's chance, so that small powers stay close to even odds. LATENET=file, H1, H2: player and dealer go by the small network of late.h with 4 to 9 to come and one Tetris to make, as ten-luck.js does. NEARLY=n: the dealer knows the ending exactly only from n pieces to come (10), TEN_TABLE, TENNET=the perfect-ten network, NES=nes-value.weights, GOALS=a goals network and EARLY=its early copy for a mix
   PLAYER  ten       the perfect-ten player, SEARCH=n: its best n landings within .5 in the log of the chance are looked at one piece further
           NOISE=x: the ten player wobbles, picking by the log of the chance plus x times Gumbel noise
           score     plays for points with nes-value told the pieces left, as the app's player does. RULE=1 or 2: it clears no one to three lines and doesn't top out if it can help it
           WEIGHT    a number: the goals network plus that many times its early copy's log odds, going for ten. RULE=1: it never clears one to three lines or stacks too high for ten if it can help it. RULE=2: only never clears one to three lines or tops out if it can help it, like anybody who knows that ends the game
   DEALER  worth     odds in proportion to exp(PULL x worth / 3700), a piece's worth being its best landing's points now and in the next 100 pieces (nes-value with the curve, as in app-luck)
           chance    odds in proportion to the perfect-ten player's chance after the piece's best landing, to the power PULL. Even odds if no piece keeps ten possible
   The last piece is an I. While ten is possible, three types that can't lead to it aren't dealt third from last and none of those second from last (dealPruned in goals.c); luck chooses among the rest.
   DEPTH=8: exact chances only from 8 pieces to come, by the network before that.
   ENDING=2: no such rule, the dealer deals all 100 alike. ENDING=5: the kinder ending, with luck only before the last three. ENDING=4: only the last two are sure to allow a finish if there is one, and luck deals the third from last like the rest (what the games use). ENDING=3: nor any luck in the last three, all at even odds, the last too.
   A game stops as soon as ten is impossible. PLAYON=1: only at the first clear of one to three lines, on topping out or after 100 pieces, as the game does it. A line: game,made it,pieces played,Tetrises,mean departure from even odds in nats a piece (the last three pieces aside),largest odds,pieces dealt,
   how it ended (0 made it, 1 the landing: the piece had one that kept ten possible, 2 the deal: another piece would have had one, 3 neither: no piece had one),lines the last landing cleared,
   the perfect-ten player's chance before the last piece was known,and how much of the chance the landings gave away in all: the sum of ln(best landing's chance / chosen landing's), the last one aside,
   and with PLAYON the piece from which on the perfect-ten player's chance stayed under LOST, by default 3 in a million, a hundredth of what the first piece has (0: never),and its lowest chance after any landing but the last, and the logarithm of how much likelier the deal was than at even odds.
   So the mean over games of exp(-that) for tens and 0 for others is the chance of ten at even odds, the last piece a known I. Last, with WARN, the landings it was warned off
   ALL=1: how much luck was dealt, over all 100 pieces: the player goes on for points once ten is impossible, until it tops out. Then each line has eight more numbers, all over the pieces before the last three:
   the pieces counted, the sum of ln(7 x the odds of the piece dealt), what that sum could be expected to be (each deal's average over its own odds), and the luck in points as appluck.c has it; then the same four up to the first landing that made ten impossible.
   With WOULD=1 two more: what that expected sum would be on the same boards for a dealer that pulls by 1, and by 2.4, whatever this one does */
#define main goalsMain
#include "goals.c"
#undef main
#include "nesvalue.h"
#include "late.h"
_Static_assert(CACHES>2&&KNOWNI,"three networks: the player's, the perfect-ten one and the early copy");
static Net early;static Head earlyHead;static Table earlyTable;static float mix;static int rule,playOn;static int warnings;static double noise,warned; // WARN=x: a mix never makes a landing that leaves less than x times the best one's chance of ten
static Pieces wobble;static int all100,would;
static float curve(float x){return 500*(x+sqrtf(x*x+.01f));}
static int need(const Board*b,int n){int c=4*n;for(int i=0;i<20;i++)c+=__builtin_popcount(b->rows[i]);return c%40?-1:c/40;}
static float left10(const Board*b,int n){int m=need(b,n);if(b->finished||m<0||b->tetrises+m!=K)return 0;if(lateNet&&m==1&&n>3&&n<10)return maxHeight(b)>4?0:lateSays(b,n);return n?tenSays(b,n):!m;} // the perfect-ten player's chance after a landing with n to come
static int ending=1; // 1 the kinder one, 2 dealt like every other piece, 3 the last three at even odds, 4 a finish is sure only in the last two, 5 as 1 without luck in the last three
static double lost0=3e-6; // LOST=x: under this chance a game counts as lost
static double under; // before the last three pieces no piece counts for less than this share of the best one's chance
static int nearly=10; // the dealer knows the last Tetris exactly only with this many pieces to come or fewer. Before that it asks the network
static int ownNet; // OWN=file: the chance dealer asks this network (steady.c), the player's own chance, wherever it's still possible, until three pieces are left
static float says10(const Board*b,int n){if(ownNet){float u=left10(b,n);if(u<=0||n<=3)return u;Board x=*b;x.horizon=n;Cache c;cacheAt=2;float z=cached(&x,&early,&c);cacheAt=0;return expf((z<-20?-20:z>10?10:z)-10);}int m=need(b,n);if(b->finished||m<0||b->tetrises+m!=K)return 0;if(m!=1||n<=nearly)return left10(b,n);if(maxHeight(b)>4)return 0;Board x=*b;x.horizon=n;Cache c;cacheAt=1;float z=cached(&x,&tenNet,&c);cacheAt=0;return expf(z-10);}
static int alive(const Board*b,int n){int m=need(b,n);if(b->finished||m<0||b->tetrises+m!=K)return 0;if(!n)return !m;int h=maxHeight(b);if(h>4*m)return 0;if(m==1&&n<=tenDepth)return tableChance(b,n,h)>0;return 1;}
static float tops(const Board*b,int n){float s=0;for(int q=0;q<7;q++){Board a[MAXC];int m=choices(b,q,a);float t=0;for(int j=0;j<m;j++){float v=left10(a+j,n-1);if(v>t)t=v;}s+=t;}return s/7;}
static int landFrom; // lines cleared before the landing
static int land10(const Board*a,int m,int n,int look){ // n to come after the landing
 float u[MAXC];int best=0;for(int j=0;j<m;j++){u[j]=left10(a+j,n);if(u[j]>u[best])best=j;}
 if(noise>0&&u[best]>0){float top=-INFINITY;for(int j=0;j<m;j++){double r=uniform(&wobble);float v=u[j]>0?log(u[j])-noise*log(-log(r>0?r:1e-300)):-INFINITY;if(v>top)top=v,best=j;}return best;}
 if(playOn&&u[best]<=0){int some=-1;float top=-INFINITY;for(int j=0;j<m;j++){int bad=(!all100&&(a[j].linesCleared-landFrom)%4!=0)||a[j].finished;float v=(bad?-1e9:0)+(a[j].finished?0:all100?a[j].score+curve(nes(a+j,100)):nes(a+j,100));if(some<0||v>top)top=v,some=j;}return some;}
 if(!look||u[best]<=0||n<2)return best;
 float least=u[best]*expf(-.5f),top=-1;int pick=best,close=0;for(int j=0;j<m;j++)close+=u[j]>=least;if(close<2)return best;
 for(int k=0;k<look;k++){int i=-1;for(int j=0;j<m;j++)if(u[j]>=least&&(i<0||u[j]>u[i]))i=j;if(i<0)break;u[i]=-1;float v=tops(a+i,n);if(v>top)top=v,pick=i;}
 return pick;}
static int landMix(const Board*b,const Board*a,int m,int n){ // by the log odds of the Tetrises still to make, as strengths.c: no exact knowledge before the last three pieces
 int k=K-b->tetrises,best=0,open[MAXC],some=0;float top=-INFINITY,least=0,free=-INFINITY;int freely=0;if(warned>0){for(int j=0;j<m;j++)least=fmaxf(least,left10(a+j,n));least*=warned;}for(int j=0;j<m;j++){int c=need(a+j,n);some+=open[j]=rule==2?!a[j].finished&&(a[j].linesCleared-b->linesCleared)%4==0:!a[j].finished&&c>=0&&a[j].tetrises+c==K&&maxHeight(a+j)<=4*c;}
 for(int j=0;j<m;j++){if(rule&&some&&!open[j])continue;int barred=warned>0&&left10(a+j,n)<least;int t=a[j].tetrises>b->tetrises,want=k-t;float v;if(!want)v=1e9;else if(a[j].finished||n<=0)v=-1e9;
  else if(n<=2){int c=need(a+j,n);v=c==want&&maxHeight(a+j)<=4*c?toTen(a+j,n,c):0;} // the last three pieces are easy to see through
  else{Board x=a[j];x.horizon=n;Cache c;float z[K];cached(&x,&s.target,&c);memcpy(z,head.target.w[D],sizeof z);mul(D,K,1,c.sum,(const float*)(head.target.w+0),z);v=z[want-1];
    if(mix){cacheAt=2;cached(&x,&early,&c);cacheAt=0;memcpy(z,earlyHead.w[D],sizeof z);mul(D,K,1,c.sum,(const float*)(earlyHead.w+0),z);v+=mix*z[want-1];}}
  if(v>free)free=v,freely=barred;if(barred)continue;if(v>top)top=v,best=j;}
 warnings+=freely;return best;}
static int landScore(const Board*b,const Board*a,int m,int n){int best=0;float top=-INFINITY;for(int j=0;j<m;j++){int bad=rule&&(a[j].finished||(a[j].linesCleared-b->linesCleared)%4);float v=(bad?-1e9:0)+a[j].score-b->score+(a[j].finished||!n?0:curve(nes(a+j,n)));if(v>top)top=v,best=j;}return best;}
int main(int argc,char**argv){
 assert(argc==6);int ten=!strcmp(argv[1],"ten"),forScore=!strcmp(argv[1],"score"),look=getenv("SEARCH")?atoi(getenv("SEARCH")):0,byChance=!strcmp(argv[2],"chance");assert(byChance||!strcmp(argv[2],"worth"));double pull=atof(argv[3]);int first=atoi(argv[4]),games=atoi(argv[5]);
 initTables();initBasis();tableSetup();nesOpen(getenv("NES")); if(getenv("ENDING"))ending=atoi(getenv("ENDING"));all100=getenv("ALL")!=0;would=getenv("WOULD")!=0;playOn=all100||getenv("PLAYON")!=0;if(getenv("WARN"))warned=atof(getenv("WARN"));if(getenv("NOISE"))noise=atof(getenv("NOISE"));if(getenv("LOST"))lost0=atof(getenv("LOST"));if(getenv("UNDER"))under=atof(getenv("UNDER"));if(getenv("DEPTH"))tenDepth=atoi(getenv("DEPTH"));if(getenv("NEARLY"))nearly=atoi(getenv("NEARLY"));if(getenv("LATENET"))lateLoad(getenv("LATENET"));tenTeacher(getenv("TENNET"));
 rule=getenv("RULE")?atoi(getenv("RULE")):0;if(!ten&&!forScore){mix=atof(argv[1]);model(getenv("GOALS"));build(&s.target,&slow);FILE*x=fopen(getenv("EARLY"),"rb");assert(x&&fread(&early,sizeof early,1,x)==1&&fread(&earlyHead,sizeof earlyHead,1,x)==1&&fgetc(x)==EOF);fclose(x);cacheAt=2;build(&early,&earlyTable);tabulate(&early,&earlyTable);cacheAt=0;}
 if(getenv("OWN")){assert(ten);FILE*x=fopen(getenv("OWN"),"rb");assert(x&&fread(&early,sizeof early,1,x)==1&&fgetc(x)==EOF);fclose(x);cacheAt=2;build(&early,&earlyTable);tabulate(&early,&earlyTable);cacheAt=0;ownNet=1;}
 for(int g=first;g<first+games;g++){
  Pieces r={mix64(g+0x7e4ull)};wobble=(Pieces){mix64(g+0x51d3ull)};int low=0;double least=1,tilt=0;warnings=0;Board b={0};int made=0,played=0,n=0;double far=0,most=0;char dealt[CAP+1]={0};int end=0,lines=0;double lost=0,before=0,sum4[4]={0},cut4[4]={0},same2[2]={0};int still=1;
  for(int h=CAP;h>0;h--){
   Board a[7][MAXC];int m[7],in[7];double p[7],sum=0,v[7]={0};for(int q=0;q<7;q++)m[q]=choices(&b,q,a[q]),in[q]=1;
   double best[7],all=0;for(int q=0;q<7;q++){best[q]=0;for(int j=0;j<m[q];j++){double u=left10(a[q]+j,h-1);if(u>best[q])best[q]=u;}all+=best[q];}before=all/7;
   if(ending==1||ending==5?h<=3:ending==4&&h<=2){ // the kinder ending
    int works=0;for(int q=0;q<7;q++){int ok=0;for(int j=0;j<m[q]&&!ok;j++)ok=h==1?q==0&&a[q][j].tetrises==K:left10(a[q]+j,h-1)>0||(need(a[q]+j,h-1)>=0&&!a[q][j].finished&&a[q][j].tetrises+need(a[q]+j,h-1)==K&&alive(a[q]+j,h-1)&&toTen(a[q]+j,h-1,need(a[q]+j,h-1))>0);in[q]=ok;works+=ok;}
    if(h==1){for(int q=0;q<7;q++)in[q]=q==0;}
    else if(!works)for(int q=0;q<7;q++)in[q]=1;
    else if(h==3){assert(works<=4);while(works<4){int q=nextPiece(&r);if(!in[q])in[q]=1,works++;}}}
   double top=-1e30;
   if(pull&&(ending==2||(h>1&&(ending==1||h>3)&&ending!=5)||(ending==5&&h>3)||(ending==4&&h>1))){for(int q=0;q<7;q++){double w=-1e30;for(int j=0;j<m[q];j++){double u=byChance?says10(a[q]+j,h-1):a[q][j].score-b.score+(a[q][j].finished?0:curve(nes(a[q]+j,100)));if(u>w)w=u;}if(w<-1e29)w=0;v[q]=byChance?w:pull*w/3700;}
    if(byChance){double high=0;for(int q=0;q<7;q++)if(v[q]>high)high=v[q];double least=h>3?high*under:0;for(int q=0;q<7;q++)v[q]=pull*log(v[q]>least?v[q]:least>0?least:1e-300);}
    for(int q=0;q<7;q++)if(in[q]&&v[q]>top)top=v[q];
    if(byChance&&top<pull*-600)for(int q=0;q<7;q++)v[q]=top=0;}
   else top=0;
   for(int q=0;q<7;q++)sum+=p[q]=in[q]?exp(v[q]-top):0;double c=uniform(&r)*sum;int k=-1;for(int q=0;q<7;q++){p[q]/=sum;if(k<0&&in[q]&&(c-=p[q]*sum)<0)k=q;}if(k<0)for(int q=0;q<7;q++)if(in[q])k=q;
   if(all100&&h>3){double mean=0,own=0,all7[7];for(int q=0;q<7;q++){double w=m[q]?-1e30:0;for(int j=0;j<m[q];j++){double u=a[q][j].score-b.score+(a[q][j].finished?0:curve(nes(a[q]+j,100)));if(u>w)w=u;}mean+=w/7;all7[q]=w;if(q==k)own=w;if(p[q]>0)sum4[2]+=p[q]*log(7*p[q]);}if(would)for(int i=0;i<2;i++){double y=i?2.4:1,z=0,e[7];for(int q=0;q<7;q++)z+=e[q]=exp(y*(all7[q]-mean)/3700);for(int q=0;q<7;q++)same2[i]+=e[q]/z*log(7*e[q]/z);}sum4[0]++;sum4[1]+=log(7*p[k]);sum4[3]+=own-mean;}
   if(h>3){for(int q=0;q<7;q++){if(p[q]>0)far+=p[q]*log(7*p[q]);if(p[q]>most)most=p[q];}n++;}
   if(h>1)tilt+=log(7*p[k]);dealt[played++]="IOJLSZT"[k];if(!m[k]){end=all>0?2:3;break;}
   int was=landFrom=b.linesCleared;b=a[k][ten?land10(a[k],m[k],h-1,look):forScore?landScore(&b,a[k],m[k],h-1):landMix(&b,a[k],m[k],h-1)];lines=b.linesCleared-was;
   if(all100&&still){memcpy(cut4,sum4,sizeof sum4);still=alive(&b,h-1);}
   if(playOn){double z=alive(&b,h-1)?left10(&b,h-1):0;if(z<least&&h>1)least=z;if(z>=lost0)low=0;else if(!low)low=played;
    if(b.finished||(!all100&&lines&&lines!=4)||(h==1&&b.tetrises!=K)){end=best[k]>0?1:all>0?2:3;break;}if(h==1)made=1;continue;}
   if(!alive(&b,h-1)||(h==1&&b.tetrises!=K)){end=best[k]>0?1:all>0?2:3;break;}double now=left10(&b,h-1);if(best[k]>0&&now>0)lost+=log(best[k]/now);if(h==1)made=1;}
  printf("%d,%d,%d,%d,%.5f,%.4f,%s,%d,%d,%.3g,%.3f,%d,%.3g,%.3f,%d",g,made,played,b.tetrises,far/(n?n:1),most,dealt,end,lines,before,lost,low,least,tilt,warnings);if(all100)for(int i=0;i<8;i++)printf(",%.4f",i<4?sum4[i]:cut4[i-4]);if(would)printf(",%.4f,%.4f",same2[0],same2[1]);puts("");}
}
