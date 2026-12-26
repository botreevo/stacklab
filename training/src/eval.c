#include "net.h"
#ifndef PLAY_H
#define PLAY_H 100
#endif
#ifndef RACE_H
#define RACE_H PLAY_H
#endif
_Static_assert(PLAY_H>=1 && PLAY_H<=CAP, "choose a playing horizon within the model cap");
static Net nets[64];static Table tab[64];static int count;static int reflect[64];
/* SYM=1 averages each network's value of a board and its mirror image, SYM=2 takes the larger.
   SYM=3 averages all networks for each orientation, then takes the larger average.
   A model path prefixed m: sees the mirror image (no effect with SYM=1 or 2). One prefixed b: sees both and takes the larger, for that network alone (SYM=0). One prefixed l: has its empty column on the left and is asked only the way round that puts the lower of the two edge columns there, and both ways, the larger, when they are level; r: is the same for one with its empty column on the right.
   CALIBRATED=1 first puts each network's value on the scale of real points (tools/cohort.py fits the file named by
   CALIBRATION: a line a network, its slope and then what to add at each knot of pieces left). MOST=1 takes the largest
   of the networks' values instead of their mean. */
#if SYM>3
#error "SYM=4 and 5 are training options; evaluate those networks with SYM=0 or 2"
#endif
// DELTA=2 plays the first CACHES networks from the trainer's caches (SPATIAL=1 only): the same values up to rounding.
static float network(const Board *b,int j,Cache *c){
#if DELTA==2
 if(j<CACHES){cacheAt=j;return cached(b,nets+j,c);}
#endif
 return forward(b,nets+j,tab+j,c);
}
#if WITHGEN
int gen_load(const char *);const float *gen_weights(int);
static int linesFor(const Board *,int);
#define WN genTrunk_
#define WH 16
#define WR 24
#define WD 64
#define WL .01f
#include "window.h"
static float generatorValue(const Board *b,int lines){
 float g[64],v=gen_weights(11)[0];const float *w=gen_weights(10);genTrunk_hidden(b->cols,b->rows,lines,g);
 for(int i=0;i<64;i++)v+=g[i]*w[2*i];
 return v*1000;
}
#endif
#if CALIBRATED
enum {Knots=9};static const int knot[Knots]={1,5,10,20,40,80,160,240,340};static float slope[64],shift[64][Knots],shiftAt[64][CAP+1];
static void readCalibration(void){
 FILE *f=fopen(getenv("CALIBRATION"),"r");assert(f);
 for(int j=0;j<count;j++){
  assert(fscanf(f,"%f",slope+j)==1);for(int k=0;k<Knots;k++)assert(fscanf(f,"%f",shift[j]+k)==1);
  for(int n=1;n<=CAP;n++){int k=0;while(k<Knots-2&&n>knot[k+1])k++;float t=(n-knot[k])/(float)(knot[k+1]-knot[k]);shiftAt[j][n]=shift[j][k]+t*(shift[j][k+1]-shift[j][k]);}
 }
 fclose(f);
}
#endif
#if (CALIBRATED||MOST)&&(SYM!=2||WITHGEN)
#error "calibrating and taking the largest are written for SYM=2"
#endif
#ifndef MOST
#define MOST 0
#endif
// LASTI=1 is the game whose last piece is always an I, and the player knows it: with one piece left a board is worth its best I
// landing, no network asked. LASTI=2 also works out the last two exactly. With more pieces left the network still expects an even deal.
#ifndef LASTI
#define LASTI 0
#endif
#if LASTI
#if RACE_H>PLAY_H || defined LINES
#error "LASTI needs a whole race within the plan"
#endif
static float knownEnd(const Board *b,int h){
 float sum=0;
 for(int p=0;p<(h==1?1:7);p++){
  Board a[MAXC];int n=choices(b,p,a);float top=0;
  for(int j=0;j<n;j++){float u=a[j].score-b->score+(h>1&&!a[j].finished?knownEnd(a+j,h-1):0);if(u>top)top=u;}
  sum+=top;
 }
 return h==1?sum:sum/7;
}
#endif
#if TEN
#ifndef RACE_CAP
#define RACE_CAP RACE_H
#endif
#include "ten.h"
#endif
// LATER=1, for races longer than the plan: a board is also worth its chance of surviving the plan, by the network's own survival
// output, times what the pieces after the plan are worth. race.c sets that once a move from the pieces left: LATER_WORTH in the
// environment is points a piece. Without it a death costs no more than the pieces within the plan.
#ifndef LATER
#define LATER 0
#endif
#if LATER
#if SYM||TEN||LASTI||WITHGEN||SPREAD||!SPATIAL||defined LINES
#error "LATER is written for one plain network"
#endif
static float laterWorth;
#endif
// LIFE=n: what a network trained with that price on dying (zen.c) was taught a game that ends with pieces left is worth.
#ifndef LIFE
#define LIFE 0
#endif
#if LIFE && (SYM||TEN||LASTI||WITHGEN||SPREAD||LATER||defined LINES)
#error "LIFE is written for one plain network"
#endif
#if GUESTS
#include "guests.h"
#endif
#if TEN // CLAIMCAP=1, for a network named with b: only: with 12 or more to come a claim of a ten over what is ever true counts as next to nothing, each way round by itself (app-luck/ten-ending-4/README.md)
static float underCap(float z,int n){
 static float most[CAP+1];static int on=-1;if(on<0){on=getenv("CLAIMCAP")!=0;static const double N[]={12,17,25,38,55,75,100},C[]={.15,.09,.055,.035,.0235,.0155,.0085};
  for(int k=0;k<=CAP;k++){most[k]=1e9;if(!on||k<12)continue;int i=0;while(i<5&&k>=N[i+1])i++;double a=(k-N[i])/(N[i+1]-N[i]);most[k]=(1-a)*log(C[i])+a*log(C[i+1])-log(12.25)+TENSHIFT;}}
 return z>most[n]?TENFLOOR:z;}
