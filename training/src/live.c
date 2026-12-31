/* Train a network only to survive, from random weights, and measure how long it lives. Points play no part.

   live train SEED SECONDS [STATE]  writes model-SEED.bin and log-SEED.csv in the working directory, the
                                    network every tenth of the time as model-SEED-SECONDS.bin, and
                                    state-SEED.bin where the learning rate starts to fall. Give a state
                                    to carry on from there, for SECONDS more, in a fresh directory.
   live run SEED UPDATES FALL KEEP [FROM]   the same by update count, and resumable: see runner
                                    With LOSS=mean it fits the mean risk and not the log's: see meanRisk
   live play MODEL SEED PIECES DEATHS   the same output as src/survive.c

   With LAST_BOARDS=file in the environment, play also writes the last KEPT boards before each death.

   The network learns the log of a board's risk: R = the expected discount^(pieces until death). There is
   no clock. The log keeps one in a thousand and one in a billion apart. The target needs no luck, since
   it averages over the next piece q with the best landing for each:
     R(board) = DISCOUNT * mean over q of min over landings of R(landing),   R(dead) = 1
   Good players hardly ever meet danger, so play is broken up by spells of SPOIL random landings at most. */
#include <unistd.h>
#pragma push_macro("main") // a program that includes this one may have renamed it
#undef main
#define main unused_main
#include "zen.c"
#pragma pop_macro("main")
#ifndef DISCOUNT
#define DISCOUNT .99
#endif
#ifndef SPOIL
#define SPOIL 12
#endif
#ifndef SPELL // pieces of good play between random spells, on average
#define SPELL 50
#endif
#ifndef START
#define START 0
#endif
// START=x adds x to the network's output. A new network gives about 0, so every board starts at log risk x.
// From 0, certain death, safety spreads by a factor of DISCOUNT a step, which is slow. From well below
// the truth it is danger that spreads instead, down from boards about to die.
#if SLIDING || SYM || CAP!=1
#error "live.c is for SLIDING=0 and SYM=0. Build with CAP=1, as there is no clock"
#endif
#if DEEP && DELTA!=2
#error "DEEP needs DELTA=2 here"
#endif
// The target network's value of a landing: from the caches with DELTA=2, else by its differences from the base.
static inline float landing(const Base *base,const Board *b,const Net *net,const Table *table){
#if DELTA==2
 if(net==&s.target){Cache c;return cached(b,net,&c);}
#endif
 return nearby(base,b,net,table);
}
static inline void ready(const Board *b,const Net *net,const Table *table,Base *base,Cache *scratch){
#if DELTA==2
 if(net==&s.target)return; // the caches need no base
#endif
 prepare(b,net,table,base,scratch);
}
// Best landing of a piece by log risk. Returns that risk's log: 0 if every landing dies.
static float safest(const Board *b,int piece,const Net *net,const Table *table,const Base *base,Board *out){
 Board c[MAXC];int n=choices(b,piece,c),best=-1;float low=INFINITY;
 for(int i=0;i<n;i++){
  if(c[i].finished)continue;
  c[i].horizon=1;float v=landing(base,c+i,net,table)+START;if(v<low){low=v;best=i;}
 }
 if(best<0){*out=*b;out->finished=1;return 0;}
 *out=c[best];return low<0?low:0;
}
/* A bank of risky boards. With BANK=n in the environment, n of the streams start from boards in the bank, not
   from ordinary play, and go on with ordinary random pieces and no random landings, so the risk they teach is
   the real one. Such a stream goes back to the bank when it dies, when its target falls below BANK_SAFE (-12)
   or after BANK_LIVE (300) pieces. The bank has a shelf for each distance from death, so near and far stay
   equally common. It is kept fresh while the network trains, in one of two ways:
     BANK_FROM=own        from the bank streams' own deaths. BANK_BOARDS names a file to begin with, one
                          "distance,rows" a line, as written by src/doom.c near. BANK_BOARDS=none begins with
                          nothing: the bank streams start on empty boards until their own deaths have filled it.
     BANK_FROM=adversary  from hunts: HUNTS (100) more pieces an update, played from ordinary boards, where
                          HUNT_WORST (.2) of the pieces are the worst of the seven. They are never trained on. */
