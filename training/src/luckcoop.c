/* Co-op in the app: one board, two seats placing a piece each in turn, to the GOAL-th Tetris (3) or a full board. A piece is dealt by the luck of the seat whose turn it is, and paid for from that seat's own push.
     luckcoop RULE LEVEL_A LEVEL_B FIRST GAMES PIECES     RULE: today   x = strength x (worth less the average), points made and to come in 100 pieces by nes-value: the app as it is
                                                                even    every deal spends its seat's push for one piece, on the fewest pieces still needed (by the race network's second output)
                                                                purse:FILE  src/luckpurse.h's table for the endless game, on the same over 14.5, the pieces a Tetris takes. Each seat saves for itself
   A line a game: game, pieces, 1 if the goal was reached, Tetrises still to make; then for each seat its deals, the push spent (sum of the mean squares of x), the most in a deal, the most it was ever over what its deals had added; and last the deals with no push at all
   MODEL, RULE_FILE, HONEST, NES as src/luckrace.c's. Players, both seats alike: LOOK=n the best n landings judged one piece further (3, as the app); SLIP=.05 that share of moves is any landing at all; CARELESS=t a landing with odds e^(value / t pieces), no search. SKIPS=p a turn is passed on with that chance, again and again; SKIPS=twice each is passed on and back; SKIPS=first the second seat is never dealt a piece; SKIPS=rich the seat with more saved is dealt the next. The piece passed on is the same one, and the seat it was dealt to has paid. JUDGE=n: on rough boards, in one deal of five, n fair games on from the best and the worst piece by the forecast. CHECK=1: each game is gone over again from its boards alone. EXAMPLES=n with it: prints one deal in n instead: rows from the top, Tetrises to make, level, the other seat's, push there is, seven worths, seven x, cost, and 1 for each of the seven that can't live
   TIES=e,.. with CHECK: a line a deal instead: game, Tetrises to make, level, then for each e the most any piece's odds move between the board as it lies having e more on the race network's first output and e less: how far two copies of the network could differ over which way round they read it
   STEPS=1 with CHECK: one deal in four instead, the same board and savings with one Tetris fewer to make: Tetrises to make, game, level, how far the seven x move (root mean square), how large they are, as src/coopfar.c's JUMPS
   Built as src/luckrace.c */
#define main totensMain
#include "totens.c"
#undef main
#include "nesvalue.h"
#include "luckpurse.h"
#include "luckprice.h"
// from src/luckrace.c, as it is there, but for the goal
static double also[74];static int goal=3;
// LIMIT: 3, the rule: a landing that lives counts by the forecast, however bad, and a piece that can't live as an empty board or as the worst of the seven, whichever is worse. 1: no board counts as worse than an empty one, as before 29 December. 0: a piece that can't live always counts as an empty board. 2: any landing that tops out does, and a piece is worth its best
static int limit=3;static double again; // again: the pieces an empty board needs
static double shownAt(const Board*b,int go,float*y){Cache c;Board x=*b;x.horizon=told[go];*y=cached(&x,&s.target,&c);double v=also[63+go];for(int i=0;i<64;i++)v+=c.sum[i]*also[i];return fmax(1,v);}
// SIDES=t: the two ways round weighted by how close they are, the better one 1 / (1 + e^(-the lead of its first output / t)). 0, the rule: the better one alone. NUDGE=e, for TIES: the board as it lies gets e more
static double sides,nudge;
static double needs(const Board*b,int go,float*y){Board m=flipped(*b);float z;double v=shownAt(b,go,y),w=shownAt(&m,go,&z),d=z-*y-nudge;if(sides>0){double t=1/(1+exp(-d/sides));v=t*w+(1-t)*v;}else if(d>0)v=w;*y=fmaxf(*y,z);return v;}
static void worthsOf(const Board*b,int piece,int go,int kinds,double*o){
 Board c[MAXC],x=*b;x.score=x.linesCleared=x.tetrises=x.finished=0;x.horizon=100;int n=choices(&x,piece,c);double few=limit==1?again:INFINITY,pick=again;int dies=!n;float top=-INFINITY,y;o[0]=0;
 for(int i=0;i<n;i++){
  if(kinds&1){double v=0;if(!c[i].finished){float z=nes(c+i,100);v=.5*(z+sqrt(z*z+.01));}v=((int[]){0,40,100,300,1200}[c[i].linesCleared]+1000*v)/3700;if(!i||v>o[0])o[0]=v;}
  if(c[i].finished)dies=1;
  if(kinds&2&&!c[i].finished){int k=go-(c[i].tetrises>0);if(!k){few=pick=0;top=INFINITY;continue;}double v=needs(c+i,k,&y);y-=base[k];few=fmin(few,v);if(y>top)top=y,pick=v;}}
 if(limit==2&&dies)few=fmin(few,again);
 o[1]=-few;o[2]=-pick;} // -infinity: no landing lives (livesOf)
