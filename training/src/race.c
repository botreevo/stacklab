// Greedy fixed-length races from empty, on the evaluator's race streams, for Zen networks or
// (GENERATOR=1, linked with turbostack-gen's value.c) the older position-aware network.
// usage: race FIRST_BLOCK LAST_BLOCK model [model ...]; 256 races a block, RACE_H pieces each.
#define ONLYVAL
#ifndef RACE_H
#define RACE_H 340
#endif
#ifndef PLAY_H // plan to the end of the race, or as far as the model was trained. CAP says nothing about the generator.
#if CAP<RACE_H && !GENERATOR
#define PLAY_H CAP
#else
#define PLAY_H RACE_H
#endif
#endif
#include "board.h"
#if GENERATOR || PRUNER || WITHGEN
// The generator network was trained on lines left in a 130-line game, so its input must stay within 1..130.
// A race is matched to such a game by assuming LEFTOVER cells are still on the board at the end:
// with n pieces left, (4n + cells on the board - LEFTOVER) / 10 lines are still to come. The
// default makes a race of up to 340 pieces start at 130. A longer race stays at 130 until about its
// last 340 pieces.
#ifndef LEFTOVER
#define LEFTOVER (RACE_H<=325?0:RACE_H>=340?60:4*RACE_H-1300)
#endif
// In a longer race the board in play is always shown as MOSTLINES lines from the end, until fewer are
// left. The offset is set once a move, so that a line cleared still costs a line: clamping the input
// instead makes burning lines look free.
#ifndef MOSTLINES
#define MOSTLINES 130
#endif
static int beyond; // cells still to come after the game the network is shown
static int cellsLeft(const Board *b,int n){int cells=4*n-LEFTOVER;for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);return cells;}
static void showGame(const Board *b,int n){int extra=cellsLeft(b,n)-10*MOSTLINES;beyond=extra>0?extra:0;}
static int linesFor(const Board *b,int n){
 int lines=(cellsLeft(b,n)-beyond)/10;return lines>130?130:lines<1?1:lines;
}
#endif
#if GENERATOR
#include <assert.h>
#if STUDENT // STUDENT=1 beside GENERATOR=1 plays a Zen row-and-column network here instead, so that it can use the pruner
#include "student.h"
#define WL .05f
#else
int gen_load(const char *);float gen_value(const uint32_t *,const uint16_t *,int);
const float *gen_weights(int);
#define WL .01f
#endif
static long evaluations;
#if !SLOW_VALUE // the same network through window.h, several times faster; sums in another order, so rare near-ties can differ
#define WN genTrunk_
#define WH 16
#define WR 24
#define WD 64
#include "window.h"
static void fastSetup(void){
 const float *w[10];for(int i=0;i<10;i++)w[i]=gen_weights(i);
 genTrunk_setup(w[0],w[1],w[2],w[3],w[4],w[5],w[6],w[7],w[8],w[9]);
}
static float fastValue(const Board *b,int lines){
 float g[64],s=0;const float *w=gen_weights(10);genTrunk_hidden(b->cols,b->rows,lines,g);
#pragma omp simd reduction(+:s)
 for(int i=0;i<64;i++)s+=g[i]*w[2*i];
 return (s+gen_weights(11)[0])*1000;
}
#endif
#include "ending.h"
static float value(Board b,int n){
 if(b.finished||!n)return 0;
 evaluations++;
 if(n<=endings)return endingValue(&b,n);
#if STUDENT
 genTrunk_net.denseBias=flipped_.time[n];return fastValue(&b,1);
#elif SLOW_VALUE
 return gen_value(b.cols,b.rows,linesFor(&b,n));
#else
 return fastValue(&b,linesFor(&b,n));
#endif
}
static Board play(Board b,int p,int h){
 Board a[MAXC];int n=choices(&b,p,a),best=0;if(!n){b.finished=1;return b;}
#if ONE_ACTION
 n=placedOneAction;if(!n){b.finished=1;return b;}
#endif
 float top=-INFINITY;
 for(int j=0;j<n;j++){float u=(a[j].score-b.score)+value(a[j],h-1);if(u>top){top=u;best=j;}}
 return a[best];
}
#elif DIALRACE
#include "dialvalue.h"
#else
#include "eval.c"
#endif
#ifndef PASSED // what a value a piece further off is multiplied by
#define PASSED 1
#endif
#ifdef AIM // the searches rank by aimed(board, pieces left) in place of value: see searcher.c
static float aimed(Board b,int n);
static void extras(const Board *a,int n,int h,float *extra); // added to the landings of the piece in hand, however deep they're looked into
#define value aimed
#define ENDED(b) aimed(b,0)
#elif DIALRACE
#define ENDED(b) value(b,(b).finished?h>0?h:1:0)
#elif LIFE
#define ENDED(b) ((b).finished&&h>0?-LIFE:0)
#else
#define ENDED(b) 0
#endif
static void loadNetwork(const char *path){
#if GENERATOR
 initTables();assert(gen_load(path));
#if !SLOW_VALUE
 fastSetup();
#endif
#else
 char *args[]={"","0",(char*)path};setup(3,args);
#endif
}
#include <time.h>
// SEARCH=K looks further ahead, the same way for both networks. The K best placements by greedy
// value are each revalued as the mean over the seven next pieces of the best reply. REPLIES=R looks
// one piece further still: the R best replies are revalued the same way before the best is taken.
#ifndef SEARCH
#define SEARCH 0
#endif
#ifndef REPLIES
#define REPLIES 0
#endif
#ifndef MEMO
#define MEMO 0
#endif
static long networkCalls;
// PRUNER=1: a pruning network scores all seven pieces' landings in one pass over the board, and only
// its favourites are valued. PRUNE=n[,p] in the environment keeps at most n replies to each piece,
// fewer once their probabilities reach p. PRUNE_ROOT does the same for the piece in hand. PRUNER_NET is the file.
#if PRUNER
#include "pruner.h"
// PRUNE_VIEW=1 shows the pruner the mirror image of each board, for a network whose well is on the other side (m: model
// paths). PRUNE_VIEW=2 asks both ways and keeps the union of the two lists, for SYM=2: two passes and up to twice the values.
static int pruneView,turnedLanding[LANDINGS];enum {Scores=2*LANDINGS}; // SWIFT uses 528
static void turnLandings(void){
 static const int other[7]={0,1,3,2,5,4,6};
 for(int s=0;s<28;s++){
  int lo=4,hi=0,top=4,at=-1;for(int c=0;c<4;c++){int i=CELLS[s*8+2*c],j=CELLS[s*8+2*c+1];if(j<lo)lo=j;if(j>hi)hi=j;if(i<top)top=i;}
  for(int t=other[s/4]*4;t<other[s/4]*4+4&&at<0;t++){ // the orientation with the mirrored cells, wherever it sits in its box
   int lo2=4,top2=4,hit=0;for(int c=0;c<4;c++){if(CELLS[t*8+2*c]<top2)top2=CELLS[t*8+2*c];if(CELLS[t*8+2*c+1]<lo2)lo2=CELLS[t*8+2*c+1];}
   for(int c=0;c<4;c++)for(int d=0;d<4;d++)hit+=CELLS[s*8+2*c]-top==CELLS[t*8+2*d]-top2&&hi-CELLS[s*8+2*c+1]==CELLS[t*8+2*d+1]-lo2;
   if(hit==4)at=t;
  }
  assert(at>=0);int width=hi-lo+1;
  for(int x=0;x<=10-width;x++)for(int k=0;k<2;k++)turnedLanding[(slotOf[s]*10+x)*2+k]=(slotOf[at]*10+10-width-x)*2+k;
 }
}
static int pruneReplies,pruneRoot;static float massReplies=2,massRoot=2;static long passes;
static void pruneSetup(void){
 const char *s;
 if((s=getenv("PRUNE")))sscanf(s,"%d,%f",&pruneReplies,&massReplies);
 if((s=getenv("PRUNE_ROOT")))sscanf(s,"%d,%f",&pruneRoot,&massRoot);
 if(pruneReplies||pruneRoot)assert(prunerLoad(getenv("PRUNER_NET")));
 if((s=getenv("PRUNE_VIEW"))){pruneView=atoi(s);assert(pruneView>=0&&pruneView<=2&&(pruneReplies||pruneRoot));turnLandings();}
}
static void prunePass(const Board *b,int n,float *z){ // z has room for Scores
#if SWIFT
 if(!pruneView){passes++;prunerDrops(b->cols,b->rows,linesFor(b,n),z);return;}
#endif
 if(pruneView!=1){passes++;prunerPass(b->cols,b->rows,linesFor(b,n),z);}
 if(pruneView){
  float y[LANDINGS],*to=pruneView==2?z+LANDINGS:z;Board m=flipped(*b);passes++;prunerPass(m.cols,m.rows,linesFor(b,n),y);
  for(int i=0;i<LANDINGS;i++)to[i]=y[turnedLanding[i]];
 }
}
#if SWIFT
static const Skyline *skyline; // of the board that favourites is asked about, if someone has it
#endif
static int favourites(const Board *b,int piece,float *z,int most,float mass,Board *a){
#if SWIFT && !ONE_ACTION
 if(!pruneView){
  int g[MAXC],r[MAXC],c[MAXC],o[MAXC];float y[MAXC];Skyline s;if(!skyline)skylineOf(b,&s);
  int n=placementsFrom(skyline?skyline:&s,piece,g,r,c);
  for(int j=0;j<n;j++){if(placedTuck[j])prunerTucks(z);y[j]=z[placedTuck[j]*Half+slotAt[placedSlot[j]]+c[j]];}
  n=prunerKeep(y,n,most,mass,o);for(int j=0;j<n;j++)afterSwift(b,g[o[j]],r[o[j]],c[o[j]],a+j);
  return n;
 }
#endif
 int g[MAXC],r[MAXC],c[MAXC],h[10],o[MAXC];float y[MAXC];int n=placements(b,piece,g,r,c,h);
#if ONE_ACTION
 n=placedOneAction;
#endif
 for(int j=0;j<n;j++)y[j]=z[landing(h,piece,g[j],r[j],c[j])];
 int all=n;n=prunerKeep(y,all,most,mass,o);
 if(pruneView==2){
  int o2[MAXC],k;for(int j=0;j<all;j++)y[j]=z[LANDINGS+landing(h,piece,g[j],r[j],c[j])];
  k=prunerKeep(y,all,most,mass,o2);
  for(int i=0,first=n;i<k;i++){int have=0;for(int j=0;j<first;j++)have|=o[j]==o2[i];if(!have)o[n++]=o2[i];}
 }
 for(int j=0;j<n;j++)a[j]=after(b,g[o[j]],r[o[j]],c[o[j]]);
 return n;
}
#endif
// scores: the pruner's pass over b, or null to value every landing. root says which limits apply.
static int landings; // placements valued by the last call of ranked
static int ranked(const Board *b,int piece,int future,Board *a,float *u,int *order,int keep,float *scores,int root){
 int n;
#if PRUNER
 if(scores)n=favourites(b,piece,scores,root?pruneRoot:pruneReplies,root?massRoot:massReplies,a);
 else
#endif
 {
  n=choices(b,piece,a);
#if ONE_ACTION
  n=placedOneAction;
#endif
 }
 for(int j=0;j<n;j++){
  u[j]=(a[j].score-b->score)+value(a[j],future);
  networkCalls+=!a[j].finished&&future>0;
 }
#ifdef VALUED // lets a program that includes this file see every batch of boards a search values
 VALUED(b,a,u,n,future,root);
#endif
 landings=n;if(keep>n)keep=n;
 for(int i=0;i<keep;i++){
  int best=-1;
  for(int j=0;j<n;j++){
   int used=0;for(int k=0;k<i;k++)used|=order[k]==j;
   if(!used&&(best<0||u[j]>u[best]))best=j;
  }
  order[i]=best;
 }
 return keep;
}
#if MEMO
// MEMO=k remembers the last 2^k results of ahead: placing two pieces in either order gives the same board, and the next move meets
// boards this one looked at. The answer depends only on the board, its lines, the pieces left and the depth, so play is unchanged
// (checked move for move). When the plan is shorter than the race the pruner is also shown the game in play, through `beyond`, so
// that's part of the key, and little is known from the move before: its plan ended a piece sooner.
#if GENERATOR || defined LINES
#error "MEMO is only for Zen networks and whole races"
#endif
#if MORE_ON_HOLES
static int moreHere;
#endif
static struct {uint64_t key;float worth;} memo[1<<MEMO];static long asked[4],known[4];
static uint64_t memoKey(const Board *b,int h,int deeper){
 uint64_t w[5],k=(uint64_t)b->linesCleared<<32|h<<4|deeper;memcpy(w,b->rows,40);
#if RACE_H>PLAY_H && (PRUNER || WITHGEN)
 k|=(uint64_t)beyond<<48;
#endif
#if LATER // the same for every board of a move, and less at the next
 {uint32_t worth;memcpy(&worth,&laterWorth,4);k^=(uint64_t)worth*0x9e3779b97f4a7c15ull;}
#endif
#if MORE_ON_HOLES
 k|=(uint64_t)moreHere<<63;
#endif
 for(int i=0;i<5;i++)k=mix64((k^w[i])*0x9e3779b97f4a7c15ull+i+1);
 return k|1;
}
static float aheadAfresh(Board b,int h,int deeper);
static float ahead(Board b,int h,int deeper){
 if(b.finished||h<=0)return ENDED(b); // for a dial a death costs its price, not nothing
 uint64_t k=memoKey(&b,h,deeper);int i=k>>(64-MEMO);asked[deeper]++;
 if(memo[i].key==k){known[deeper]++;return memo[i].worth;}
 float v=aheadAfresh(b,h,deeper);memo[i].key=k;memo[i].worth=v;return v;
}
#else
#define aheadAfresh ahead
#endif
// Expected points from here with h pieces still to place, looking one piece ahead, and deeper more.
static float aheadAfresh(Board b,int h,int deeper){
#ifdef LINES // see value in eval.c
 if(b.linesCleared>=LINES)return ENDED(b);
 if(h<1)h=1;
#endif
 if(b.finished||h<=0)return ENDED(b);
#if LASTI
 if(h<=LASTI)return knownEnd(&b,h);
#endif
 float sum=0,*scores=0;
#if PRUNER
 float z[Scores];if(pruneReplies)prunePass(&b,h,scores=z);
#if SWIFT
 Skyline sky;skylineOf(&b,&sky);
#endif
#endif
 for(int q=0;q<7;q++){
#if PRUNER && SWIFT
  skyline=&sky; // looking deeper leaves another board's
#endif
  Board a[MAXC];float u[MAXC];int order[MAXC];
  int plan=h<PLAY_H?h:PLAY_H,k=ranked(&b,q,plan-1,a,u,order,deeper?REPLIES:1,scores,0);
#if PRUNER && SWIFT
  skyline=0;
#endif
  if(!k){Board dead=b;dead.finished=1;(void)dead;sum+=LIFE?h>1?-LIFE:0:ENDED(dead);continue;}
  float top=-INFINITY;
  for(int i=0;i<k;i++){
   Board *c=a+order[i];
   float v=deeper?(c->score-b.score)+ahead(*c,plan-1,deeper-1):u[order[i]];
   if(v>top)top=v;
  }
  sum+=top;
 }
 return PASSED*sum/7;
}
// MORE_ON_HOLES=1, with ADAPTIVE and PRUNER: a board with at least HOLES_FROM holes under its stack is searched at HOLES_PRICE, keeping replies up to
// HOLES_KEEP of the pruner's odds, and any other as PRICE and PRUNE say (environment). The two never share remembered values.
#ifndef MORE_ON_HOLES
#define MORE_ON_HOLES 0
#endif
// ADAPTIVE=1 spends time where it is worth most instead of using a fixed SEARCH and depth: see adaptive.h.
#if ADAPTIVE
#include "adaptive.h"
#endif
static Board decide(Board b,int piece,int h){
#if GENERATOR || PRUNER || WITHGEN
 showGame(&b,h); // h is the plan, which can be shorter than the race, and the search counts lines from it: tests/planned.c
#endif
#if MORE_ON_HOLES
 static float usualPrice,usualMass,holesPrice,holesMass;static int from;
 if(!from){usualPrice=price;usualMass=massReplies;holesPrice=atof(getenv("HOLES_PRICE"));holesMass=atof(getenv("HOLES_KEEP"));from=atoi(getenv("HOLES_FROM"));assert(from>0&&holesPrice>0&&holesMass>0);}
 int holes=0;for(int j=0;j<10;j++)holes+=bitLength(b.cols[j])-__builtin_popcount(b.cols[j]);
 moreHere=holes>=from;price=moreHere?holesPrice:usualPrice;massReplies=moreHere?holesMass:usualMass;
#endif
#if ADAPTIVE
 return adaptive(b,piece,h);
#endif
#if SEARCH
 float *scores=0;
#if PRUNER
 float z[Scores];if(pruneRoot)prunePass(&b,h,scores=z);
#endif
 Board a[MAXC];float u[MAXC];int order[MAXC];
 int k=ranked(&b,piece,h-1,a,u,order,SEARCH,scores,1),best=0;if(!k){b.finished=1;return b;}
 float top=-INFINITY;
 for(int i=0;i<k;i++){
  Board *c=a+order[i];float v=(c->score-b.score)+ahead(*c,h-1,REPLIES>0);
  if(v>top){top=v;best=order[i];}
 }
 return a[best];
#else
 return play(b,piece,h);
#endif
}
// PROMISE=k, with LASTI, deals games that all hold at least k I pieces, the last one included, and an even number of T, so that by
// count k=RACE_H/10 Tetrises are always possible. A piece's odds are in proportion to the chance that an even finish after it still
// keeps the promise. That is the same as dealing evenly and throwing away the games that break it. The player isn't told.
#ifndef PROMISE
#define PROMISE 0
#endif
#if PROMISE
#if !LASTI
#error "PROMISE needs LASTI"
#endif
static double keeps[RACE_H+1][PROMISE+1][2]; // pieces left, I pieces still needed, T pieces odd so far
static void promiseSetup(void){
 keeps[0][0][0]=1;
 for(int n=1;n<=RACE_H;n++)for(int k=0;k<=PROMISE;k++)for(int t=0;t<2;t++){
  double withI=keeps[n-1][k?k-1:0][t];
  keeps[n][k][t]=n==1?withI:(withI+keeps[n-1][k][!t]+5*keeps[n-1][k][t])/7;
 }
}
static int promised(Pieces *p,int n,int *need,int *odd){ // n pieces left, this one included
 double u=uniform(p)*7*keeps[n][*need][*odd];int q;
 if(n==1)q=0;
 else for(q=0;q<6;q++){double w=q==0?keeps[n-1][*need?*need-1:0][*odd]:q==6?keeps[n-1][*need][!*odd]:keeps[n-1][*need][*odd];if((u-=w)<0)break;}
 if(q==0&&*need)--*need;if(q==6)*odd=!*odd;
 return q;
}
#endif
#if GENERATOR
enum {PLAN=RACE_H};
#else
enum {PLAN=PLAY_H};
#endif
// Two players in one race. SECOND=1 builds this file as a shared library that only chooses moves: its own shape, rules and search.
// PARTNER=1 lets it choose some of the moves: PARTNER_LIB and PARTNER_MODEL name it, and its environment is given as
// PARTNER_PRUNE and so on. It moves while more than PARTNER_LEFT pieces are left and the stack is at least PARTNER_HEIGHT high.
#if SECOND
int secondSetup(const char *path){
 loadNetwork(path);
#if PRUNER
 pruneSetup();
#endif
#if ADAPTIVE
 adaptiveSetup();
#endif
 return sizeof(Board);
}
Board secondMove(Board b,int piece,int left){return decide(b,piece,left<PLAN?left:PLAN);}
#else
#if PARTNER
#include <dlfcn.h>
static Board (*partnerMove)(Board,int,int);static int partnerLeft,partnerHeight;static long partnerMoves;static clock_t partnerTime;
static void partnerSetup(void){
 static const char *names[]={"PRUNE","PRUNER_NET","RATES","ADAPT","PRICE"};char *own[5],theirs[40];
 for(int i=0;i<5;i++){
  own[i]=getenv(names[i])?strdup(getenv(names[i])):0;sprintf(theirs,"PARTNER_%s",names[i]);
  if(getenv(theirs))setenv(names[i],getenv(theirs),1);else unsetenv(names[i]);
 }
 void *lib=dlopen(getenv("PARTNER_LIB"),RTLD_NOW|RTLD_LOCAL);if(!lib){fprintf(stderr,"%s\n",dlerror());exit(1);}
 int (*begin)(const char *)=(int (*)(const char *))dlsym(lib,"secondSetup");partnerMove=(Board (*)(Board,int,int))dlsym(lib,"secondMove");
 assert(begin&&partnerMove&&begin(getenv("PARTNER_MODEL"))==sizeof(Board));
 for(int i=0;i<5;i++)if(own[i])setenv(names[i],own[i],1);else unsetenv(names[i]);
 partnerLeft=atoi(getenv("PARTNER_LEFT"));if(getenv("PARTNER_HEIGHT"))partnerHeight=atoi(getenv("PARTNER_HEIGHT"));
}
#endif
int main(int argc,char **argv){
 if(argc<4){fprintf(stderr,"usage: %s first last model [model ...]\n",argv[0]);return 2;}
#if GENERATOR
 initTables();assert(argc==4&&gen_load(argv[3]));endingSetup();
#if !SLOW_VALUE
 fastSetup();
#endif
#else
 setup(argc-1,argv+1);
#endif
#if PROMISE
 promiseSetup();
#endif
#if PRUNER
 pruneSetup();
#endif
#if ADAPTIVE
 adaptiveSetup();
#endif
#if PARTNER
 partnerSetup();
#endif
 // TIMES=file records every move: pieces left, stack height, microseconds, points scored, and the board before it.
 FILE *times=getenv("TIMES")?fopen(getenv("TIMES"),"w"):0;
 if(times)fprintf(times,"block,race,left,piece,height,us,points,rows\n");
 // RACES=32-63 plays only those races of each block, so a long run can be split and resumed.
 int from=0,to=255;if(getenv("RACES"))assert(sscanf(getenv("RACES"),"%d-%d",&from,&to)==2&&from>=0&&to<256);
#if LATER
 float laterRate=getenv("LATER_WORTH")?atof(getenv("LATER_WORTH")):0;
#endif
 long moves=0;clock_t start=clock();
 // With TETRIS_ONLY, points are 1200 a Tetris, so the score by the NES rule (40, 100, 300, 1200) is added as a last column.
 printf(TETRIS_ONLY?"block,race,points,topped,tetrises,lines,pieces,nes\n":"block,race,points,topped,tetrises,lines,pieces\n");
 for(int j=atoi(argv[1]);j<=atoi(argv[2]);j++)for(int i=from;i<=to;i++){
  Pieces r={47319980+j*256+i};Board b={0};int h=RACE_H,nes=0;static const int rule[5]={0,40,100,300,1200};
#if PROMISE
  int need=0,odd=0;
#endif
  for(;h>0&&!b.finished;h--){
#if PROMISE
   if(h==RACE_H){need=PROMISE;odd=0;}
   int piece=promised(&r,h,&need,&odd);
#else
   int piece=nextPiece(&r);if(LASTI&&h==1)piece=0;
#endif
   Board before=b;struct timespec t0,t1;
   if(times)clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t0);
#if LATER
   laterWorth=h>PLAN?(h-PLAN)*laterRate:0;
#endif
#if PARTNER
   if(h>partnerLeft&&maxHeight(&b)>=partnerHeight){clock_t since=clock();b=partnerMove(b,piece,h);partnerTime+=clock()-since;partnerMoves++;}
   else
#endif
   b=decide(b,piece,h<PLAN?h:PLAN);moves++;nes+=rule[b.linesCleared-before.linesCleared];
   if(times){
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t1);
    fprintf(times,"%d,%d,%d,%d,%d,%.1f,%d,",j,i,h,piece,maxHeight(&before),(t1.tv_sec-t0.tv_sec)*1e6+(t1.tv_nsec-t0.tv_nsec)*1e-3,b.score-before.score);
    for(int y=20-maxHeight(&before);y<20;y++)fprintf(times,"%03x",before.rows[y]);
    fputc('\n',times);
   }
  }
  printf("%d,%d,%d,%d,%d,%d,%d",j,i,b.score,b.finished,b.tetrises,b.linesCleared,RACE_H-h);
  if(TETRIS_ONLY)printf(",%d",nes);else assert(CENTRED||nes==b.score);
  putchar('\n');fflush(stdout);
 }
#if PARTNER
 fprintf(stderr,"partner %.1f%% of moves, %.2f us each, ",100.*partnerMoves/moves,1e6*partnerTime/CLOCKS_PER_SEC/(partnerMoves+!partnerMoves));
#endif
#if ADAPTIVE
 fprintf(stderr,"%.2f %.2f %.2f looks/move at depths 1-3, ",(double)looks[0]/moves,(double)looks[1]/moves,(double)looks[2]/moves);
#endif
#if MEMO
 for(int d=0;d<3;d++)fprintf(stderr,"%.1f%% of %.2f known at depth %d, ",100.*known[d]/(asked[d]+!asked[d]),(double)asked[d]/moves,d);
#endif
#if PRUNER
 fprintf(stderr,"%.1f passes/move, ",(double)passes/moves);
#endif
 fprintf(stderr,"%.2f us/move, %.1f networks/move (search only), %ld moves\n",1e6*(clock()-start)/CLOCKS_PER_SEC/moves,(double)networkCalls/moves,moves);
}
#endif
