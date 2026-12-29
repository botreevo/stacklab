/* Luck in the race to ten Tetrises: the race network with the app's search (totens.c), topping out starts over with all ten to make, and pieces dealt by a rule of luck. For tools/luckrace.sh.

   luckrace FIRST GAMES PIECES     races of at most PIECES. MODEL and RULE the network, HONEST its second output (float64: 64 weights, then the pieces for 1 to 10 to go), NES=app/nes-value.weights. ANY=1: race n goes to 1 + n % 10. GOAL=k: to k
     A line a race: race, pieces, Tetrises to go at the end, top-outs, deals with no push at all, push spent (sum of the mean squares of x), the most in one deal, the most it was ever over what its pieces had added, that much left at the end
   WORTH=nes      a piece is worth its best landing's points, made and in the next 100 pieces by nes-value, over 3,700. The app's rule until now
         least    less the fewest pieces still needed after any of its landings, by the network's second output; a top-out leaves an empty board with all to make
         pick     less those needed after the landing it would play at once
   SLIP=p         any landing at all on that share of moves. LOOSE=t: landings at odds e^(-pieces still needed / t), by the network at once
   PULL=s, LEVEL=l START=n as src/luckendless.c. PLAIN=file: the endless game's table (luckpurse.h), for worths over PER (1; 14.5 pieces make a Tetris). That's the rule chosen. TABLE=file: a table for races alone (luckrace.h), tried and not taken
   LIMIT=1        no board counts as worse than an empty one, as before 29 December. Without: a landing that lives counts by the forecast, however bad, and a piece that can't live as an empty board or as the worst of the seven, whichever is worse. EXAMPLES=n with REPLAY: only one deal in n, as src/luckcoop.c's, without the other seat's level. LOOK=n: the search looks at n landings (3)
   REPLAY=1       at the end of each race its boards alone, and where it topped out, are gone over again, and every worth, x and amount saved compared, to the last bit. Then from half-way with nothing saved: the largest change in any odds from there, and after 10, 100 and 1,000 more pieces. To stderr
   TIES=e,..      with REPLAY and WORTH=least: a line a deal instead, as src/luckcoop.c's
   KEEP=file      every deal: int32 race and piece number, float32 the push left before it, its push, then int32 the piece dealt, float32 seven worths of each kind and 1 if it topped out, 2 if the race was won */
#define main totensMain
#include "totens.c"
#undef main
#include "nesvalue.h"
#include "luckpurse.h"
#include "luckrace.h"
static double also[74];static int goal=10;static int limit=0,silent; // LIMIT=1
static double again; // again: the pieces an empty board needs
static double shownAt(const Board*b,int go,float*y){Cache c;Board x=*b;x.horizon=told[go];*y=cached(&x,&s.target,&c);double v=also[63+go];for(int i=0;i<64;i++)v+=c.sum[i]*also[i];return fmax(1,v);}
// SIDES=t: the two ways round weighted by how close they are, the better one 1 / (1 + e^(-the lead of its first output / t)). 0, the rule: the better one alone. NUDGE=e, for TIES: the board as it lies gets e more
static double sides,nudge;
static double needs(const Board*b,int go,float*y){Board m=flipped(*b);float z;double v=shownAt(b,go,y),w=shownAt(&m,go,&z),d=z-*y-nudge;if(sides>0){double t=1/(1+exp(-d/sides));v=t*w+(1-t)*v;}else if(d>0)v=w;*y=fmaxf(*y,z);return v;}
static void worthsOf(const Board*b,int piece,int go,int kinds,double*o){
 Board c[MAXC],x=*b;x.score=x.linesCleared=x.tetrises=x.finished=0;x.horizon=100;int n=choices(&x,piece,c);double few=limit?again:INFINITY,pick=again;float top=-INFINITY,y;o[0]=0;
 for(int i=0;i<n;i++){
  if(kinds&1){double v=0;if(!c[i].finished){float z=nes(c+i,100);v=.5*(z+sqrt(z*z+.01));}v=((int[]){0,40,100,300,1200}[c[i].linesCleared]+1000*v)/3700;if(!i||v>o[0])o[0]=v;}
  if(kinds&2&&!c[i].finished){int k=go-(c[i].tetrises>0);if(!k){few=pick=0;top=INFINITY;continue;}double v=needs(c+i,k,&y);y-=base[k];few=fmin(few,v);if(y>top)top=y,pick=v;}}
 o[1]=-few;o[2]=-pick;} // -infinity: no landing lives (livesOf)