static void livesOf(double*w){double low=-again;for(int i=0;i<7;i++)if(w[i]>-INFINITY)low=fmin(low,w[i]);for(int i=0;i<7;i++)if(w[i]==-INFINITY)w[i]=limit==3?low:-again;}
static const double STRENGTH[41]={-8.6455,-8.2263,-7.8129,-7.4048,-7.0012,-6.6013,-6.2046,-5.8101,-5.4169,-5.0241,-4.6306,-4.235,-3.836,-3.4315,-3.0195,-2.5969,-2.1594,-1.7003,-1.2079,-.65721,0,.89465,2.0426,3.4283,5.0504,6.903,8.9824,11.285,13.805,16.536,19.469,22.593,25.895,29.36,32.97,36.707,40.552,44.483,48.478,52.516,56.573};
/* One deal's x for each piece, and what it costs: known before the piece is drawn, from the board, the Tetrises to make, the level of the seat whose turn it is, and what that seat has saved */
static double worthOf[7]; // the last deal's
static double times=1; // today's strengths times this, for a fair comparison (TIMES)
static double oddsOn(const Board*b,int go,int even,const Purse*u,double level,double*left,double*x){
 double w[7],o[3],m=0,mean=0,add=.0425*.0425*level*level;memset(x,0,56);if(!level)return 0;*left+=add;
 for(int i=0;i<7;i++){worthsOf(b,i,go,even?2:1,o);w[i]=o[even];}if(even)livesOf(w);for(int i=0;i<7;i++)mean+=w[i]/7;
 if(u){for(int i=0;i<7;i++)w[i]/=14.5;memcpy(worthOf,w,56);purseDeal(u,w,*left,level,x);}
 else if(even){if(level<0)for(int i=0;i<7;i++)w[i]=-w[i];tiltFor(w,add,x);}
 else{int l=lrint(level)+20;assert(l>=0&&l<=40);for(int i=0;i<7;i++)x[i]=times*STRENGTH[l]*(w[i]-mean);}
 for(int i=0;i<7;i++)m+=x[i]*x[i]/7;*left-=m;return m;}
