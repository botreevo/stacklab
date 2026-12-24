/* Perfect tens against luck: ten Tetrises in 100 pieces, which leaves the board empty, for several players and two kinds of dealer.
     tenluck PLAYER DEALER PULL FIRST GAMES     env: TEN_TABLE, TENNET=the perfect-ten network, NES=nes-value.weights, GOALS=a goals network and EARLY=its early copy for a mix
   PLAYER  ten       the perfect-ten player, SEARCH=n: its best n landings within .5 in the log of the chance are looked at one piece further
           WEIGHT    a number: the goals network plus that many times its early copy's log odds, going for ten
   DEALER  worth     odds in proportion to exp(PULL x worth / 3700), a piece's worth being its best landing's points now and in the next 100 pieces (nes-value with the curve, as in app-luck)
           chance    odds in proportion to the perfect-ten player's chance after the piece's best landing, to the power PULL. Even odds if no piece keeps ten possible
   The last piece is an I. While ten is possible, three types that can't lead to it aren't dealt third from last and none of those second from last (dealPruned in goals.c); luck chooses among the rest.
   A game stops as soon as ten is impossible. A line: game,made it,pieces played,Tetrises,mean departure from even odds in nats a piece (the last three pieces aside),largest odds,pieces dealt */
#define main goalsMain
#include "goals.c"
#undef main
#include "nesvalue.h"
_Static_assert(CACHES>2&&KNOWNI,"three networks: the player's, the perfect-ten one and the early copy");
static Net early;static Head earlyHead;static Table earlyTable;static float mix;
static float curve(float x){return 500*(x+sqrtf(x*x+.01f));}
static int need(const Board*b,int n){int c=4*n;for(int i=0;i<20;i++)c+=__builtin_popcount(b->rows[i]);return c%40?-1:c/40;}
static float left10(const Board*b,int n){int m=need(b,n);if(b->finished||m<0||b->tetrises+m!=K)return 0;return n?tenSays(b,n):1;} // the perfect-ten player's chance after a landing with n to come
static int alive(const Board*b,int n){int m=need(b,n);if(b->finished||m<0||b->tetrises+m!=K)return 0;if(!n)return 1;int h=maxHeight(b);if(h>4*m)return 0;if(m==1&&n<=tenDepth)return tableChance(b,n,h)>0;return 1;}
static float tops(const Board*b,int n){float s=0;for(int q=0;q<7;q++){Board a[MAXC];int m=choices(b,q,a);float t=0;for(int j=0;j<m;j++){float v=left10(a+j,n-1);if(v>t)t=v;}s+=t;}return s/7;}
static int land10(const Board*a,int m,int n,int look){ // n to come after the landing
 float u[MAXC];int best=0;for(int j=0;j<m;j++){u[j]=left10(a+j,n);if(u[j]>u[best])best=j;}
 if(!look||u[best]<=0||n<2)return best;
 float least=u[best]*expf(-.5f),top=-1;int pick=best,close=0;for(int j=0;j<m;j++)close+=u[j]>=least;if(close<2)return best;
 for(int k=0;k<look;k++){int i=-1;for(int j=0;j<m;j++)if(u[j]>=least&&(i<0||u[j]>u[i]))i=j;if(i<0)break;u[i]=-1;float v=tops(a+i,n);if(v>top)top=v,pick=i;}
 return pick;}
static int landMix(const Board*b,const Board*a,int m,int n){ // by the log odds of the Tetrises still to make, as strengths.c: no exact knowledge before the last three pieces
 int k=K-b->tetrises,best=0;float top=-INFINITY;
 for(int j=0;j<m;j++){int t=a[j].tetrises>b->tetrises,want=k-t;float v;if(!want)v=1e9;else if(a[j].finished||n<=0)v=-1e9;
  else if(n<=2){int c=need(a+j,n);v=c==want?toTen(a+j,n,c):0;} // the last three pieces are easy to see through
  else{Board x=a[j];x.horizon=n;Cache c;float z[K];cached(&x,&s.target,&c);memcpy(z,head.target.w[D],sizeof z);mul(D,K,1,c.sum,(const float*)(head.target.w+0),z);v=z[want-1];
    if(mix){cacheAt=2;cached(&x,&early,&c);cacheAt=0;memcpy(z,earlyHead.w[D],sizeof z);mul(D,K,1,c.sum,(const float*)(earlyHead.w+0),z);v+=mix*z[want-1];}}
  if(v>top)top=v,best=j;}
 return best;}