static void livesOf(double*w){double low=-again;for(int i=0;i<7;i++)if(w[i]>-INFINITY)low=fmin(low,w[i]);for(int i=0;i<7;i++)if(w[i]==-INFINITY)w[i]=low;}
static Purse plain;static RacePurse tab;static double per=1;
static double byPlain(const double*w,double S,double level,double*x){double y[7];for(int i=0;i<7;i++)y[i]=w[i]/per;return purseDeal(&plain,y,S,level,x);}
static double byTab(const double*w,double S,double level,double*x){return racePurseDeal(&tab,w,S,level,x);}
typedef struct{Board b;int out;double left,x[7],w[7];}Past;static Past*past;static long pasts,room_;
static double(*dealt)(const double*w,double S,double level,double*x);static void replay(int g,int to,int kinds,int k,double level,double add,double start){
 long bad=0;double left=start,far[4]={0},part=0;int go=to;
 for(long n=0;n<pasts;n++){Past*a=past+n;if(n)go=past[n-1].out?to:go-(a->b.tetrises>0);double o[3],w[7],x[7],m;for(int i=0;i<7;i++){worthsOf(&a->b,i,go,kinds,o);w[i]=o[k];}livesOf(w);
  left+=add;m=dealt(w,left,level,x);bad+=left!=a->left||memcmp(w,a->w,sizeof w)||memcmp(x,a->x,sizeof x);if(getenv("TIES")){printf("%d,%d,%g",g,go,level);for(char*e=getenv("TIES");;e++){double E=strtod(e,&e),p[2][7],y[7],v[7],d=0;for(int j=0;j<2;j++){nudge=j?E:-E;for(int i=0;i<7;i++)worthsOf(&a->b,i,go,2,o),v[i]=o[1];livesOf(v);dealt(v,left,level,y);purseOdds(y,p[j]);}nudge=0;for(int q=0;q<7;q++)d=fmax(d,fabs(p[0][q]-p[1][q]));printf(",%.4f",d);if(!*e)break;}puts("");}
  if(getenv("EXAMPLES")&&n%atoi(getenv("EXAMPLES"))==3){for(int y=0;y<20;y++)printf("%03x",a->b.rows[y]);printf(",%d,%g,%.17g",go,level,left);for(int i=0;i<7;i++)printf(",%.17g",w[i]/per);for(int i=0;i<7;i++)printf(",%.17g",x[i]);printf(",%.17g,",m);for(int i=0;i<7;i++){int L=limit;limit=0;worthsOf(&a->b,i,go,2,o);limit=L;putchar(o[1]==-INFINITY?'1':'0');}puts("");}
  left-=m;
  if(n>=pasts/2){double y[7],p[7],q[7],d=0;part+=add;part-=dealt(w,part,level,y);purseOdds(x,p);purseOdds(y,q);for(int i=0;i<7;i++)d=fmax(d,fabs(p[i]-q[i]));long since=n-pasts/2;for(int j=0;j<4;j++)if(since>=(int[]){0,10,100,1000}[j])far[j]=fmax(far[j],d);}}
 fprintf(stderr,"race %d: %ld deals gone over, %ld differ; from nothing half-way: %.2g %.2g %.2g %.2g\n",g,pasts,bad,far[0],far[1],far[2],far[3]);}
static uint64_t dice;static double dieRoll(void){return(mix64(dice+=0x9e3779b97f4a7c15ull)>>11)*0x1p-53;}
static double slip,loose;
static void lands(const Board*b,int piece,int go,Board*o){
 if(!(slip>0&&dieRoll()<slip)&&!(loose>0)){best(b,piece,go,0,o);return;}
 Board c[MAXC],x=*b;x.score=x.linesCleared=x.tetrises=x.finished=0;x.horizon=100;int n=choices(&x,piece,c);if(!n){*o=*b;o->finished=1;o->tetrises=0;return;}if(!(loose>0)){*o=c[(int)(dieRoll()*n)];return;}
 double v[MAXC],low=INFINITY,sum=0;float y;for(int i=0;i<n;i++){int k=go-(c[i].tetrises>0);v[i]=c[i].finished?again:k?needs(c+i,k,&y):0;low=fmin(low,v[i]);}for(int i=0;i<n;i++)sum+=v[i]=exp((low-v[i])/loose);
 double u=dieRoll()*sum;int k=0;for(;k<n-1&&(u-=v[k])>=0;k++);*o=c[k];}
