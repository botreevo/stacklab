/* One network for a race to ten Tetrises that knows how much luck there is: what a board is worth with so many Tetrises to go, at a level of luck, with so many coins saved.
   The dealer needs nothing else: it takes the piece that is worth the most to the player (the least, below 0) with the coins that are left once it's paid for. So network and dealer learn together.
   PLAN.md, "One network that knows the luck".

   luckaware train SEED UPDATES     self-play from random weights, one thread, in the folder it's started in. Rerun to carry on. law-SEED-UPDATE.bin every KEEP (5,000) updates and at the end:
                                    the average over about the last 1,000. log-SEED.csv: update, seconds, error, then for clean play at no luck, levels 1 to 5, 6 to 20, -1 to -5 and -6 to -20
                                    the pieces a Tetris takes and the top-outs, then the pieces an empty board is said to need (see `pieces`) at levels 0, 2, 5, 10, 20, -2, -5, -10, -20
   Built with -shared -DLIBRARY it's what src/luckawarerace.c plays and deals by: the functions at the end.

   The rule of the coins. All seven run a fair race, each at a random distance, -ln of an even number. Each level of luck brings a coin with every piece, unspent ones are kept. A coin makes a piece
   Coin (1.006) times as fast. The dealer pays the fewest coins that make a piece the nearest, only when that changes the piece and never more than there are. Below level 0 the coins are spent against the player.

   V is minus what's to come, in units of q pieces: each piece counts LOOK times as much as the one before (1 - 1/500 at the end, so it stays finite where bad luck never lets a race end).
   A top-out starts the race over, coins kept, and costs as much as 150 pieces besides, or it would pay to start over rather than to clear a bad board.
   FIXED=1 in the build, with INPUTS=64, CACHES=2 and TWOCLOCKS=340: today's network plays, and knows nothing of luck. What's learned is only how its games come out, for the dealer. MODEL and RULE in the
   environment are that player (totens.c), its best landing at once as a search would cost ten times as much here. The dealer's network begins as the player's own weights, its base included, with 0 for
   all it's told about luck. It looks FAR ahead from the start, needs no bonus and learns at RATE_ (.001). A board is asked about as it lies.
   ONTOP=1 in the build, with FIXED: what today's network says of a board stays as it is, and only what luck and coins change about it is learned, on top of it. It begins as nothing.
   WIDE=3 in the environment: that player judges its 3 best landings a piece further, as the app does. Ten times slower, so for a last stretch from a network that's already trained.
   FOREVER=1: Endless. With FIXED today's Endless network plays (MODEL, and PRICE in points), without it the network itself. V is the Tetrises to come, 1.2 each, a top-out ending the game. Nothing is to go: that input stays at ten.
   Round two, in the environment: WEIGH=p: an error counts by the usual size of its level's errors to the power -p, so that bad luck, where all is less certain, doesn't drown out the rest. SIDE=1 or -1:
   only levels from 0 up, or down. FALL=1: the learning rate falls to a fiftieth over the last quarter. PILES=0: no coins saved to begin with. SCRATCH=1, with FIXED: from random weights and not from the player's. DEEP=1, for the library: the dealer looks a piece further.
   PLAIN=1: no luck at all, every race at level 0 without coins. That's the ordinary twin of the network that knows the luck, and a recipe for the race to ten from random weights.
   Parts of that recipe to leave out: BONUS=0 the early bonus, NEARSIGHT=0 looks all the way ahead from the start, MESS=0 no random landings, REUSE=0 no practice from boards met before,
   FALLS=n a top-out costs n pieces besides the race that starts over (150), SHORTER=0 practice always with all ten to go.
   Build: -DCAP=99 -DINPUTS=48 -DTETRIS_ONLY=1 -DSURVIVAL=0 -DWIDTH=16 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1 -DDECAY=0 -DBANDROWS=5 -DROLL=0 -DSLIDING=0 */