enum {Shelves=4,Room=2048,Trail=200,Hunters=4};
static const int shelfEnd[Shelves+1]={0,10,25,60,Trail};
typedef struct {uint16_t rows[20];
#if DIAL
 uint16_t dial;
#endif
#if NES
 uint16_t last;
#endif
#if LUCKY
 float saved;
#endif
} Rows;
typedef struct {Rows at[Trail];int age;} Path;
static int bankStreams;
#if DIAL
// BANK_TURNS=1 in the environment gives a board from the bank a fresh setting, not the one it was met at. On a dial that
// goes low, cheap lives die so much more often that the bank would hold little else.
static int bankTurns;
#ifndef DIAL_TURN // pieces a training game spends at one setting, on average, unless it dies first
#define DIAL_TURN 300
#endif
static Pieces dialLuck;
// Every setting alike, except that a share raceShare of the draws takes setting 2+i with chance raceOdds[i] (selfprice.c, RACE_DRAW).
static double raceShare,raceOdds[DIAL];
static int dialDraw(void){
 if(raceShare&&uniform(&dialLuck)<raceShare){double u=uniform(&dialLuck);for(int i=0;i<DIAL;i++)if((u-=raceOdds[i])<0)return 2+i;}
 return 2+(int)(uniform(&dialLuck)*DIAL);
}
#if CLOCKED
// A third of the ordinary streams carry a clock. It runs from CLOCKED down to 1 and starts again on the same board, which
// a race's end never empties. After a death it goes on with another stream's board.
static int onClock(int j){return j>=bankStreams&&j%3==0;}
static int firstSetting(int j){return onClock(j)?DIAL+2+(int)(uniform(&dialLuck)*CLOCKED):dialDraw();}
#else
#define onClock(j) 0
#define firstSetting(j) dialDraw()
#endif
#endif
#if BUDGETS
// A training game keeps one budget for BUDGET_TURN pieces on average, or until it dies. budgetZero is the share with none.
#ifndef BUDGET_TURN
#define BUDGET_TURN 300
#endif
static Pieces budgetLuck;static double budgetZero=1;
static int budgetDraw(void){return uniform(&budgetLuck)<budgetZero?0:2+(int)(uniform(&budgetLuck)*BUDGETS);}
#endif
static struct {Rows board[Shelves][Room];int filled[Shelves];Path path[Streams+Hunters];Board hunter[Hunters];Pieces luck;long hunted;} bank;
static int bankOwn,bankLive=300,hunts=100;static double bankSafe=-12,huntWorst=.2;static long bankDeaths,bankStarts;
static Board unpack(const Rows *r){Board b={0};for(int i=0;i<20;i++)for(int j=0;j<10;j++)if(r->rows[i]>>(9-j)&1)flip(&b,i,j);b.horizon=1;
#if DIAL
 b.horizon=r->dial;
#endif
#if NES
 b.last=r->last;
#endif
#if LUCKY
 b.saved=r->saved;
#endif
 return b;}