int main(int argc,char**argv){
 assert(argc==7);initTables();initBasis();char t[900];snprintf(t,sizeof t,"%s:%s",getenv("MODEL"),getenv("RULE_FILE"));player(t);assert(racer);both=safe=1;ahead=getenv("LOOK")?atoi(getenv("LOOK")):3;extra=150;emptyWorth();
 FILE*f=fopen(getenv("HONEST"),"rb");assert(f&&fread(also,8,74,f)==74);fclose(f);nesOpen(getenv("NES"));if(getenv("LIMIT"))limit=atoi(getenv("LIMIT"));if(getenv("SIDES"))sides=atof(getenv("SIDES"));const char*look=getenv("JUDGE");if(getenv("GOAL"))goal=atoi(getenv("GOAL"));{float y;Board z={0};again=needs(&z,goal,&y);}
 if(getenv("TIMES"))times=atof(getenv("TIMES"));int purse=!strncmp(argv[1],"purse:",6),even=purse||!strcmp(argv[1],"even"),check=!!getenv("CHECK");static Purse U;if(purse)purseRead(&U,argv[1]+6);static Board past[4096];static double given[4096][9];static int to[4096],by[4096];const char*skips=getenv("SKIPS");double pass=skips?atof(skips):0;long same=0;assert(atoi(argv[6])<=4096);double level[2]={atof(argv[2]),atof(argv[3])},slip=getenv("SLIP")?atof(getenv("SLIP")):0,loose=getenv("CARELESS")?atof(getenv("CARELESS")):0;int pieces=atoi(argv[6]);
 for(int g=atoi(argv[4]),end=g+atoi(argv[5]);g<end;g++){
  int go=goal,n=0;LongPieces r={mix64(g+0xc00bull)};Pieces own={(uint32_t)g*2654435761u^0x51a95e11u};Board b={0};double spent[2]={0},most[2]={0},over[2]={-1e9,-1e9},left[2]={0};int deals[2]={0},out=0,turn=0,silent=0;
  while(n<pieces&&go&&!out){
   int k=turn;double x[7],p[7],add=.0425*.0425*level[k]*level[k],m=oddsOn(&b,go,even,purse?&U:0,level[k],left+k,x);
   if(check)past[n]=b,to[n]=go,by[n]=k,memcpy(given[n],x,56),given[n][7]=m,given[n][8]=left[k];
   spent[k]+=m;deals[k]++;most[k]=fmax(most[k],m);silent+=m<1e-12;over[k]=fmax(over[k],-left[k]);
   if(look&&n%5==2){double o[3];int lo=0,hi=0;double live[7],cut=0;for(int i=0;i<7;i++){worthsOf(&b,i,go,2,o);live[i]=-o[1];cut+=live[i]>=again;}
    for(int i=0;i<7;i++){if(live[i]<live[hi])hi=i;if(live[i]>live[lo])lo=i;}
    if(cut>0){printf("%d,%d,%d,%d,%.2f",g,n,go,(int)cut,again);int N=atoi(look);for(int side=0;side<2;side++){int q=side?lo:hi;double pieces=0;int tops=0,fail=0;Board a;best(&b,q,go,0,&a);
      for(int t=0;t<N;t++){Board d=a;int G=go,m=0,out=a.finished;LongPieces f={mix64(g*1000003ull+n*4001+t)};if(!out&&a.tetrises)G--;while(m<400&&G&&!out){int q=(int)(((mix64(f.state+=0x9e3779b97f4a7c15ull)>>11)*0x1p-53)*7);Board e;best(&d,q,G,0,&e);m++;out=e.finished;if(!out&&e.tetrises)G--;d=e;}tops+=out;pieces+=out?m+again:m;fail+=!out&&G;}
      printf(",%.2f,%.4f,%.2f,%d",live[q],(double)tops/N,pieces/N,fail);}puts("");fflush(stdout);}}
   purseOdds(x,p);uint64_t z=mix64(r.state+=0x9e3779b97f4a7c15ull);double u=(z>>11)*0x1p-53;int q=0;for(;q<6&&(u-=p[q])>=0;q++);
   // who places it: whoever it's passed on to. Whoever comes after them is dealt the next
   if(skips){if(!strcmp(skips,"twice"))turn^=1,turn^=1;else if(!strcmp(skips,"first"))turn=1;else if(!strcmp(skips,"rich"))turn=left[1]>left[0]?0:left[0]>left[1]?1:turn;else while(uniform(&own)<pass)turn^=1;}
   turn^=1;
   Board a;if(loose>0||(slip>0&&uniform(&own)<slip)){Board c[MAXC];float v[MAXC];int m=landings(&b,q,go,0,c,v),j=0;if(!m){a=b;a.finished=1;}else{
      if(loose>0){double e[MAXC],sum=0;float top=-INFINITY;for(int i=0;i<m;i++)top=fmaxf(top,v[i]);for(int i=0;i<m;i++)sum+=e[i]=c[i].finished&&top>lost?0:exp((v[i]-top)*each/loose);double h=uniform(&own)*sum;for(;j<m-1&&(h-=e[j])>=0;j++);}else j=uniform(&own)*m;a=c[j];}}
   else best(&b,q,go,0,&a);
   n++;out=a.finished;if(!out&&a.tetrises)go--;b=a;}
  if(check){double had[2]={0};for(int i=0;i<n;i++){double x[7];Board from={0};memcpy(from.rows,past[i].rows,sizeof from.rows);memcpy(from.cols,past[i].cols,sizeof from.cols);double m=oddsOn(&from,to[i],even,purse?&U:0,level[by[i]],had+by[i],x);assert(m==given[i][7]&&had[by[i]]==given[i][8]&&!memcmp(x,given[i],56));same++;if(getenv("STEPS")&&to[i]>1&&m>1e-12&&i%4==1){double l=level[by[i]],keep=had[by[i]]+m-.0425*.0425*l*l,y[7],d=0,z=0;oddsOn(&from,to[i]-1,even,purse?&U:0,l,&keep,y);for(int q=0;q<7;q++)d+=(y[q]-x[q])*(y[q]-x[q])/7,z+=x[q]*x[q]/7;printf("%d,%d,%g,%.6f,%.6f\n",to[i],g,l,sqrt(d),sqrt(z));}
   if(getenv("TIES")){printf("%d,%d,%g",g,to[i],level[by[i]]);for(char*e=getenv("TIES");;e++){double E=strtod(e,&e),p[2][7],d=0;for(int j=0;j<2;j++){double keep=had[by[i]]+m-.0425*.0425*level[by[i]]*level[by[i]];nudge=j?E:-E;oddsOn(&from,to[i],even,purse?&U:0,level[by[i]],&keep,x);purseOdds(x,p[j]);}nudge=0;for(int q=0;q<7;q++)d=fmax(d,fabs(p[0][q]-p[1][q]));printf(",%.4f",d);if(!*e)break;}puts("");}
   if(getenv("EXAMPLES")&&i%atoi(getenv("EXAMPLES"))==3){for(int y=0;y<20;y++)printf("%03x",from.rows[y]);printf(",%d,%g,%g",to[i],level[by[i]],level[!by[i]]);printf(",%.17g",had[by[i]]+m);for(int p=0;p<7;p++)printf(",%.17g",worthOf[p]);for(int p=0;p<7;p++)printf(",%.17g",x[p]);printf(",%.17g,",m);for(int p=0;p<7;p++){double o[3];int L=limit;limit=0;worthsOf(&from,p,to[i],2,o);limit=L;putchar(o[1]==-INFINITY?'1':'0');}puts("");}}}
  if(!getenv("EXAMPLES")&&!getenv("TIES")&&!getenv("STEPS")){printf("%d,%d,%d,%d",g,n,!go,go);for(int k=0;k<2;k++)printf(",%d,%.6f,%.6f,%.3g",deals[k],spent[k],most[k],over[k]);printf(",%d\n",silent);}}
 if(check)fprintf(stderr,"%ld deals gone over again from their boards and who each piece was dealt to: every x, cost and what each seat had left the same to the last bit\n",same);return 0;}