#ifndef FIXED
#define FIXED 0
#endif
#ifndef FOREVER
#define FOREVER 0
#endif
#ifndef BLIND // 1: practises at every level of luck like the others but is never told the level or the coins. It still deals, by what it can tell, so it doesn't know what a coin is worth
#define BLIND 0
#endif
#if !defined DRAWN || defined LIBRARY // 1: in training the next deal at level 0 is the mean over Draws deals too, as at the other levels, and not over the seven pieces. Play isn't changed
#undef DRAWN
#define DRAWN 0
#endif
#ifndef FALL_COST // what a top-out costs in the race besides starting over, in pieces. FALLS in the environment goes before it, but only this one is also known to a library
#define FALL_COST 150
#endif
#ifndef POOL // 1: in training others deal, each practice race by one of them drawn at random. See `against`
#define POOL 0
#endif
#ifndef ONTOP
#define ONTOP 0
#endif
_Static_assert(!ONTOP||FIXED&&!FOREVER,"ONTOP is for the race's dealer");
#include "zen.c"
enum {Goal=10,Grid=7,Draws=32,Pool=1<<16,OutOfReach=6000,PileMost=12000,Apart=Goal+1}; // spots: Apart x (place on the grid) + to go, and the last row is for anything else
#ifndef FAR // pieces it looks ahead: each counts 1 - 1/FAR as much as the one before
#define FAR 500.
#endif
#define LOST (FOREVER&&!FIXED?-7.2f:0) // Endless: what a top-out costs a network that plays itself, besides ending the game. Six Tetrises, about what 150 pieces bring, as in the race. Without it it never learned to stay alive, and so never met a Tetris
enum {Own=FIXED?16:0};
_Static_assert(CAP==99&&INPUTS==48+Own,"see the build line");
static const double Coin=1.006;static const float q=12.9f,share_[Grid]={0,.03f,.1f,.25f,.5f,.75f,1};
static float keepOn=1-1/(float)FAR,fall_; // fall_: a top-out besides the race that starts over
static double part(const char *n,double usual){return getenv(n)?atof(getenv(n)):usual;} // a part of the recipe, or what's there without it
static void lookTo(double away){keepOn=1-away;static double falls=-1;if(falls<0)falls=part("FALLS",FALL_COST);fall_=(1-pow(keepOn,falls))/away/q;}
#if FIXED
static int told[Goal+1];static float base[Goal+1];static Net player;static Table playerTable;
static int wide;static float risky,lostAll; // risky: a life's price, in thousands of points. lostAll: what a top-out is worth to the player
static float playerSays(const Board *b,int k);
static void openPlayer(void){
 FILE *f;
#if !FOREVER
 f=fopen(getenv("RULE"),"r");float each;assert(f&&fscanf(f,"%f",&each)==1&&fabsf(each-q)<.01);for(int k=1;k<=Goal;k++)assert(fscanf(f,"%d %f",told+k,base+k)==2);fclose(f);
#endif
 f=fopen(getenv("MODEL"),"rb");long head=offsetof(Net,dense)+sizeof player.dense[0]*(Spatial+16),gap=sizeof player.dense[0]*(INPUTS-16);assert(f&&fread(&player,head,1,f)==1&&fread((char*)&player+head+gap,sizeof player-head-gap,1,f)==1&&fgetc(f)==EOF);fclose(f);
 otherClock[1]=1;for(int k=1;k<=Goal;k++){memset(otherBasis[k],0,sizeof otherBasis[0]);if(FOREVER)clockAt(1,1,otherBasis[k]);else clockAt(told[k],TWOCLOCKS,otherBasis[k]);}
 cacheAt=1;build(&player,&playerTable);tabulate(&player,&playerTable);if(getenv("WIDE"))wide=atoi(getenv("WIDE"));if(FOREVER)risky=atof(getenv("PRICE"))/1000,lostAll=-risky;else{Board none={0};lostAll=playerSays(&none,Goal)-150/q;}cacheAt=0;
}
static float playerOnce(const Board *b,int k){Cache c;Board x=*b;x.horizon=k;float y=cached(&x,&player,&c);return FOREVER?y-risky*expf(fminf(0,logit(&player,&c))):y-base[k];}
static float playerSays(const Board *b,int k){if(FOREVER)return playerOnce(b,k);Board m=flipped(*b);return fmaxf(playerOnce(b,k),playerOnce(&m,k));}
static float playerWorth(const Board *a,int k){int to=FOREVER?k:k-(a->tetrises>0);return a->finished?lostAll:(to?playerSays(a,to):0)+(FOREVER&&a->tetrises?1.2f:0);}
static int landed(const Board *b,int piece,Board *a);
static float playerBest(const Board *b,int piece,int k){Board a[MAXC];int n=landed(b,piece,a);float top=n?-INFINITY:lostAll;for(int i=0;i<n;i++)top=fmaxf(top,playerWorth(a+i,k));return top;}
// Where it puts the piece: never to a top-out if another landing lives. -1 if none does
static int playerMove(const Board *a,int n,int k){
 float u[MAXC];int pick=-1;for(int i=0;i<n;i++){u[i]=a[i].finished?-INFINITY:k==1&&a[i].tetrises&&!FOREVER?1e9:playerWorth(a+i,k);if(u[i]>-INFINITY&&(pick<0||u[i]>u[pick]))pick=i;}
 if(pick<0||!wide||u[pick]==1e9f)return pick;
 float top=-INFINITY;int first=pick;for(int c=0;c<wide;c++){int i=-1;for(int j=0;j<n;j++)if(u[j]>-INFINITY&&(i<0||u[j]>u[i]))i=j;if(i<0)break;u[i]=-INFINITY;
  float v=0;int to=FOREVER?k:k-(a[i].tetrises>0);for(int p=0;p<7;p++)v+=playerBest(a+i,p,to)/7;v=FOREVER?.99f*v+(a[i].tetrises?1.2f:0):v-1/q;if(v>top)top=v,first=i;}
 return first;
}
#define BASE(k) (FOREVER||ONTOP?0:base[k])
#if ONTOP // what today's network says of a board by itself, both ways round. What's learned comes on top. The same board is asked about with several amounts of coins, so the last answers are kept
static float under(const Board *b,int k){
 static struct {uint16_t rows[20];int k;float y;} kept[8];static int at;for(int i=0;i<8;i++)if(kept[i].k==k&&!memcmp(kept[i].rows,b->rows,40))return kept[i].y;
 Board x=*b;x.finished=0;int was=cacheAt;cacheAt=1;float y=playerSays(&x,k);cacheAt=was;at=(at+1)%8;memcpy(kept[at].rows,b->rows,40);kept[at].k=k;return kept[at].y=y;
}
#endif
#else
#define BASE(k) 0
#endif
#if !ONTOP
#define under(b,k) 0
#endif
static int toGo[CAP+1]; // what each spot is for
// ---- what the network is told ----
static void tell(int spot,int k,double level,int coins){
 static __thread double was=1e9;static __thread float at[12];float *x=basis[spot];memset(x,0,sizeof basis[0]);
#if FIXED
 memcpy(x,otherBasis[k],16*sizeof *x);x+=Own;
#endif

 if(level!=was){was=level;double a=asinh(level/2)/asinh(10);at[0]=a;at[1]=level/20;at[2]=fabs(level)/20;for(int j=0;j<9;j++){double d=(a-(j-4)/4.)*4;at[3+j]=exp(-.5*d*d);}}
 memcpy(x,at,sizeof at);double s=log1p(coins/8.)/log1p(1500),g=level<0?-s:s;
 x[12]=g;x[13]=s;for(int j=0;j<11;j++){float d=(g-(j-5)/5.)*5;x[14+j]=expf(-.5f*d*d);}
 if(BLIND)memset(x,0,24*sizeof *x),x[36]=x[37]=x[38]=x[39]=0;
 x[24+k]=1;x[35]=k/10.f;if(!BLIND)x[36]=s*k/10,x[37]=at[0]*k/10,x[38]=g*k/10,x[39]=at[1]*s;x[47]=1;clockKnown[0][spot]=0;toGo[spot]=k; // x[25] to x[34]: to go
}
static float bonus; // what a Tetris is worth besides, early in training only: see main
static float says(const Board *b,int spot){Cache c;Board x=*b;x.finished=0;x.horizon=spot;float y=cached(&x,&s.target,&c)-BASE(toGo[spot])+under(b,toGo[spot]);return bonus?y:fminf(0,y);}
static int both;
static float heard(const Board *b,int spot){float y=says(b,spot);if(both){Board m=flipped(*b);y=fmaxf(y,says(&m,spot));}return y;}
// ---- the deal ----
typedef struct {int least[7];} Prices;
static Prices pool[Pool];
static Prices pricesOf(const double *far){
 int near=0;for(int p=1;p<7;p++)if(far[p]<far[near])near=p;Prices out;static double log_;if(!log_)log_=log(Coin);
 for(int p=0;p<7;p++){double k=p==near?0:ceil(log(far[p]/far[near])/log_-1e-9);out.least[p]=k>OutOfReach?OutOfReach:(int)k;if(p!=near&&!out.least[p])out.least[p]=1;}return out;
}
static void fillPool(void){Pieces r={12345};for(int i=0;i<Pool;i++){double d[7];for(int p=0;p<7;p++)d[p]=-log(uniform(&r)+1e-12);pool[i]=pricesOf(d);}}
typedef struct {int grid,coins[Grid];float q[7][Grid],dead[Grid];Board to[7];} Worths; // each piece's best landing with all coins kept, and what it's worth with fewer
static int landed(const Board *b,int piece,Board *a){Board x=*b;x.score=x.linesCleared=x.tetrises=x.finished=0;x.horizon=100;return choices(&x,piece,a);}
static const Board empty;
// Ready for boards with k to go, and for k - 1, and for an empty one with all to go
static void ready_(Worths *w,int k,double level,int have){
 w->grid=0;if(level==0)w->coins[w->grid++]=0;else for(int i=0;i<Grid;i++){int c=(int)(have*share_[i]+.5f);if(!w->grid||c>w->coins[w->grid-1])w->coins[w->grid++]=c;}
 for(int i=0;i<w->grid;i++){int c=w->coins[i];tell(Apart*i+k,k,level,c);if(k>1&&!FOREVER)tell(Apart*i+k-1,k-1,level,c);if(k<Goal)tell(Apart*i+Goal,Goal,level,c);w->dead[i]=FOREVER?LOST:heard(&empty,Apart*i+Goal)-fall_;}
}
static int left_(const Board *a,int k){return FOREVER?k:k-(a->tetrises>0);} // to go after a landing
static float worthOf(const Worths *w,const Board *a,int k,int i){int to=left_(a,k);return a->finished?w->dead[i]:(to?heard(a,Apart*i+to):0)+(a->tetrises?bonus:0);}
static void worths(const Board *b,int k,double level,int have,Worths *w){
 ready_(w,k,level,have);int all=w->grid-1;
 for(int p=0;p<7;p++){
  Board a[MAXC];int n=landed(b,p,a);float top=-INFINITY;int at=-1;
#if FIXED
  cacheAt=1;at=playerMove(a,n,k);cacheAt=0;(void)top;
#else
  for(int i=0;i<n;i++)if(!a[i].finished){float u=worthOf(w,a+i,k,all);if(u>top)top=u,at=i;}
#endif
  if(at<0){w->to[p]=*b;w->to[p].tetrises=0;w->to[p].finished=1;}else w->to[p]=a[at];
  for(int i=0;i<=all;i++)w->q[p][i]=worthOf(w,w->to+p,k,i);
 }
}
static float at_(const Worths *w,const float *line,int coins){int i=0;if(w->grid==1)return line[0];while(i<w->grid-2&&coins>w->coins[i+1])i++;return line[i]+(line[i+1]-line[i])*(coins-w->coins[i])/(float)(w->coins[i+1]-w->coins[i]);}
// Which piece the dealer takes. have: with this piece's own coins. Of two worth the same the cheaper one
static int dealt(const Worths *w,const Prices *c,int have,int way,float *worth){
 int pick=-1;float best=-INFINITY;
 for(int p=0;p<7;p++){int pay=c->least[p];if(pay>have||pay>=OutOfReach)continue;float u=way*at_(w,w->q[p],have-pay);if(u>best+1e-6f||(u>best-1e-6f&&pay<c->least[pick]))best=u,pick=p;}
 *worth=way*best;return pick;
}
static int coinsAt(double level){return (int)floor(fabs(level));}
// What the board is worth before its piece is dealt, by what comes next: the mean over Draws deals
static float ahead_(const Board *b,int k,double level,int saved,Worths *w,unsigned from){
 int have=saved+coinsAt(level);worths(b,k,level,have,w);float sum=0;
 if(level==0&&!DRAWN)for(int p=0;p<7;p++)sum+=w->q[p][0]/7;else for(int i=0;i<Draws;i++){float u;dealt(w,pool+(from+i)%Pool,have,level<0?-1:1,&u);sum+=u/Draws;}
 return (FOREVER?0:-1/q)+keepOn*sum;
}
#if POOL && !defined LIBRARY
#include <dlfcn.h>
#include <unistd.h>
// The dealers: DEALERS=LIBRARY:NETWORK,... in the environment, each library a copy of this file built as that network was, under a name of its own. They deal by what they believe, and the learner values what comes.
// It isn't told who deals. At level 0 nobody does
typedef void (*Deals)(const uint16_t*,int,double,int,const int*,int,int*);
static Deals deals[32];static int dealers,dealerOf[Streams];
/* A cohort that learns together: COHORT=SEED,... in the environment, its members side by side, each its own program in a folder of its own, and COHORT_LIBRARY=x for x0.so, x1.so ... , a copy of this file's library for
   each. Every practice race of a member is dealt by another one drawn at random, never by itself. Every Fresh updates all leave a copy of the network they play by in ../mates and take the others'. They wait for each other
   there, so a run is the same each time and can be stopped and carried on */