int main(int argc,char**argv){
 assert(argc==4);initTables();initBasis();char t[900];snprintf(t,sizeof t,"%s:%s",getenv("MODEL"),getenv("RULE"));player(t);assert(racer);both=safe=1;ahead=getenv("LOOK")?atoi(getenv("LOOK")):3;if(getenv("LIMIT"))limit=atoi(getenv("LIMIT"));if(getenv("SIDES"))sides=atof(getenv("SIDES"));extra=150;emptyWorth();
 FILE*f=fopen(getenv("HONEST"),"rb");assert(f&&fread(also,8,74,f)==74);fclose(f);nesOpen(getenv("NES"));if(getenv("GOAL"))goal=atoi(getenv("GOAL"));
 const char*kind=getenv("WORTH")?getenv("WORTH"):"nes";int k=!strcmp(kind,"nes")?0:!strcmp(kind,"least")?1:2,any=getenv("ANY")!=0;double pull=getenv("PULL")?atof(getenv("PULL")):0,level=getenv("LEVEL")?atof(getenv("LEVEL")):0,add=.0425*.0425*level*level,start=getenv("START")?atof(getenv("START"))*add:0;
 int by=0;if(getenv("PLAIN"))purseRead(&plain,getenv("PLAIN")),by=1;if(getenv("TABLE"))racePurseRead(&tab,getenv("TABLE")),by=2;
 if(getenv("PER"))per=atof(getenv("PER"));dealt=by==1?byPlain:byTab;slip=getenv("SLIP")?atof(getenv("SLIP")):0;loose=getenv("LOOSE")?atof(getenv("LOOSE")):0;
 FILE*keep=getenv("KEEP")?fopen(getenv("KEEP"),"wb"):0;int kinds=keep?3:k?2:1;long pieces=atol(argv[3]);
 for(int g=atoi(argv[1]),e=g+atoi(argv[2]);g<e;g++){
  int to=any?1+g%10:goal,go=to,outs=0;long n=0;LongPieces r={mix64(g+0x51d3ull)};Board b={0};dice=mix64(g*7919ull+17);silent=0;double spent=0,most=0,over=-1e9,left=start;{float y;Board z={0};again=needs(&z,to,&y);}
  while(n<pieces&&go){
   double w[3][7],o[3],x[7],p[7],m=0,mean=0;for(int i=0;i<7;i++){worthsOf(&b,i,go,kinds,o);for(int j=0;j<3;j++)w[j][i]=o[j];}livesOf(w[1]);
   left+=add;double had=left;
   if(by)m=dealt(w[k],left,level,x);
   else{for(int i=0;i<7;i++)mean+=w[k][i]/7;for(int i=0;i<7;i++)x[i]=pull*(w[k][i]-mean),m+=x[i]*x[i]/7;}
   purseOdds(x,p);left-=m;spent+=m;most=fmax(most,m);over=fmax(over,-left);silent+=m<1e-12;
   if(getenv("REPLAY")){if(!n)pasts=0;if(pasts==room_)past=realloc(past,(room_=2*room_+1024)*sizeof*past);Past*a=past+pasts++;a->b=b;a->out=0;a->left=had;memcpy(a->x,x,sizeof x);memcpy(a->w,w[k],sizeof a->w);}
   uint64_t z=mix64(r.state+=0x9e3779b97f4a7c15ull);double u=(z>>11)*0x1p-53;int q=0;for(;q<6&&(u-=p[q])>=0;q++);
   Board a;lands(&b,q,go,&a);n++;int out=a.finished;if(getenv("REPLAY"))past[pasts-1].out=out;if(out){outs++;go=to;a=(Board){0};}else if(a.tetrises)go--;b=a;
   if(keep){int32_t h[2]={g,n-1};float y[2]={had,m};int32_t q4=q;float v[22];for(int c=0;c<3;c++)for(int i=0;i<7;i++)v[7*c+i]=w[c][i];v[21]=out?1:go?0:2;fwrite(h,4,2,keep);fwrite(y,4,2,keep);fwrite(&q4,4,1,keep);fwrite(v,4,22,keep);}
  }
  if(getenv("REPLAY"))replay(g,to,kinds,k,level,add,start);
  if(!getenv("EXAMPLES")&&!getenv("TIES"))printf("%d,%ld,%d,%d,%d,%.6f,%.6f,%.3g,%.6f\n",g,n,go,outs,silent,spent,most,over,left);fflush(stdout);
 }
 if(keep)fclose(keep);return 0;
}