static void shelve(const Rows *rows,int distance){
 int k=0;while(k<Shelves-1&&distance>shelfEnd[k+1])k++;
 int at=bank.filled[k]<Room?bank.filled[k]++:(int)(uniform(&bank.luck)*Room);bank.board[k][at]=*rows;
}
static void walk(Path *p,const Board *b){
 Rows *r=p->at+p->age++%Trail;memcpy(r->rows,b->rows,sizeof r->rows);
#if DIAL
 r->dial=b->horizon; // boards stay at the value of life they were met at
#endif
#if NES
 r->last=b->last;
#endif
#if LUCKY
 r->saved=b->saved;
#endif
}
// After a death, keep one board from each shelf's distances that the path reaches back to.
static void bury(Path *p){
 int far=p->age<Trail?p->age:Trail;
 for(int k=0;k<Shelves;k++){
  int lo=shelfEnd[k]+1,hi=shelfEnd[k+1]<far?shelfEnd[k+1]:far;if(hi<lo)break;
  int d=lo+(int)(uniform(&bank.luck)*(hi-lo+1));shelve(p->at+(p->age-d)%Trail,d);
 }
 p->age=0;
}
static int stocked(void){int n=0;for(int i=0;i<Shelves;i++)n+=bank.filled[i]>0;return n;}
static Board withdraw(Path *p){
 int k;
 if(!stocked()){Board b={0};b.horizon=1;
#if DIAL
  b.horizon=dialDraw();
#endif
  p->age=0;bankStarts++;return b;}
 do k=(int)(uniform(&bank.luck)*Shelves);while(!bank.filled[k]);
 p->age=0;bankStarts++;Board b=unpack(bank.board[k]+(int)(uniform(&bank.luck)*bank.filled[k]));
#if DIAL
 if(bankTurns)b.horizon=dialDraw();
#endif
 return b;
}
static void hunt(int pieces){
 while(pieces--){
  int h=bank.hunted++%Hunters;Board *b=bank.hunter+h,o[7],*a;Path *p=bank.path+Streams+h;
  if(!p->age){*b=live[bankStreams+(int)(uniform(&bank.luck)*(Streams-bankStreams))];b->horizon=1;b->finished=0;}
  walk(p,b);Base base;Cache z;ready(b,&s.target,&slow,&base,&z);int q=(int)(uniform(&bank.luck)*7);
  if(uniform(&bank.luck)<huntWorst){float high=-INFINITY;for(int i=0;i<7;i++){float v=safest(b,i,&s.target,&slow,&base,o+i);if(v>high){high=v;q=i;}}}
  else safest(b,q,&s.target,&slow,&base,o+q);
  a=o+q;if(a->finished){bury(p);continue;}
  a->score=a->linesCleared=a->tetrises=0;*b=*a;
  if(p->age>=5000)p->age=0;
 }
}
static void openBank(unsigned seed){
 char *x;if(!(x=getenv("BANK")))return;
 bankStreams=atoi(x);assert(bankStreams>0&&bankStreams<Streams-1);assert((x=getenv("BANK_FROM")));bankOwn=!strcmp(x,"own");assert(bankOwn||!strcmp(x,"adversary"));
 if((x=getenv("BANK_LIVE")))bankLive=atoi(x);
#if DIAL
 if((x=getenv("BANK_TURNS")))bankTurns=atoi(x);
#endif
 if((x=getenv("BANK_SAFE")))bankSafe=atof(x);
 if((x=getenv("HUNTS")))hunts=atoi(x);
 if((x=getenv("HUNT_WORST")))huntWorst=atof(x);
 bank.luck.state=seed^0x2b1d5a77u;
}
static void fillBank(void){ // once, at the start of a run
 if(bankOwn){
  int none=!strcmp(getenv("BANK_BOARDS"),"none");FILE *f=fopen(none?"/dev/null":getenv("BANK_BOARDS"),"r");assert(f);char line[100],hex[80];int d;
  while(fgets(line,sizeof line,f)){assert(sscanf(line,"%d,%60s",&d,hex)==2);Rows r={0};for(int i=0;i<20;i++){int v;assert(sscanf(hex+3*i,"%3x",&v)==1);r.rows[i]=v;}
#if DIAL
   char *v=strchr(strchr(line,',')+1,','); // a third number is the price the board was met at
   r.dial=v?fmin(DIAL+1,fmax(2,2.5+(DIAL-1)*log(atof(v+1)/(DIAL_LOW))/log((DIAL_HIGH)/(DIAL_LOW)))):dialDraw();
#endif
   shelve(&r,d?d:Trail);}
  fclose(f);
 }else for(int i=0;i<4000&&bank.filled[Shelves-1]<Room/2;i++)hunt(1000);
 for(int j=0;j<bankStreams;j++)live[j]=withdraw(bank.path+j);
}
static int spoil[Streams];static Pieces chance;
#if LUCKY
static double luckLeft; // what the deal just made left saved
#endif
static double heightSum,errorSum;static long deaths,spoiled;
// The board stream j goes on from: a, the move chosen, or a random landing during a spell. The dead copy another stream.
static Board follow(Board b,Board a,int piece,int j,double target){
 if(j<bankStreams){
  Path *p=bank.path+j;walk(p,&b);
  if(a.finished){bankDeaths++;if(bankOwn)bury(p);return withdraw(p);}
  if((target<bankSafe||p->age>=bankLive)&&stocked())return withdraw(p); // an empty bank waits for a death
  a.score=a.linesCleared=a.tetrises=0;return a;
 }
#if CLOCKED && RACING
 if(onClock(j)){ // the next race starts empty, or from another stream's ordinary board, as a longer race's last pieces do
  deaths+=a.finished;
  if(a.finished||b.horizon==DIAL+2){
   if(uniform(&dialLuck)<.5)a=(Board){0};
   else{int donor;do donor=bankStreams+(int)(uniform(&donors)*(Streams-bankStreams));while(onClock(donor));a=live[donor];}
   a.horizon=DIAL+1+CLOCKED;
  }else a.horizon=b.horizon-1;
  a.score=a.linesCleared=a.tetrises=0;return a;
 }
#endif
 if(!spoil[j]&&uniform(&chance)*SPELL<1)spoil[j]=1+(int)(uniform(&chance)*SPOIL);
 if(spoil[j]){
  spoil[j]--;spoiled++;
  Board c[MAXC];int n=choices(&b,piece,c),k=0;for(int x=0;x<n;x++)if(!c[x].finished)c[k++]=c[x];
  if(k)a=c[(int)(uniform(&chance)*k)];
#if LUCKY
  a.saved=luckLeft;
#endif
 }
 int turned=a.finished;
 if(a.finished){
  deaths++;int donor=bankStreams+(int)(uniform(&donors)*(Streams-bankStreams-1));donor+=donor>=j;a=live[donor];
 }
#if DIAL
 if(onClock(j))a.horizon=b.horizon>DIAL+2?b.horizon-1:DIAL+1+CLOCKED;
 else if(turned||uniform(&dialLuck)*DIAL_TURN<1)a.horizon=dialDraw();
#endif
#if BUDGETS
#if CLOCKED
 if(onClock(j))a.budget=0;else
#endif
 if(turned||uniform(&budgetLuck)*BUDGET_TURN<1)a.budget=budgetDraw();
#endif
 (void)turned;
 a.score=a.linesCleared=a.tetrises=0;return a;
}
// An adversary of strength f may filter out 7f of the seven pieces before one is dealt at random from the rest. It
// removes those best for the player, by the network's own risk, with the odd part of 7f settled by chance. Targets
// average over the same rule. f = 0 is the real game, bit for bit as without it, and 6/7 always deals the worst.
static double strength;static int adversary;static Pieces spite;
// Orders the pieces from most to least risk and returns the expected risk of the one dealt.
static double filtered(const double *x,int *order){
 for(int i=0;i<7;i++){int k=i;for(;k&&x[order[k-1]]<x[i];k--)order[k]=order[k-1];order[k]=i;}
 int n=(int)(7*strength);double r=7*strength-n,all=0,fewer=0;
 for(int i=0;i<7-n;i++){all+=x[order[i]];if(i<6-n)fewer+=x[order[i]];}
 return (1-r)*all/(7-n)+(r>0?r*fewer/(6-n):0);
}
static int deal(const int *order){
 int n=(int)(7*strength);n+=uniform(&spite)<7*strength-n;return order[(int)(uniform(&spite)*(7-n))];
}
// A gentler adversary, TILT=s with 0 <= s < 1, blocks nothing. The piece ranked r of seven, 1 the safest for the
// player and 7 the riskiest, comes with chance (1 + s (r-4)/3) / 7. Pieces of equal risk share theirs equally.
static int tilting;
#include "tilt.h"
// Either adversary at the present strength: the expected risk of the piece dealt, and that piece.
static double faced(const double *x){
 int order[7];if(!tilting)return filtered(x,order);
 double p[7],risk=0;tilted(x,strength,p);for(int i=0;i<7;i++)risk+=p[i]*x[i];return risk;
}
static int dealt(const double *x){
 int order[7];if(tilting)return dealTilted(x,strength,&spite);
 filtered(x,order);return deal(order);
}
#if THREADS>1
// The gradients of every part, summed into the first. Inside a parallel region.
#define POOL(gs,dts) for(int k=1;k<THREADS;k++){float *to=(float*)gs,*from=(float*)(gs+k),*into=(float*)dts,*of=(float*)(dts+k);\
 _Pragma("omp for schedule(static)") for(int j=0;j<(int)(sizeof(Net)/4);j++)to[j]+=from[j];\
 _Pragma("omp for schedule(static)") for(int j=0;j<(int)(sizeof(Table)/4);j++)into[j]+=of[j];}