enum {Fresh_=500,Back_=6000};
static unsigned mate[32];static int mates,mateMe=-1;static void (*mateLoad[32])(const char*);
static void mateName(char *x,unsigned seed,int up){sprintf(x,"../mates/mate-%u-%d.bin",seed,up);}
static void meet(int up,int began){
 if(!mates||(up%Fresh_&&!began))return;
 char x[90],y[100];if(up%Fresh_==0){mateName(x,mate[mateMe],up);sprintf(y,"%s.part",x);FILE *f=fopen(y,"wb");assert(f&&fwrite(&s.target,sizeof(Net),1,f)==1&&!fclose(f)&&!rename(y,x));if(up>=Back_){mateName(x,mate[mateMe],up-Back_);remove(x);}}
 up-=up%Fresh_;int d=0;for(int i=0;i<mates;i++)if(i!=mateMe){mateName(x,mate[i],up);FILE *f;while(!(f=fopen(x,"rb")))usleep(5000);fclose(f);mateLoad[d++](x);}
}
static void openCohort(unsigned seed){
 char *all=strdup(getenv("COHORT"));for(char *x=strtok(all,",");x;x=strtok(0,",")){assert(mates<32);mate[mates]=strtoul(x,0,10);if(mate[mates]==seed)mateMe=mates;mates++;}assert(mateMe>=0&&mates>1);
 for(;dealers<mates-1;dealers++){char x[900];snprintf(x,sizeof x,"%s%d.so",getenv("COHORT_LIBRARY"),dealers);void *h=dlopen(x,RTLD_NOW|RTLD_LOCAL);if(!h)fprintf(stderr,"%s\n",dlerror());assert(h);
  ((void(*)(const char*,int))dlsym(h,"lawOpen"))("",0);deals[dealers]=(Deals)dlsym(h,"lawDeals");mateLoad[dealers]=(void(*)(const char*))dlsym(h,"lawLoad");assert(deals[dealers]&&mateLoad[dealers]);}
}
static void openDealers(void){
 char *all=strdup(getenv("DEALERS"));for(char *x=strtok(all,",");x;x=strtok(0,",")){char *law=strchr(x,':');assert(law&&dealers<32);*law++=0;void *h=dlopen(x,RTLD_NOW|RTLD_LOCAL);if(!h)fprintf(stderr,"%s\n",dlerror());assert(h);
  ((void(*)(const char*,int))dlsym(h,"lawOpen"))(law,0);deals[dealers]=(Deals)dlsym(h,"lawDeals");assert(deals[dealers]);for(int i=0;i<dealers;i++)assert(deals[i]!=deals[dealers]);dealers++;}
 assert(dealers);
}
static float against(const Board *b,int k,double level,int saved,Worths *w,unsigned from,int d){
 if(level==0)return ahead_(b,k,level,saved,w,from);
 int have=saved+coinsAt(level),pick[Draws];worths(b,k,level,have,w);Prices c[Draws];for(int i=0;i<Draws;i++)c[i]=pool[(from+i)%Pool];
 deals[d](b->rows,k,level,have,c[0].least,Draws,pick);float sum=0;for(int i=0;i<Draws;i++)sum+=at_(w,w->q[pick[i]],have-c[i].least[pick[i]])/Draws;
 return (FOREVER?0:-1/q)+keepOn*sum;
}
#endif
#ifndef LIBRARY
// ---- training ----
typedef struct {Board b;int k,saved,age,spell;double level;} Game;
typedef struct {Board b;float y,v,level;int k,saved,then;} Seen;
enum {Bank=4096,Long=400,Kinds=5};
static double usual[41],weigh; // the mean square of each level's errors, lately, and WEIGH
static float counts(double level){if(!weigh)return 1;double a=0,w=0;int l=(int)level+20;for(int i=0;i<41;i++){double z=exp(-.5*(i-l)*(i-l)/2.25);a+=z*log(usual[i]);w+=z;}return fmin(20,pow(exp(a/w)/.01,-weigh/2));}
static struct {int up,at;double seconds;Game on[Streams];Board bank[Bank];long banked;Pieces dice;double pieces[Kinds],made[Kinds],outs[Kinds],miss;int most;float mean[sizeof(Net)/4];double weight;} t;
static int kindOf(double l){return l==0?0:l>0?l<=5?1:2:l>=-5?3:4;}
static int clean(int j){return j%2==0;} // no random landings, and always from an empty board with ten to go: for the log
static void begin(Game *g,int j){ // a new race, by chance from a board met before
#if POOL
 dealerOf[j]=(int)(uniform(&t.dice)*dealers);
#endif
 double u=uniform(&t.dice);static int side=9;if(side==9)side=getenv("SIDE")?atoi(getenv("SIDE")):0;g->level=0;g->age=g->spell=g->saved=0;
 if(u>.15){double sum=0;for(int l=1;l<=20;l++)sum+=1./(l+4);double r=uniform(&t.dice)*sum;int l=1;for(;l<20&&(r-=1./(l+4))>0;l++);g->level=uniform(&t.dice)<.5?-l:l;if(side)g->level=side*l;}
 static int plain=-1;if(plain<0)plain=getenv("PLAIN")!=0;if(plain)g->level=0;
 if(clean(j)){g->b=empty;g->k=Goal;return;}
 int c=coinsAt(g->level);u=uniform(&t.dice);if(c&&u>.6&&part("PILES",1))g->saved=u<.9?(int)(c*40*uniform(&t.dice)):(int)exp(log(PileMost)*uniform(&t.dice));
 g->k=uniform(&t.dice)<.3||FOREVER||!part("SHORTER",1)?Goal:1+(int)(uniform(&t.dice)*Goal);g->b=empty;
 if(t.banked&&part("REUSE",1)&&uniform(&t.dice)<.6){g->b=t.bank[(int)(uniform(&t.dice)*(t.banked<Bank?t.banked:Bank))];if(uniform(&t.dice)<.5)g->b=flipped(g->b);}
}
static void writeMean(unsigned seed){char n[100];sprintf(n,"law-%u-%d.part",seed,t.up);FILE *f=fopen(n,"wb");assert(f&&fwrite(t.mean,sizeof t.mean,1,f)==1&&!fclose(f));char to[100];sprintf(to,"law-%u-%d.bin",seed,t.up);assert(!rename(n,to));}
static void state(unsigned seed,int in){
 char n[100],p[110];sprintf(n,"resume-%u.bin",seed);sprintf(p,"%s.part",n);FILE *f=fopen(in?n:p,in?"rb":"wb");if(!f){assert(in);return;}
 struct {void *at;size_t size;} all[]={{&t,sizeof t},{&s,sizeof s},{&shuffle,sizeof shuffle},{stream,sizeof stream},{usual,sizeof usual}};for(int i=0;i<5;i++)assert((in?fread(all[i].at,all[i].size,1,f):fwrite(all[i].at,all[i].size,1,f))==1||(in&&i==4)); /* the last is missing in files from before round two */
#if POOL
 assert((in?fread(dealerOf,sizeof dealerOf,1,f):fwrite(dealerOf,sizeof dealerOf,1,f))==1);
#endif
 fclose(f);if(!in)assert(!rename(p,n));
}
static double pieces(double level,int k,int saved){tell(Apart*Grid+k,k,level,saved);return -q*says(&empty,Apart*Grid+k);}
static void sgd(Seen *got){
 for(int e=0;e<EPOCHS;e++){
  for(int i=0;i<N;i++){int k=i+(int)(uniform(&shuffle)*(N-i));Seen x=got[i];got[i]=got[k];got[k]=x;}
  for(int i=0;i<N;i+=MINI){static Table dt;static Net g;memset(&dt,0,sizeof dt);memset(&g,0,sizeof g);
   for(int j=i;j<i+MINI;j++){Cache c;Board b=got[j].b;b.horizon=Apart*Grid;tell(b.horizon,got[j].k,got[j].level,got[j].saved);float d=forward(&b,&s.net,&online,&c)-BASE(got[j].k)+under(&got[j].b,got[j].k)-got[j].y;t.miss+=d*d;if(weigh){double *z=usual+(int)got[j].level+20;*z+=.0005*(d*d+1e-5-*z);}d=d>2?2:d<-2?-2:d;d*=counts(got[j].level);back(&c,d,0,&g,&dt,&b);}
   kernelGradient(&g,&dt);update(&g);}}
}
int main(int argc,char **v){
 assert(argc==4&&!strcmp(v[1],"train"));const int mess=part("MESS",1);const double least=part("BONUS",1),sight=part("NEARSIGHT",1);double when[3]={1000,12000,20000};if(getenv("WHEN"))assert(sscanf(getenv("WHEN"),"%lf,%lf,%lf",when,when+1,when+2)==3);unsigned seed=atoi(v[2]);int updates=atoi(v[3]),every=getenv("KEEP")?atoi(getenv("KEEP")):5000;init(seed);fillPool();
#if FIXED
 openPlayer();if(!getenv("SCRATCH"))s.net=s.target=player;if(ONTOP)memset(s.net.out,0,sizeof s.net.out),s.target=s.net;memset(&s.m,0,sizeof s.m);memset(&s.v,0,sizeof s.v);learningRate=getenv("RATE_")?atof(getenv("RATE_")):.001f;if(!getenv("WHEN")){when[0]=FOREVER?0:-2;when[1]=FOREVER?5000:-1;when[2]=FOREVER?5001:0;}
#endif

#if POOL
 if(getenv("COHORT"))openCohort(seed);else openDealers();
#endif
 t.dice.state=seed^0x1b2f77u;for(int j=0;j<Streams;j++)begin(t.on+j,j);if(getenv("WEIGH"))weigh=atof(getenv("WEIGH"));for(int i=0;i<41;i++)usual[i]=.01;const float full=learningRate;state(seed,1);build(&s.net,&online);build(&s.target,&slow);
char name[60];sprintf(name,"log-%u.csv",seed);FILE *out=fopen(name,"a");double t0=now()-t.seconds,saved=now();static Seen got[N];
#if POOL
 meet(t.up,1);int met=t.up;
#endif
 while(t.up<updates){
#if POOL
  if(t.up!=met)meet(t.up,0);
#endif
  // 100 pieces ahead at first, FAR from update 12,000 on. Till then a Tetris is worth q pieces more, and that falls to nothing by 20,000: with ten to go and none ever made, one more looks worth nothing,
  // and without that bonus it never learned to make them. Taken away while it looked only 50 ahead, it forgot them again. WHEN=a,b,c: other updates for the start, the end of the first and of the second
  t.up++;double ramp=fmin(1,fmax(0,(t.up-when[0])/(when[1]-when[0])));lookTo(exp(log(.01)+ramp*(log(1/FAR)-log(.01))));bonus=least*fmin(1,fmax(0,(when[2]-t.up)/(when[2]-when[1])));if(!sight)lookTo(1/FAR);
  if(getenv("FALL"))learningRate=full*(t.up<updates*.75?1:.02+.98*(updates-t.up)/(updates*.25));
  if(FOREVER)bonus=1.2f;
  int last[Streams];memset(last,-1,sizeof last);
  for(int n=0;n<N;n++){
   int j=t.at;t.at=(t.at+1)%Streams;Game *g=t.on+j;static Worths w;float u;
#if POOL
#define AHEAD(...) against(__VA_ARGS__,dealerOf[j])
#else
#define AHEAD ahead_
#endif
   got[n]=(Seen){g->b,AHEAD(&g->b,g->k,g->level,g->saved,&w,(unsigned)(uniform(&t.dice)*Pool)),0,g->level,g->k,g->saved,-1};
   tell(Apart*Grid,g->k,g->level,g->saved);got[n].v=says(&g->b,Apart*Grid);if(last[j]>=0)got[last[j]].then=n;last[j]=n;
   int have=g->saved+coinsAt(g->level);double far[7];for(int p=0;p<7;p++)far[p]=-log(uniform(&stream[j])+1e-12);Prices c=pricesOf(far);int p;
#if POOL
   if(g->level!=0)deals[dealerOf[j]](g->b.rows,g->k,g->level,have,c.least,1,&p);else
#endif
   p=dealt(&w,&c,have,g->level<0?-1:1,&u);
   Board a=w.to[p];g->saved=g->level==0?0:have-c.least[p];if(g->saved>PileMost)g->saved=PileMost;if(g->saved>t.most)t.most=g->saved;
   if(!clean(j)){if(!g->spell&&uniform(&t.dice)<.01&&mess)g->spell=1+(int)(6*uniform(&t.dice));
    if(g->spell){g->spell--;Board all[MAXC];int m=landed(&g->b,p,all),live=0;for(int i=0;i<m;i++)if(!all[i].finished)all[live++]=all[i];if(live)a=all[(int)(uniform(&t.dice)*live)];last[j]=-1;}}
   else{int z=kindOf(g->level);t.pieces[z]++;t.made[z]+=a.tetrises>0;t.outs[z]+=a.finished;}
   g->age++;g->k=left_(&a,g->k);int over=a.finished;a.score=a.linesCleared=a.tetrises=a.finished=0;
   if(uniform(&t.dice)<.01&&!over)t.bank[t.banked++%Bank]=a;
   if(over){g->b=empty;g->k=Goal;last[j]=-1;if(FOREVER||!clean(j)||g->age>=Long)begin(g,j);}else{g->b=a;if(!g->k||g->age>=Long){last[j]=-1;begin(g,j);}}
  }
  for(int n=N-1;n>=0;n--){if(got[n].then>=0){Seen *z=got+got[n].then;got[n].y+=keepOn*TRACE*(z->y-z->v);}if(!bonus)got[n].y=fminf(0,got[n].y);}
  sgd(got);ema();t.weight=t.weight?1-.001:0;for(size_t i=0;i<sizeof(Net)/4;i++)t.mean[i]=t.weight*t.mean[i]+(1-t.weight)*((float*)&s.net)[i];if(!t.weight)t.weight=1;
  if(t.up%100==0){fprintf(out,"%d,%.0f,%.4f",t.up,now()-t0,sqrt(t.miss/(100.*N*EPOCHS)));for(int z=0;z<Kinds;z++)fprintf(out,",%.1f,%.0f",t.pieces[z]/fmax(1,t.made[z]),t.outs[z]);
   static const double ls[]={0,2,5,10,20,-2,-5,-10,-20};for(int i=0;i<9;i++)fprintf(out,",%.1f",pieces(ls[i],Goal,0));fprintf(out,",%d\n",t.most);fflush(out);memset(t.pieces,0,sizeof t.pieces);memset(t.made,0,sizeof t.made);memset(t.outs,0,sizeof t.outs);t.miss=0;t.most=0;}
  if(t.up%every==0||t.up==updates)writeMean(seed);
  if(now()-saved>300||t.up==updates){t.seconds=now()-t0;state(seed,0);saved=now();}
 }
}
#else
// ---- for other programs. Boards as 20 rows, the left column the highest bit ----
static Board boardOf(const uint16_t *rows){Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(rows[y]>>(9-x)&1)flip(&b,y,x);return b;}
static int deep;
static int lastK=-1;
// Another network of the same kind in its place
void lawLoad(const char *file){FILE *f=fopen(file,"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);lastK=-1;}
void lawOpen(const char *file,int ways){init(1);fillPool();both=ways;lookTo(1/FAR);
#if FIXED
 openPlayer();both=0;
#endif
 if(FOREVER)bonus=1.2f;
 if(getenv("DEEP"))deep=atoi(getenv("DEEP"));
 if(*file)lawLoad(file);}
// What a board is worth, in pieces, each counted a 500th less than the one before. Less is better
double lawSays(const uint16_t *rows,int k,double level,int saved){Board b=boardOf(rows);tell(Apart*Grid,k,level,saved);return FOREVER?heard(&b,Apart*Grid)/1.2:-q*heard(&b,Apart*Grid);}
// The piece that's dealt by these distances, with the worths worked out for just the coins that would be left
int lawDeal(const uint16_t *rows,int k,double level,int saved,const double *far,int *left){
 Board b=boardOf(rows);static Worths w;int have=saved+coinsAt(level),way=level<0?-1:1,pick=-1;Prices c=pricesOf(far);if(level==0){for(int p=0;p<7;p++)if(!c.least[p])pick=p;*left=0;return pick;}
 worths(&b,k,level,have,&w);float best=-INFINITY;
 for(int p=0;p<7;p++){int pay=c.least[p],to=left_(w.to+p,k);if(pay>have||pay>=OutOfReach)continue;int rest=have-pay;float u=0;static Worths more;
  if(w.to[p].finished){if(!FOREVER){tell(Apart*Grid,Goal,level,rest);u=(deep?ahead_(&empty,Goal,level,rest,&more,0):heard(&empty,Apart*Grid))-fall_;}else u=LOST;}
  else{if(to){tell(Apart*Grid,to,level,rest);u=deep?ahead_(w.to+p,to,level,rest,&more,0):heard(w.to+p,Apart*Grid);}if(w.to[p].tetrises)u+=bonus;}
  u*=way;if(u>best+1e-6f||(u>best-1e-6f&&pay<c.least[pick]))best=u,pick=p;}
 *left=have-c.least[pick];return pick;
}
// For src/luckaware.c with POOL: the pieces it deals for n sets of prices, seven each, with `have` coins in all. What saved coins are worth is read between the amounts of the grid, as in its own training
void lawDeals(const uint16_t *rows,int k,double level,int have,const int *least,int n,int *pick){
 static Worths w;static uint16_t last[20];static int lastHave;static double lastLevel; // the deal itself comes right after the draws for the same board
 if(k!=lastK||have!=lastHave||level!=lastLevel||memcmp(last,rows,40)){Board b=boardOf(rows);worths(&b,k,level,have,&w);lastK=k;lastHave=have;lastLevel=level;memcpy(last,rows,40);}
 for(int i=0;i<n;i++){Prices c;float u;memcpy(c.least,least+7*i,sizeof c.least);pick[i]=dealt(&w,&c,have,level<0?-1:1,&u);}
}
// Where the network puts a piece, `saved` coins left once it was dealt: of its best `wide` landings the one that's best a piece later, or with 0 the best at once. Returns 1 for a Tetris, -1 if none lives
int lawMove(const uint16_t *rows,int piece,int k,double level,int saved,int wide,uint16_t *to){
 Board b=boardOf(rows),a[MAXC];int n=landed(&b,piece,a),pick=-1;float u[MAXC],top=-INFINITY;tell(Apart*Grid,k,level,saved);if(k>1||FOREVER)tell(Apart*Grid+1,FOREVER?k:k-1,level,saved);
 for(int i=0;i<n;i++){int made=a[i].tetrises>0;u[i]=a[i].finished?-INFINITY:FOREVER?heard(a+i,Apart*Grid)+made*1.2f:k==made?0:heard(a+i,Apart*Grid+made);if(u[i]>top)top=u[i],pick=i;}
 if(pick<0)return -1;
 if(wide>1&&(FOREVER||!(k==1&&a[pick].tetrises))){static Worths w;top=-INFINITY;int first=pick;for(int c=0;c<wide;c++){int i=-1;for(int j=0;j<n;j++)if(u[j]>-INFINITY&&(i<0||u[j]>u[i]))i=j;if(i<0)break;u[i]=-INFINITY;float v=ahead_(a+i,left_(a+i,k),level,saved,&w,0)+(FOREVER&&a[i].tetrises?1.2f:0);if(v>top)top=v,first=i;}pick=first;}
 memcpy(to,a[pick].rows,40);return a[pick].tetrises>0;
}
#endif
