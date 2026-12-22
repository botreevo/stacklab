/* Train a network only to survive, from random weights, and measure how long it lives. Points play no part.

   live train SEED SECONDS [STATE]  writes model-SEED.bin and log-SEED.csv in the working directory, the
                                    network every tenth of the time as model-SEED-SECONDS.bin, and
                                    state-SEED.bin where the learning rate starts to fall. Give a state
                                    to carry on from there, for SECONDS more, in a fresh directory.
   live run SEED UPDATES FALL KEEP [FROM]   the same by update count, and resumable: see runner
   live play MODEL SEED PIECES DEATHS   the same output as src/survive.c

   With LAST_BOARDS=file in the environment, play also writes the last KEPT boards before each death.

   The network learns the log of a board's risk: R = the expected discount^(pieces until death). There is
   no clock. The log keeps one in a thousand and one in a billion apart. The target needs no luck, since
   it averages over the next piece q with the best landing for each:
     R(board) = DISCOUNT * mean over q of min over landings of R(landing),   R(dead) = 1
   Good players hardly ever meet danger, so play is broken up by spells of SPOIL random landings at most. */
#include <unistd.h>
#define main unused_main
#include "zen.c"
#undef main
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
static int spoil[Streams];static Pieces chance;
static double heightSum,errorSum;static long deaths,spoiled;
// The board stream j goes on from: a, the move chosen, or a random landing during a spell. The dead copy another stream.
static Board follow(Board b,Board a,int piece,int j){
 if(!spoil[j]&&uniform(&chance)*SPELL<1)spoil[j]=1+(int)(uniform(&chance)*SPOIL);
 if(spoil[j]){
  spoil[j]--;spoiled++;
  Board c[MAXC];int n=choices(&b,piece,c),k=0;for(int x=0;x<n;x++)if(!c[x].finished)c[k++]=c[x];
  if(k)a=c[(int)(uniform(&chance)*k)];
 }
 if(a.finished){
  deaths++;int donor=(int)(uniform(&donors)*(Streams-1));donor+=donor>=j;a=live[donor];
 }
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
static void gather(void){
 for(int i=0;i<N;i++){
  int j=cursor;cursor=(cursor+1)%Streams;Board b=live[j];b.horizon=1;b.finished=0;
  Base base;Cache scratch;ready(&b,&s.target,&slow,&base,&scratch);
  Board next[7];double risk=0,x[7];int order[7];
  for(int q=0;q<7;q++)risk+=x[q]=exp(safest(&b,q,&s.target,&slow,&base,next+q));
  if(strength>0)risk=7*filtered(x,order);
  buf[i].b=b;buf[i].y=log(DISCOUNT*risk/7);assert(isfinite(buf[i].y));heightSum+=maxHeight(&b);
  int piece=nextPiece(&stream[j]);if(strength>0)piece=deal(order);
  live[j]=follow(b,next[piece],piece,j);
 }
}
static void learn(void){
 for(int epoch=0;epoch<3;epoch++){
  for(int i=0;i<N;i++){int k=i+(int)(uniform(&shuffle)*(N-i));Example t=buf[i];buf[i]=buf[k];buf[k]=t;}
  for(int i=0;i<N;i+=100){
   Table dt={0};Net g={0};
   for(int j=i;j<i+100;j++){
    Example *e=buf+j;Cache c;float y=forward(&e->b,&s.net,&online,&c)+START,d=y-e->y;if(!epoch)errorSum+=d*d;
    // The survival output is unused: label it with its own value, so that it gives no gradient.
    back(&c,d,probability(&s.net,&c),&g,&dt,&e->b);
   }
   kernelGradient(&g,&dt);update(&g);
  }
 }
 ema();
}
static float emptyRisk(void){Board b={0};b.horizon=1;Cache c;return forward(&b,&s.target,&slow,&c)+START;}
static void save(const char *name){FILE *f=fopen(name,"wb");assert(f&&fwrite(&s.target,sizeof(Net),1,f)==1&&!fclose(f));}
// Everything training depends on, written or read back.
static void parts(FILE *f,int write){
 struct {void *at;size_t size;} part[]={{&s,sizeof s},{live,sizeof live},{stream,sizeof stream},{spoil,sizeof spoil},
  {&shuffle,sizeof shuffle},{&donors,sizeof donors},{&chance,sizeof chance},{&cursor,sizeof cursor},{&spite,adversary?sizeof spite:0}};
 for(size_t i=0;i<sizeof part/sizeof *part;i++)if(part[i].size)assert((write?fwrite(part[i].at,part[i].size,1,f):fread(part[i].at,part[i].size,1,f))==1);
 if(!write){build(&s.net,&online);build(&s.target,&slow);}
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
// FILTER=f in the environment trains against an adversary of strength f. With FILTER_FALLS=1 that falls steadily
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
 double f=getenv("FILTER")?atof(getenv("FILTER")):0;assert(f>=0&&f<=1);return f<6/7.?f:6/7.;
}
static void runner(unsigned seed,long updates,long fall,long keep,const char *from){
 init(seed);chance.state=seed^0x91e10da5u;char resume[80],name[80];Progress p={0};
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
  log=fopen(name,"w");assert(log);fprintf(log,"update,seconds,deaths_per_1000,spoiled_pct,height,rms_error,log_risk_empty\n");
 }
 double start=now()-p.seconds,saved=now();
 while(p.update<updates){
  long r=++p.update,left=updates-r;
  learningRate=baseRate*(left>=fall?1:.03+.97*left/fall);
  if(falls)strength=left>fall?full*(left-fall)/(updates-fall):0;
  gather();learn();
  if(r%100)continue;
  fprintf(log,"%ld,%.1f,%.3f,%.1f,%.2f,%.3f,%.3f\n",r,now()-start,deaths/100.,spoiled/1000.,heightSum/1e5,sqrt(errorSum/1e5),emptyRisk());fflush(log);
  deaths=spoiled=0;heightSum=errorSum=0;p.logged=ftell(log);p.seconds=now()-start;
  if(keep&&r%keep==0){sprintf(name,"state-%u-%ld.bin",seed,r);keepState(name,p);sprintf(name,"model-%u-%ld.bin",seed,r);save(name);}
  if(now()-saved>SAVE_EVERY){keepState(resume,p);saved=now();}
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
static double searchAbove=-INFINITY,searchWithin=INFINITY;static long searched;
static Board lookahead(const Board *b,int piece,const Base *base,int keep){
 Board c[MAXC],best;float v[MAXC];int n=choices(b,piece,c);double low=INFINITY;best.finished=1;
 for(int i=0;i<n;i++)if(!c[i].finished){c[i].horizon=1;v[i]=landing(base,c+i,&s.target,&slow);}
 double cut=INFINITY;
 {
  int k=-1;for(int i=0;i<n;i++)if(!c[i].finished&&(k<0||v[i]<v[k]))k=i;
  if(k<0||START+v[k]<=searchAbove)keep=1;else cut=v[k]+log(searchWithin);
  int left=0;for(int i=0;i<n;i++)left+=!c[i].finished&&v[i]<=cut;
  if(keep==1||left<2)return k<0?best:c[k];
 }
 searched++;
 while(keep--){
  int k=-1;for(int i=0;i<n;i++)if(!c[i].finished&&(k<0||v[i]<v[k]))k=i;
  if(k<0||v[k]>cut)break;
  Base next;Cache scratch;Board out;double risk=0;ready(c+k,&s.target,&slow,&next,&scratch);
  for(int q=0;q<7;q++)risk+=exp(safest(c+k,q,&s.target,&slow,&next,&out));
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
static void player(char **argv){
 int search=getenv("SEARCH")?atoi(getenv("SEARCH")):0;
 if(getenv("SEARCH_ABOVE"))searchAbove=atof(getenv("SEARCH_ABOVE"));
 if(getenv("SEARCH_WITHIN"))searchWithin=atof(getenv("SEARCH_WITHIN"));
 initTables();initBasis();FILE *f=fopen(argv[2],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);
 build(&s.target,&slow);int seed=atoi(argv[3]);long most=atol(argv[4]),limit=atol(argv[5]);
 FILE *last=getenv("LAST_BOARDS")?fopen(getenv("LAST_BOARDS"),"w"):0;if(last)fprintf(last,"seed,pieces,age,left,piece,rows\n");
 strength=filterStrength();spite.state=seed*2654435761u^0x3c6ef372u; // FILTER=f also deals to the player
 ENDLESS(rng,seed);Board b={0};long age=0,pieces=0,died=0,points=0,clears[5]={0};clock_t start=clock();
 while(pieces<most&&died<limit){
  Base base;Cache c;Board a;b.horizon=1;ready(&b,&s.target,&slow,&base,&c);
  int piece=endlessPiece(&rng);pieces++;
  if(strength>0){double x[7];int order[7];Board to;for(int q=0;q<7;q++)x[q]=exp(safest(&b,q,&s.target,&slow,&base,&to));filtered(x,order);piece=deal(order);}recent[age++%KEPT]=(Moment){b,piece};
  if(search)a=lookahead(&b,piece,&base,search);else safest(&b,piece,&s.target,&slow,&base,&a);
  if(a.finished){if(last)lastBoards(last,seed,pieces,age);age=0;died++;b=(Board){0};continue;}
  clears[a.linesCleared]++;points+=LINE_SCORES[a.linesCleared];
  b=a;b.linesCleared=b.score=b.tetrises=0;
 }
 const char *name=strrchr(argv[2],'/');
 printf("%s,%d,%d,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%.2f\n",name?name+1:argv[2],CEILING,seed,pieces,died,points,clears[1],clears[2],clears[3],clears[4],(double)(clock()-start)/CLOCKS_PER_SEC);
 if(search)fprintf(stderr,"searched %.1f%% of moves\n",100.*searched/pieces);
}
#ifndef TEST
int main(int argc,char **argv){
 if((argc==4||argc==5)&&!strcmp(argv[1],"train"))trainer(strtoul(argv[2],0,10),atof(argv[3]),argc==5?argv[4]:0);
 else if((argc==6||argc==7)&&!strcmp(argv[1],"run"))runner(strtoul(argv[2],0,10),atol(argv[3]),atol(argv[4]),atol(argv[5]),argc==7?argv[6]:0);
 else if(argc==6&&!strcmp(argv[1],"play"))player(argv);
 else{fprintf(stderr,"usage: %s train SEED SECONDS [STATE] | run SEED UPDATES FALL KEEP [FROM] | play MODEL SEED PIECES DEATHS\n",argv[0]);return 2;}
}
#endif
