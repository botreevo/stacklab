/* A match in a room, one player at a time: luck by the app's rule of today or from a budget (PLAN.md, "Luck from a budget in matches and co-op").
   All players of a match have the same random times for each deal, so a game doesn't depend on who else plays, and games are paired up afterwards (tools/luckmatch.py).
     luckmatch RULE LEVEL FIRST GAMES PIECES > file      RULE: today     x = strength x (worth less the average), worth in points by nes-value told 100, as the app deals now
                                                               even      the level's push at every deal, by the tricks to come
                                                               FILE      a table of what saved push is worth (src/luckprice.h)
   The player goes by record-value told 100: the 3 best landings judged one piece ahead (SEARCH=1: no search). TIMES=today's strength times this (1). START=pieces' worth of push saved at the start (0). SLIP=.05: that share of its moves is any landing at all. CARELESS=.05: it picks a landing with odds e^(value / .05 tricks), without search. DEEP=1: the best 3 of 8 judged one piece ahead are judged two pieces ahead
   Out, for each game: float pieces landed; then PIECES+1 floats, the score (tricks, and those to come in 100 pieces, tenths) before each piece; PIECES floats, the push spent (mean square of x); 7 x PIECES floats with WORTHS=1
   gcc -std=gnu11 -O3 -march=native -ffast-math -w -Isrc src/luckmatch.c -lm */
#define APPLUCK_PARTS
#include "appluck.c"
#define ncb rcb
#define nck rck
#define nrk rrk
#define nrb rrb
#define nlk rlk
#define nlb rlb
#define nd1 rd1
#define nb1 rb1
#define nd2 rd2
#define nb2 rb2
#define nok rok
#define nob rob
#define nct rct
#define nbasis rbasis
#define nl rl
#define nesOpen recOpen
#define NESMEMO RECMEMO
#define NesShare RecShare
#define nesRows recRows
#define nesCols recCols
#define nesRow recRow
#define nesCol recCol
#define nes rec
#include "nesvalue.h"
#undef nes
#include "luckprice.h"
static uint32_t mixed(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^x>>16;}
static double soft(double x){return .5*(x+sqrt(x*x+.01));}
static double come(const Board*b){return b->finished?0:soft(rec(b,100)/1.2);} // tricks to come in 100 pieces
static const double STRENGTH[41]={-8.6455,-8.2263,-7.8129,-7.4048,-7.0012,-6.6013,-6.2046,-5.8101,-5.4169,-5.0241,-4.6306,-4.235,-3.836,-3.4315,-3.0195,-2.5969,-2.1594,-1.7003,-1.2079,-.65721,0,.89465,2.0426,3.4283,5.0504,6.903,8.9824,11.285,13.805,16.536,19.469,22.593,25.895,29.36,32.97,36.707,40.552,44.483,48.478,52.516,56.573};
static double strength(double l){l=fmin(20,fmax(-20,l))+20;int i=fmin(39,floor(l));return STRENGTH[i]+(l-i)*(STRENGTH[i+1]-STRENGTH[i]);}
static double ahead(const Board*z,double v,int from,int pieces){if(z->finished)return v; // tricks made since and to come, over the best replies to each piece that may come
 double q=0;for(int p=0;p<7;p++){Board y[256];int o=choices(z,p,y),j=0;double t=0;for(int i=0;i<o;i++){double r=y[i].tetrises-from+come(y+i);if(r>t)t=r,j=i;}q+=(pieces>1&&o?ahead(y+j,t,from,pieces-1):t)/7;}return q;}