int main(int argc,char**argv){
 assert(argc==6);int ten=!strcmp(argv[1],"ten"),look=getenv("SEARCH")?atoi(getenv("SEARCH")):0,byChance=!strcmp(argv[2],"chance");assert(byChance||!strcmp(argv[2],"worth"));double pull=atof(argv[3]);int first=atoi(argv[4]),games=atoi(argv[5]);
 initTables();initBasis();tableSetup();nesOpen(getenv("NES"));tenTeacher(getenv("TENNET"));
 if(!ten){mix=atof(argv[1]);model(getenv("GOALS"));build(&s.target,&slow);FILE*x=fopen(getenv("EARLY"),"rb");assert(x&&fread(&early,sizeof early,1,x)==1&&fread(&earlyHead,sizeof earlyHead,1,x)==1&&fgetc(x)==EOF);fclose(x);cacheAt=2;build(&early,&earlyTable);tabulate(&early,&earlyTable);cacheAt=0;}
 for(int g=first;g<first+games;g++){
  Pieces r={mix64(g+0x7e4ull)};Board b={0};int made=0,played=0,n=0;double far=0,most=0;char dealt[CAP+1]={0};
  for(int h=CAP;h>0;h--){
   Board a[7][MAXC];int m[7],in[7];double p[7],sum=0,v[7]={0};for(int q=0;q<7;q++)m[q]=choices(&b,q,a[q]),in[q]=1;
   if(h<=3){ // the kinder ending
    int works=0;for(int q=0;q<7;q++){int ok=0;for(int j=0;j<m[q]&&!ok;j++)ok=h==1?q==0&&a[q][j].tetrises==K:left10(a[q]+j,h-1)>0||(need(a[q]+j,h-1)>=0&&!a[q][j].finished&&a[q][j].tetrises+need(a[q]+j,h-1)==K&&alive(a[q]+j,h-1)&&toTen(a[q]+j,h-1,need(a[q]+j,h-1))>0);in[q]=ok;works+=ok;}
    if(h==1){for(int q=0;q<7;q++)in[q]=q==0;}
    else if(!works)for(int q=0;q<7;q++)in[q]=1;
    else if(h==3){assert(works<=4);while(works<4){int q=nextPiece(&r);if(!in[q])in[q]=1,works++;}}}
   double top=-1e30;
   if(pull&&h>1){for(int q=0;q<7;q++){double w=-1e30;for(int j=0;j<m[q];j++){double u=byChance?left10(a[q]+j,h-1):a[q][j].score-b.score+(a[q][j].finished?0:curve(nes(a[q]+j,100)));if(u>w)w=u;}if(w<-1e29)w=0;v[q]=byChance?pull*log(w>0?w:1e-300):pull*w/3700;if(in[q]&&v[q]>top)top=v[q];}
    if(byChance&&top<pull*-600)for(int q=0;q<7;q++)v[q]=top=0;}
   else top=0;
   for(int q=0;q<7;q++)sum+=p[q]=in[q]?exp(v[q]-top):0;double c=uniform(&r)*sum;int k=-1;for(int q=0;q<7;q++){p[q]/=sum;if(k<0&&in[q]&&(c-=p[q]*sum)<0)k=q;}if(k<0)for(int q=0;q<7;q++)if(in[q])k=q;
   if(h>3){for(int q=0;q<7;q++){if(p[q]>0)far+=p[q]*log(7*p[q]);if(p[q]>most)most=p[q];}n++;}
   dealt[played++]="IOJLSZT"[k];if(!m[k])break;
   b=a[k][ten?land10(a[k],m[k],h-1,look):landMix(&b,a[k],m[k],h-1)];if(!alive(&b,h-1))break;if(h==1)made=1;}
  printf("%d,%d,%d,%d,%.5f,%.4f,%s\n",g,made,played,b.tetrises,far/n,most,dealt);}
}