#endif
static void gather(void){
 for(int i=0;i<N;i++){
#if THREADS>1
  // A round moves every board once, and no board's landings depend on another's in the same round.
  static struct {Board next[7];double x[7];} round[Streams];
  if(i%Streams==0){
   int size=N-i<Streams?N-i:Streams,from=cursor;
   EACH(k,size,"omp for schedule(dynamic,1)"){
    int j=(from+k)%Streams;Board b=live[j];b.horizon=1;b.finished=0;Base base;Cache scratch;ready(&b,&s.target,&slow,&base,&scratch);
    for(int q=0;q<7;q++)round[j].x[q]=exp(safest(&b,q,&s.target,&slow,&base,round[j].next+q));
   }DONE
  }
#endif
  int j=cursor;cursor=(cursor+1)%Streams;Board b=live[j];b.horizon=1;b.finished=0;
  Board next[7];double risk=0,x[7];
#if THREADS>1
  for(int q=0;q<7;q++){risk+=x[q]=round[j].x[q];next[q]=round[j].next[q];}
#else
  Base base;Cache scratch;ready(&b,&s.target,&slow,&base,&scratch);
  for(int q=0;q<7;q++)risk+=x[q]=exp(safest(&b,q,&s.target,&slow,&base,next+q));
#endif
  if(strength>0)risk=7*faced(x);
  buf[i].b=b;buf[i].y=log(DISCOUNT*risk/7);assert(isfinite(buf[i].y));heightSum+=maxHeight(&b);
  int piece=nextPiece(&stream[j]);if(strength>0)piece=dealt(x);
  live[j]=follow(b,next[piece],piece,j,buf[i].y);
 }
 if(bankStreams&&!bankOwn)hunt(hunts);
}
// Fitting the log of the risk by squares learns the geometric mean of the targets of boards the network can't tell
// apart, which is below their mean, and each step back from death adds to the shortfall: src/calibrate.c shows it.
// With meanRisk the loss is target/risk + log risk instead. It is still relative, but smallest at the mean.
static int meanRisk;
static float riskSlope(float error){return meanRisk?fmaxf(1-expf(-error),-20):error;} // error: log risk less log target
static void learn(void){
 for(int epoch=0;epoch<3;epoch++){
  for(int i=0;i<N;i++){int k=i+(int)(uniform(&shuffle)*(N-i));Example t=buf[i];buf[i]=buf[k];buf[k]=t;}
  for(int i=0;i<N;i+=100){
#if THREADS>1
   static Table dts[THREADS];static Net gs[THREADS];double off[THREADS]={0};
   EACH(part,THREADS,"omp for schedule(static,1)"){
    memset(dts+part,0,sizeof(Table));memset(gs+part,0,sizeof(Net));
    for(int j=i+part*100/THREADS;j<i+(part+1)*100/THREADS;j++){
     Example *e=buf+j;Cache c;float d=forward(&e->b,&s.net,&online,&c)+START-e->y;off[part]+=d*d;
     back(&c,riskSlope(d),probability(&s.net,&c),gs+part,dts+part,&e->b);
    }
   }
   POOL(gs,dts);DONE
   if(!epoch)for(int k=0;k<THREADS;k++)errorSum+=off[k];
   kernelGradient(gs,dts);update(gs);continue;
#endif
   Table dt={0};Net g={0};
   for(int j=i;j<i+100;j++){
    Example *e=buf+j;Cache c;float y=forward(&e->b,&s.net,&online,&c)+START,d=y-e->y;if(!epoch)errorSum+=d*d;
    // The survival output is unused: label it with its own value, so that it gives no gradient.
    back(&c,riskSlope(d),probability(&s.net,&c),&g,&dt,&e->b);
   }
   kernelGradient(&g,&dt);update(&g);
  }
 }
 ema();
}
// AVERAGE=n saves a running average of the playing network over about n updates as the model, as src/pool.c does. Play and training never use it.
#ifndef AVERAGE
#define AVERAGE 0
#endif
#if AVERAGE
static Net average;
static void trail(void){float *a=(float*)&average;const float *b=(const float*)&s.target;for(int i=0;i<(int)(sizeof(Net)/4);i++)a[i]+=(b[i]-a[i])/AVERAGE;}
#define MODEL average
#else
#define MODEL s.target
#endif
static float emptyRisk(void){Board b={0};b.horizon=1;Cache c;return forward(&b,&s.target,&slow,&c)+START;}
static void save(const char *name){FILE *f=fopen(name,"wb");assert(f&&fwrite(&MODEL,sizeof(Net),1,f)==1&&!fclose(f));}
// Everything training depends on, written or read back.
#if BUDGETS
#include "modifier.h"
#endif
#if OUTCOMES
#include "outcomes.h"
#endif
static void parts(FILE *f,int write){
 struct {void *at;size_t size;} part[]={{&s,sizeof s},{live,sizeof live},{stream,sizeof stream},{spoil,sizeof spoil},
  {&shuffle,sizeof shuffle},{&donors,sizeof donors},{&chance,sizeof chance},{&cursor,sizeof cursor},{&spite,adversary?sizeof spite:0},
#if AVERAGE
  {&average,sizeof average},
#endif
#if DIAL
  {&dialLuck,sizeof dialLuck},{&adamStep,RACING&&PLAINADAM?sizeof adamStep:0},
#endif
#if BUDGETS
  {&budgetLuck,sizeof budgetLuck},{&mod,sizeof mod},
#endif
#if OUTCOMES
  {&fate,sizeof fate},
#endif
 };
 for(size_t i=0;i<sizeof part/sizeof *part;i++)if(part[i].size)assert((write?fwrite(part[i].at,part[i].size,1,f):fread(part[i].at,part[i].size,1,f))==1);
 if(!write){build(&s.net,&online);build(&s.target,&slow);}
 if(bankStreams){
  if(write)assert(fwrite(&bank,sizeof bank,1,f)==1);
  else{size_t n=fread(&bank,1,sizeof bank,f);assert(n==sizeof bank||!n);if(!n)fillBank();} // a state from a run without a bank
 }
}
static void state(const char *name,int write){
 FILE *f=fopen(name,write?"wb":"rb");assert(f);parts(f,write);
 assert(write||fgetc(f)==EOF);assert(!fclose(f));
}
// A run by update count, which can be stopped at any moment and started again with the same command. The rate
// is constant for UPDATES less FALL, then falls to 3%. With FROM, a state kept by an earlier run, it carries on
// from there; with a finished network it starts at update 0 from that, on empty boards. Every KEEP updates it keeps state-SEED-UPDATE.bin and model-SEED-UPDATE.bin. About every two
// minutes it writes resume-SEED.bin, so a restart repeats at most that much and gives the same networks.
#ifndef SAVE_EVERY // seconds
#define SAVE_EVERY 120
#endif
// FILTER=f or TILT=s in the environment trains against that adversary. With FILTER_FALLS=1 its strength falls steadily
// to 0 by the time the rate starts to fall, so the run finishes on the real game.
typedef struct {long update,logged;double seconds;} Progress;
static void keepState(const char *name,Progress p){
 char tmp[100];sprintf(tmp,"%s.tmp",name);
 FILE *f=fopen(tmp,"wb");assert(f&&fwrite(&p,sizeof p,1,f)==1);parts(f,1);assert(!fclose(f)&&!rename(tmp,name));
}
static Progress readState(const char *name){
 Progress p;FILE *f=fopen(name,"rb");assert(f&&fread(&p,sizeof p,1,f)==1);parts(f,0);assert(fgetc(f)==EOF);fclose(f);return p;
}
static double filterStrength(void){
 double f=getenv("FILTER")?atof(getenv("FILTER")):0;assert(f>=0&&f<=1);
 if(getenv("TILT")){assert(!f);tilting=1;f=atof(getenv("TILT"));assert(f>=0&&f<1);return f;}
 return f<6/7.?f:6/7.;
}
static void runner(unsigned seed,long updates,long fall,long keep,const char *from){
 init(seed);chance.state=seed^0x91e10da5u;openBank(seed);meanRisk=getenv("LOSS")&&!strcmp(getenv("LOSS"),"mean");char resume[80],name[80];Progress p={0};
 const double full=filterStrength();const int falls=getenv("FILTER_FALLS")&&atoi(getenv("FILTER_FALLS"));
 strength=full;adversary=full>0;spite.state=seed^0x3c6ef372u;
 sprintf(resume,"resume-%u.bin",seed);sprintf(name,"log-%u.csv",seed);
 FILE *f=fopen(resume,"rb"),*log;
 if(f){fclose(f);p=readState(resume);log=fopen(name,"r+");assert(log&&!ftruncate(fileno(log),p.logged)&&!fseek(log,0,SEEK_END));}
 else{
  if(from){
   FILE *n=fopen(from,"rb");assert(n&&!fseek(n,0,SEEK_END));long size=ftell(n);rewind(n);
   if(size==sizeof(Net)){assert(fread(&s.net,sizeof(Net),1,n)==1);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);}
   else p=readState(from);
   fclose(n);
  }
#if AVERAGE
  average=s.target;
#endif
  log=fopen(name,"w");assert(log);fprintf(log,"update,seconds,deaths_per_1000,spoiled_pct,height,rms_error,log_risk_empty\n");
 }
 if(bankStreams&&!bank.filled[0])fillBank();
 double start=now()-p.seconds,saved=now();
 const float rate=getenv("TRAIN_RATE")?atof(getenv("TRAIN_RATE")):baseRate;
 const long stop=getenv("TRAIN_STOP")?atol(getenv("TRAIN_STOP")):0; // saves and ends after that update, the rest being left for the same command later
 while(p.update<updates){
  long r=++p.update,left=updates-r;
  learningRate=rate*(left>=fall?1:.03+.97*left/fall);
  if(falls)strength=left>fall?full*(left-fall)/(updates-fall):0;
  gather();learn();
#if AVERAGE
  trail();
#endif
  if(r==stop&&r%100){fprintf(stderr,"TRAIN_STOP must be a multiple of 100\n");exit(1);}
  if(r%100)continue;
  fprintf(log,"%ld,%.1f,%.3f,%.1f,%.2f,%.3f,%.3f\n",r,now()-start,deaths/100.,spoiled/1000.,heightSum/1e5,sqrt(errorSum/1e5),emptyRisk());fflush(log);
  if(bankStreams&&r%1000==0){fprintf(stderr,"%ld: bank starts %ld, deaths %ld, shelves %d %d %d %d\n",r,bankStarts,bankDeaths,bank.filled[0],bank.filled[1],bank.filled[2],bank.filled[3]);bankStarts=bankDeaths=0;}
  deaths=spoiled=0;heightSum=errorSum=0;p.logged=ftell(log);p.seconds=now()-start;
  if(keep&&r%keep==0){sprintf(name,"state-%u-%ld.bin",seed,r);keepState(name,p);sprintf(name,"model-%u-%ld.bin",seed,r);save(name);}
  if(now()-saved>SAVE_EVERY||r==stop){keepState(resume,p);saved=now();}
  if(r==stop){fclose(log);return;}
 }
 fclose(log);sprintf(name,"model-%u.bin",seed);save(name);
}
static void trainer(unsigned seed,double seconds,const char *from){
 init(seed);chance.state=seed^0x91e10da5u;char name[80];if(from)state(from,0);
 sprintf(name,"log-%u.csv",seed);FILE *log=fopen(name,"w");assert(log);
 fprintf(log,"update,seconds,deaths_per_1000,spoiled_pct,height,rms_error,log_risk_empty\n");
 double start=now();int tenth=1,kept=0;
 for(int r=1;;r++){
  double left=1-(now()-start)/seconds;if(left<=0)break;
  if(left<=.25&&!kept){kept=1;sprintf(name,"state-%u.bin",seed);state(name,1);}
  if(1-left>=tenth/10.){sprintf(name,"model-%u-%.0f.bin",seed,seconds*tenth/10);save(name);tenth++;}
  learningRate=baseRate*(left>.25?1:.03+.97*left/.25); // decay over the last quarter
  gather();learn();
  if(r%100==0){
   fprintf(log,"%d,%.1f,%.3f,%.1f,%.2f,%.3f,%.3f\n",r,now()-start,deaths/100.,spoiled/1000.,heightSum/1e5,sqrt(errorSum/1e5),emptyRisk());fflush(log);
   deaths=spoiled=0;heightSum=errorSum=0;
  }
 }
 fclose(log);sprintf(name,"model-%u.bin",seed);save(name);
}
// SEARCH=k in the environment looks one piece ahead: the k safest landings are judged again by the average,
// over the next piece, of the safest reply. Most boards are nowhere near danger, so two limits save time.
// SEARCH_ABOVE=x searches only when the safest landing's log risk is above x. SEARCH_WITHIN=f looks only at
// landings within f times the safest one's risk. With one left there is nothing to search.
// SEARCH_DEPTH=d looks d pieces ahead (1 if not given), with the SEARCH_NEXT safest replies (3) judged again at
// each piece after the first. SEARCH_DEEP_ABOVE=x uses that depth only above x, and one piece ahead below it.
static double searchAbove=-INFINITY,searchWithin=INFINITY,deepAbove=-INFINITY;static long searched,searchedDeep;
static int searchDepth=1,searchNext=3;
// A board's risk judged DEPTH pieces ahead: the average over the next piece of the best reply.
static double ahead(const Board *b,int depth){
 Base base;Cache scratch;Board out;double risk=0;ready(b,&s.target,&slow,&base,&scratch);
 for(int q=0;q<7;q++){
  if(depth==1){risk+=exp(safest(b,q,&s.target,&slow,&base,&out));continue;}
  Board c[MAXC];float v[MAXC];int n=choices(b,q,c);double low=1;
  for(int i=0;i<n;i++)if(!c[i].finished){c[i].horizon=1;v[i]=landing(&base,c+i,&s.target,&slow);}
  for(int left=searchNext;left--;){
   int k=-1;for(int i=0;i<n;i++)if(!c[i].finished&&(k<0||v[i]<v[k]))k=i;
   if(k<0)break;
   c[k].linesCleared=c[k].score=c[k].tetrises=0;low=fmin(low,ahead(c+k,depth-1));c[k].finished=1;
  }
  risk+=low;
 }
 return DISCOUNT*risk/7;
}
static Board lookahead(const Board *b,int piece,const Base *base,int keep){
 Board c[MAXC],best;float v[MAXC];int n=choices(b,piece,c);double low=INFINITY;best.finished=1;
 for(int i=0;i<n;i++)if(!c[i].finished){c[i].horizon=1;v[i]=landing(base,c+i,&s.target,&slow);}
 double cut=INFINITY;int deep=0;
 {
  int k=-1;for(int i=0;i<n;i++)if(!c[i].finished&&(k<0||v[i]<v[k]))k=i;
  if(k<0||START+v[k]<=searchAbove)keep=1;else cut=v[k]+log(searchWithin);
  int left=0;for(int i=0;i<n;i++)left+=!c[i].finished&&v[i]<=cut;
  if(keep==1||left<2)return k<0?best:c[k];
  deep=searchDepth>1&&START+v[k]>deepAbove;
 }
 searched++;searchedDeep+=deep;
 while(keep--){
  int k=-1;for(int i=0;i<n;i++)if(!c[i].finished&&(k<0||v[i]<v[k]))k=i;
  if(k<0||v[k]>cut)break;
  double risk=ahead(c+k,deep?searchDepth:1);
  if(risk<low){low=risk;best=c[k];}
  c[k].finished=1;
 }
 return best;
}
// The boards before a death, oldest first: seed, pieces played in the stream, pieces in this life, pieces
// left to live, the piece to place, and the board's rows from the top (hex, leftmost column highest bit).
#define KEPT 200
typedef struct { Board b; int piece; } Moment;
static Moment recent[KEPT];
static void lastBoards(FILE *f,int seed,long pieces,long age){
 for(int left=age<KEPT?age:KEPT;left--;){
  Moment *m=recent+(age-1-left)%KEPT;fprintf(f,"%d,%ld,%ld,%d,%d,",seed,pieces,age,left,m->piece);
  for(int i=0;i<20;i++)fprintf(f,"%03x",m->b.rows[i]);
  fputc('\n',f);
 }
 fflush(f);
}
static int searchOptions(void){
 char *x;
 if((x=getenv("SEARCH_ABOVE")))searchAbove=atof(x);
 if((x=getenv("SEARCH_WITHIN")))searchWithin=atof(x);
 if((x=getenv("SEARCH_DEPTH")))searchDepth=atoi(x);
 if((x=getenv("SEARCH_NEXT")))searchNext=atoi(x);
 if((x=getenv("SEARCH_DEEP_ABOVE")))deepAbove=atof(x);
 assert(searchDepth>0&&searchNext>0);return getenv("SEARCH")?atoi(getenv("SEARCH")):0;
}
static void player(char **argv){
 int search=searchOptions();
 initTables();initBasis();FILE *f=fopen(argv[2],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);
 build(&s.target,&slow);int seed=atoi(argv[3]);long most=atol(argv[4]),limit=atol(argv[5]);
 FILE *last=getenv("LAST_BOARDS")?fopen(getenv("LAST_BOARDS"),"w"):0;if(last)fprintf(last,"seed,pieces,age,left,piece,rows\n");
 strength=filterStrength();spite.state=seed*2654435761u^0x3c6ef372u; // FILTER=f or TILT=s also deals to the player
 ENDLESS(rng,seed);Board b={0};long age=0,pieces=0,died=0,points=0,clears[5]={0};clock_t start=clock();
 while(pieces<most&&died<limit){
  Base base;Cache c;Board a;b.horizon=1;ready(&b,&s.target,&slow,&base,&c);
  int piece=endlessPiece(&rng);pieces++;
  if(strength>0){double x[7];Board to;for(int q=0;q<7;q++)x[q]=exp(safest(&b,q,&s.target,&slow,&base,&to));piece=dealt(x);}recent[age++%KEPT]=(Moment){b,piece};
  if(search)a=lookahead(&b,piece,&base,search);else safest(&b,piece,&s.target,&slow,&base,&a);
  if(a.finished){if(last)lastBoards(last,seed,pieces,age);age=0;died++;b=(Board){0};continue;}
  clears[a.linesCleared]++;points+=LINE_SCORES[a.linesCleared];
  b=a;b.linesCleared=b.score=b.tetrises=0;
 }
 const char *name=strrchr(argv[2],'/');
 printf("%s,%d,%d,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%.2f\n",name?name+1:argv[2],CEILING,seed,pieces,died,points,clears[1],clears[2],clears[3],clears[4],(double)(clock()-start)/CLOCKS_PER_SEC);
 if(search)fprintf(stderr,"searched %.4f%% of moves, %.4f%% deeply\n",100.*searched/pieces,100.*searchedDeep/pieces);
}
#ifndef TEST
int main(int argc,char **argv){
 if((argc==4||argc==5)&&!strcmp(argv[1],"train"))trainer(strtoul(argv[2],0,10),atof(argv[3]),argc==5?argv[4]:0);
 else if((argc==6||argc==7)&&!strcmp(argv[1],"run"))runner(strtoul(argv[2],0,10),atol(argv[3]),atol(argv[4]),atol(argv[5]),argc==7?argv[6]:0);
 else if(argc==6&&!strcmp(argv[1],"play"))player(argv);
 else{fprintf(stderr,"usage: %s train SEED SECONDS [STATE] | run SEED UPDATES FALL KEEP [FROM] | play MODEL SEED PIECES DEATHS\n",argv[0]);return 2;}
}
#endif