int main(int argc,char**argv){
 assert(argc==6);initTables();nesOpen("app/nes-value.weights");recOpen("app/record-value.weights");double careless=getenv("CARELESS")?atof(getenv("CARELESS")):0,level=atof(argv[2]),start=getenv("START")?atof(getenv("START")):0,slip=getenv("SLIP")?atof(getenv("SLIP")):0;int first=atoi(argv[3]),games=atoi(argv[4]),N=atoi(argv[5]),deep=!!getenv("DEEP"),search=getenv("SEARCH")?atoi(getenv("SEARCH")):3,worths=!!getenv("WORTHS");
 double times=getenv("TIMES")?atof(getenv("TIMES")):1;int rule=!strcmp(argv[1],"today")?0:!strcmp(argv[1],"even")?1:2;Prices T;if(rule==2)pricesRead(&T,argv[1]);double unit=.0425*.0425*level*level,sign=level<0?-1:1;
 static Board a[7][256];static double v[7][256];float*out=malloc(4*(9*N+2));
 for(int g=first;g<first+games;g++){Board b={0};double saved=start*unit;Pieces s={(uint32_t)g*2654435761u^0x51a95e11u};int n=0;for(int i=0;i<9*N+2;i++)out[i]=0;out[1]=round(10*come(&b))/10;
  while(n<N){double w[7],now[7],x[7]={0},e=0;int c[7],at[7];
   for(int p=0;p<7;p++){c[p]=choices(&b,p,a[p]);w[p]=0;at[p]=0;for(int i=0;i<c[p];i++){v[p][i]=a[p][i].tetrises-b.tetrises+come(a[p]+i);if(!i||v[p][i]>w[p])w[p]=v[p][i],at[p]=i;}now[p]=w[p];}
   if(level){if(!rule){double k=strength(level)*times/3700,mean=0;for(int p=0;p<7;p++){double top=0;for(int i=0;i<c[p];i++){double q=a[p][i].score-b.score+(a[p][i].finished?0:curve(nes(a[p]+i,100)));if(!i||q>top)top=q;}x[p]=k*top;mean+=x[p]/7;}for(int p=0;p<7;p++)x[p]-=mean;}
    else{saved+=unit;for(int p=0;p<7;p++)now[p]*=sign;if(rule==1)tiltFor(now,saved,x);else deal(&T,now,level,saved,x);}}
   double low=1e300;int k=0;uint32_t h=mixed(g^mixed(n+0x3c6ef372u));for(int p=0;p<7;p++){e+=x[p]*x[p]/7;double t=log(-log((mixed(h+(uint32_t)p*0x9e3779b9u)+.5)/4294967296.))-x[p];if(t<low)low=t,k=p;}
   if(rule){saved=rule==1?0:saved-e;assert(saved>=-1e-9*unit);if(saved<0)saved=0;}
   out[2+N+n]=e;if(worths)for(int p=0;p<7;p++)out[2+2*N+7*n+p]=w[p];
   if(!c[k]){b.finished=1;out[2+n]=b.tetrises;n++;break;}
   int best=at[k];if(careless>0){double q[256],sum=0;for(int i=0;i<c[k];i++)sum+=q[i]=exp((v[k][i]-v[k][best])/careless);double u=uniform(&s)*sum;for(best=0;best<c[k]-1&&(u-=q[best])>=0;best++);}
   else if(search>1){int used[8],m=0;double got[8],top=-1;for(;m<(deep?8:search)&&m<c[k];m++){int j=-1;for(int i=0;i<c[k];i++){int u=0;for(int l=0;l<m;l++)u|=used[l]==i;if(!u&&(j<0||v[k][i]>v[k][j]))j=i;}used[m]=j;got[m]=ahead(a[k]+j,v[k][j],b.tetrises,1);}
    if(deep){int t[3],h=0;for(;h<3&&h<m;h++){t[h]=-1;for(int i=0;i<m;i++){int u=0;for(int l=0;l<h;l++)u|=t[l]==i;if(!u&&(t[h]<0||got[i]>got[t[h]]))t[h]=i;}}for(int i=0;i<h;i++){double q=ahead(a[k]+used[t[i]],v[k][used[t[i]]],b.tetrises,2);if(q>top)top=q,best=used[t[i]];}}
    else for(int i=0;i<m;i++)if(got[i]>top)top=got[i],best=used[i];}
   Board to=a[k][best];if(slip>0&&uniform(&s)<slip)to=a[k][(int)(uniform(&s)*c[k])];
   b=to;out[2+n]=b.tetrises+round(10*come(&b))/10;n++;if(b.finished)break;}
  out[0]=n;for(int i=n;i<N;i++)out[2+i]=b.tetrises;fwrite(out,4,2+2*N+(worths?7*N:0),stdout);}
}