#else
#define underCap(z,n) (z)
#endif
#ifdef ONE_OF // of several networks only this one is asked, and a program that includes this file changes which
static int oneOf,oneMore; // oneMore=1: this one and the next, averaged
#endif
static float value(Board b,int h){
#if LIFE
 if(b.finished)return h>0?-LIFE:0;
#endif
#if TEN
 {float known;if(tenKnown(&b,h,&known))return TENPAY*known;}
#endif
#ifdef LINES // the game ends at this many lines instead, and h is only a guess at the pieces left
 if(b.linesCleared>=LINES)return 0;
 if(h<1)h=1;
#endif
 if(b.finished||!h)return 0;
#if LASTI
 if(h<=LASTI)return knownEnd(&b,h);
#endif
 b.horizon=h;double total=0;
#if SYM==3
 double other=0;
#endif
#if SYM
 Board m=flipped(b);
#else
 Board m; // the mirror image, only for a network that wants it
#endif
#ifdef ONE_OF
 for(int j=oneOf;j<=oneOf+oneMore;j++){Cache c;
#else
 for(int j=0;j<count;j++){Cache c;
#endif
#if !SYM
  if(reflect[j])m=flipped(b);
#endif
#if SYM==3
  total+=1000.f*network(reflect[j]?&m:&b,j,&c);
  other+=1000.f*network(reflect[j]?&b:&m,j,&c);
#elif SYM
  float v1=network(&b,j,&c),v2=network(&m,j,&c);
  float v=1000.f*(SYM==1?(v1+v2)/2:(v1>v2?v1:v2));
#if CALIBRATED
  v=slope[j]*v+shiftAt[j][h];
#endif
#ifdef SAW // lets a program that includes this file see each network's value
  SAW(j,v);
#endif
  if(!MOST)total+=v;else if(!j||v>total)total=v;
#else
  if(reflect[j]>2){int l=bitLength(b.cols[0]),r=bitLength(b.cols[9]);if(reflect[j]==4){int t=l;l=r;r=t;}float v1=l<=r?underCap(network(&b,j,&c),h):-1e9,v2=r<=l?underCap(network(&m,j,&c),h):-1e9,z=v1>v2?v1:v2;
#if TEN // held to what a chance can be before any average with another network
   z=z<TENFLOOR?TENFLOOR:z>TENSHIFT?TENSHIFT:z;
#endif
   total+=1000.f*z;}
  else if(reflect[j]==2){float v1=underCap(network(&b,j,&c),h),v2=underCap(network(&m,j,&c),h);total+=1000.f*(v1>v2?v1:v2);}
  else total+=1000.f*network(reflect[j]?&m:&b,j,&c);
#if LATER
  if(laterWorth)total+=laterWorth*probability(nets+j,&c);
#endif
#endif
 }
#if SYM==3
 if(other>total)total=other;
#endif
#if WITHGEN // the generator network (turbostack-gen's value.c, loaded from the file named by GENERATOR_NET) joins the average
 return (total+generatorValue(&b,linesFor(&b,h)))/(count+1);
#endif
#if TEN
#if GUESTS==2 // the guests alone
 return TENPAY*tenChance(guestsSay(&b)/guests);
#elif GUESTS
 return TENPAY*tenChance((total/1000+guestsSay(&b))/(count+guests));
#endif
#ifdef ONE_OF
 return TENPAY*tenChance(total/1000/(1+oneMore));
#endif
 return TENPAY*tenChance(total/count/1000);
#endif
 return MOST?total:total/count;
}
static Board play(Board b,int p,int h){
 Board a[MAXC];int n=choices(&b,p,a);if(!n){b.finished=1;return b;}
 int best=0;float v=-INFINITY;
 for(int j=0;j<n;j++){
  float u=(a[j].score-b.score)+value(a[j],h-1);
  if(u>v){v=u;best=j;}
 }
 return a[best];
}
static void setup(int argc,char **argv){
 initTables();initBasis();count=argc-2;
#if GUESTS
 guestsOpen();
#endif
#if WITHGEN
 assert(gen_load(getenv("GENERATOR_NET")));
 const float *w[10];for(int i=0;i<10;i++)w[i]=gen_weights(i);
 genTrunk_setup(w[0],w[1],w[2],w[3],w[4],w[5],w[6],w[7],w[8],w[9]);
#endif
 assert(count>0 && count<=64);
 for(int i=0;i<count;i++){
  const char *path=argv[i+2];
#ifdef TWOCLOCKS
  if(!strncmp(path,"x:",2)){otherClock[i]=1;path+=2;for(int n=0;n<=CAP;n++)clockAt(n,TWOCLOCKS,otherBasis[n]);}
#endif
  if(!strncmp(path,"m:",2)){reflect[i]=1;path+=2;}if(!strncmp(path,"b:",2)){reflect[i]=2;path+=2;}if(!strncmp(path,"l:",2)){reflect[i]=3;path+=2;}if(!strncmp(path,"r:",2)){reflect[i]=4;path+=2;}
  FILE*f=fopen(path,"rb");assert(f&&fread(nets+i,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);
  build(nets+i,tab+i);
 }
#if CALIBRATED
 readCalibration();
#endif
#if DELTA==2
 for(cacheAt=0;cacheAt<count&&cacheAt<CACHES;cacheAt++)tabulate(nets+cacheAt,tab+cacheAt);
 cacheAt=0;
#endif
}

#ifndef ONLYVAL
int main(int argc,char **argv){
 if(argc<3 || argc>66){fprintf(stderr,"usage: %s block model.bin [model.bin ...]\n",argv[0]);return 2;}
 setup(argc,argv);FILE *f=stdout;
 #if SWEEP
 enum {P=40, races=512, replacement=6829901, start=62819001, raceSeed=34567801};
#else
 enum {P=8, races=256, replacement=72689201, start=93172210, raceSeed=47319980};
#endif
  int j=atoi(argv[1]);assert(j>=0 && j<1000000);
 Pieces rng[P],rep={replacement+j};Board board[P]={0};
 for(int i=0;i<P;i++)rng[i].state=start+j*P+i;
 int points=0,quad=0,dead=0,rows=0;
 for(int t=-1000;t<2500;t++){
  int good[P],n=0;
  for(int i=0;i<P;i++){
   Board b=board[i],a=play(b,nextPiece(rng+i),PLAY_H);
   if(t>=0){points+=a.score-b.score;quad+=a.score-b.score==1200;dead+=a.finished;rows+=maxHeight(&b);}
   board[i]=a;if(!a.finished)good[n++]=i;
  }
  assert(n);
  for(int i=0;i<P;i++)if(board[i].finished)board[i]=board[good[(int)(uniform(&rep)*n)]];
  if(t>=0&&t%100==99){fprintf(f,"pop,%d,%d,%d,%d,%d\n",t,points,dead,quad,rows);points=dead=quad=rows=0;}
 }
 for(int i=0;i<races;i++){
  Pieces r={raceSeed+j*races+i};Board b={0};
  for(int h=RACE_H;h>0&&!b.finished;h--)b=play(b,nextPiece(&r),h<PLAY_H?h:PLAY_H);
  fprintf(f,"race,%d,%d,%d,%d,0\n",i,b.score,b.finished,b.tetrises);
 }
 fclose(f);
}


#endif
