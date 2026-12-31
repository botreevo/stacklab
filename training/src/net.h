// THREADS=n splits an update of the row-and-column trainer between n threads (compile with -fopenmp): see zen.c.
#ifndef THREADS
#define THREADS 1
#endif
#if THREADS>1
#define PERTHREAD _Thread_local
#include <omp.h>
static _Thread_local int me; // which thread this is
static int team(void){int n=omp_get_max_threads();return n<THREADS?n:THREADS;}
#else
enum {me=0};
#endif
#include "board.h"
#include <assert.h>
#ifndef SYM
#define SYM 0
#endif
#ifndef SPATIAL
#define SPATIAL 0
#endif
#ifndef DEEP // DEEP=n adds n convolutions to the row-and-column shape: see deep.h
#define DEEP 0
#endif
#ifndef SURVIVAL // weight of the survival output's loss. 0 trains on points alone.
#define SURVIVAL .1f
#endif
#ifndef BUMPS // BUMPS=0 tells the network the pieces left as one number, n/CAP, instead of 14 bumps on a log scale beside it
#define BUMPS 1
#endif
/* DIAL=n builds one network for every value of a life, from DIAL_LOW to DIAL_HIGH in points on the scale of both.c's
   price. The value takes the place of the clock: a board's horizon is a setting, 1 for the price played at, set by
   dialTo, and 2 to n+1 for n values evenly spread on a log scale, for training. tests/dial.c */
#ifndef DIAL
#define DIAL 0
#endif
/* CLOCKED=n beside DIAL adds a clock for the last n pieces of a race: horizons DIAL+2 to DIAL+1+n are 1 to n pieces left.
   Such a board is worth the points still to come, undiscounted, and dying costs only those. INPUTS=32 makes room for the
   clock's 16 inputs, on the scale of CLOCKSCALE. Under them the dial's own inputs show what the dial would play
   at there, a life worth CLOCKWORTH Tetrises for every piece left, so a widened dial begins by playing as before. */
#ifndef CLOCKED
#define CLOCKED 0
#endif
/* RACING=1 is for a clock that comes from a race network (selfprice's clocked:MODEL). Off the clock a board shows a full clock
   less a piece, not an empty one, so that both ways to play begin from what the race network knows. On the clock the dial's
   inputs are all 0, so training them can't change its play. And clock boards are met as
   races meet them: a finished race is followed by an empty board or one from ordinary play, with no random landings. */
#ifndef RACING
#define RACING 0
#endif
/* LINESLEFT=1 is for games that end at so many lines, as the TurboStack app's do at 130 (CAP=130). A board shows the lines left, 1 to CAP, beside a
   guess at the pieces left, floor((10 x lines left + 84 - its cells) / 4): 14 more bumps on a log scale of the lines, and four inputs for what is
   left over when they are divided by 4. That many less one, or 3 for none, can go in smaller clears without costing a Tetris.
   A board's horizon stands for both numbers (spot). tools/linesstart.py gives a network that counts pieces the new inputs with weights of 0. */
#ifndef LINESLEFT
#define LINESLEFT 0
#endif
#ifndef INPUTS
#define INPUTS (CLOCKED?32:LINESLEFT?34:16)
#endif
/* BUDGETS=n adds inputs for a budget of kind or unkind pieces (budget.h). A board's `budget` is a setting: 0 for none, 1 for
   the one played at, set by budgetTo, and 2 to n+1 for n budgets from -BUDGET_MAX to BUDGET_MAX, evenly spread on a log scale, for training.
   The inputs come after the clock's or dial's and are all 0 without a budget. readNet gives an older network weights of 0
   for them, so it begins by playing as before at every budget. tests/budget.c */
#ifndef BUDGETS
#define BUDGETS 0
#endif
/* TOLD=1, with NES=1, adds seven inputs for the piece dealt last, on which the odds of the next depend: all 0 if unknown.
   readNet gives an older network weights of 0 for them. tests/told.c */
#ifndef TOLD
#define TOLD 0
#endif
#if TOLD
#if NES!=1 || BUDGETS || !SPATIAL || DELTA!=2
#error "TOLD needs NES=1, SPATIAL=1 and DELTA=2, and no BUDGETS"
#endif
enum {Extra=7};
#define SETTINGS(b,x) do{memcpy(x,basis[(b)->horizon],sizeof basis[0]);memset((x)+INPUTS,0,Extra*sizeof *(x));if((b)->last)(x)[INPUTS+(b)->last-1]=1;}while(0)
#elif BUDGETS
#include "budget.h"
static float leaning[BUDGETS+2][Lean];static double budgetOf[BUDGETS+2];
static void budgetTo(double x){budgetOf[1]=x;budgetInputs(x,leaning[1]);}
static void initBudgets(void){for(int n=2;n<BUDGETS+2;n++){budgetOf[n]=budgetAt((2*(n-2)-(BUDGETS-1.))/(BUDGETS-1.));budgetInputs(budgetOf[n],leaning[n]);}}
enum {Extra=Lean};
#define SETTINGS(b,x) do{memcpy(x,basis[(b)->horizon],sizeof basis[0]);memcpy((x)+INPUTS,leaning[(b)->budget],sizeof leaning[0]);}while(0)
#else
enum {Extra=0};
#define SETTINGS(b,x) memcpy(x,basis[(b)->horizon],sizeof basis[0])
#endif
#ifndef CLOCKSCALE
#define CLOCKSCALE 340
#endif
#ifndef CLOCKWORTH
#define CLOCKWORTH .06
#endif
#ifndef DIAL_LOW
#define DIAL_LOW 1200*4e4
#endif
#ifndef DIAL_HIGH
#define DIAL_HIGH 1200*1.2e7
#endif
#if LINESLEFT
#if !SPATIAL || DIAL || CLOCKED || BUDGETS || TOLD || CAP!=130
#error "LINESLEFT needs SPATIAL=1 and CAP=130, without DIAL, CLOCKED, BUDGETS or TOLD"
#endif
enum {Fills=52,CLOCKS=CAP*Fills}; // up to 51 pieces' worth of cells
static int linesAt(int h){return (h-1)/Fills+1;}
static int spot(const Board *b,int lines){
 int cells=0;for(int j=0;j<10;j++)cells+=__builtin_popcount(b->cols[j]);
 int all=10*lines+84;return (lines-1)*Fills+all/4-(all-cells)/4+1; // all is over 90 and cells at most 200, so the last could go below 0 only with one line left
}
#else
#ifndef TANDEM
#define TANDEM 0
#endif
enum {CLOCKS=CAP+TANDEM}; // one more to say that the partner moves next: tandem.h
#endif
#ifndef COLUMNS // COLUMNS=n reads hand-made numbers about the board instead of filters: see columns.h
#define COLUMNS 0
#endif
#ifndef ATTENTION // ATTENTION=n with SPATIAL=1 lets the parts of the board look at each other, n times: see attention.h
#define ATTENTION 0
#endif
#if SPATIAL && ATTENTION
#include "attention.h"
#elif SPATIAL
#include "spatial.h"
#elif COLUMNS
#include "columns.h"
#else
#ifndef BANDROWS
#define BANDROWS 5
#endif
#if SLIDING
enum { H=WIDTH, Bits=9, Patterns=512, Bands=16, F=Bands*H+16+Extra };
#else
// Rows are summed in bands of BANDROWS. The same scale at any height lets shorter bands
// with equal weights reproduce taller ones.
_Static_assert(20%BANDROWS==0,"bands must tile the board");
enum { H=WIDTH, Bits=9, Patterns=512, Bands=20/BANDROWS, F=Bands*H+16+Extra };
#endif
#ifndef BANDSCALE
#define BANDSCALE .1f
#endif
typedef struct {float kernel[10][H],dense[F][H],out[H],win[H+1];} Net;
typedef struct {float x[F],h[H];} Cache;
typedef struct {float t[Patterns][H];} Table;
static struct {Net net,target,m,v;} s;

static Table online,slow;
// The clock inputs' scale. A network trained at one CAP can continue at a larger one with CLOCK=<old CAP>:
// its values up to the old CAP are unchanged, and longer clocks start as extrapolations.
#ifndef CLOCK
#define CLOCK CAP
#endif
static float basis[CAP+1+DIAL][16];
static float logit(const Net *net,const Cache *c){
  float z=net->win[H];
  for(int j=0;j<H;j++)z+=net->win[j]*c->h[j];
  return z;
}
static float act(float x) { return x > 0 ? x : .05f * x; }
static float deriv(float x) { return x > 0 ? 1 : .05f; }
// All binary receptive fields. Shared convolution, including bias.
static void build(const Net *net, Table *table) {
  for (int p = 0; p < Patterns; p++)
    for (int j = 0; j < H; j++) {
      float a = net->kernel[Bits][j];
      for (int i = 0; i < Bits; i++)
        if (p >> i & 1)
          a += net->kernel[i][j];
      table->t[p][j] = act(a);
    }
}
// Solid walls and floor, open ceiling.
static inline int row(const Board *b, int y) { return y == 20 ? 4095 : 2049 | (y < 0 ? 0 : b->rows[y] << 1); }
static inline int patch(int a, int b, int c, int j) {
  return ((a >> j) & 7) | (((b >> j) & 7) << 3) | (((c >> j) & 7) << 6);
}
static float forward(const Board *b, const Net *net, const Table *table, Cache *c) {
  if (b->finished)
    return 0;
  memset(c, 0, sizeof *c);
#if SLIDING
  float rows[20][H]={0};
#endif
  for (int y = 0; y < 20; y++) {
    int r = row(b, y - 1), m = row(b, y), t = row(b, y + 1);
#if SLIDING
    float *z=rows[y];
#else
    float *z = c->x + (y / BANDROWS) * H;
#endif
    for (int j = 0; j < 10; j++) {
      const float *w = table->t[patch(r, m, t, j)];
#pragma omp simd
      for (int k = 0; k < H; k++)
        z[k] += w[k];
    }
  }
#if SLIDING
  for(int a=0;a<Bands;a++){
#pragma omp simd
    for(int k=0;k<H;k++)
      c->x[a*H+k]=.1f*(rows[a][k]+rows[a+1][k]+rows[a+2][k]+rows[a+3][k]+rows[a+4][k]);
  }
  SETTINGS(b,c->x+Bands*H);
#else
  for (int i = 0; i < Bands * H; i++)
    c->x[i] *= BANDSCALE;
  SETTINGS(b,c->x+Bands*H);
#endif
  for (int i = 0; i < F; i++) {
#pragma omp simd
    for (int j = 0; j < H; j++)
      c->h[j] += c->x[i] * net->dense[i][j];
  }
  float v = 0;
#pragma omp simd reduction(+ : v)
  for (int j = 0; j < H; j++) {
    c->h[j] = act(c->h[j]);
    v += c->h[j] * net->out[j];
  }
  return v;
}
#if !SLIDING
// The sums for one board, kept so that a nearby board can be valued by its differences.
typedef struct {Board b;float h[H];} Base;
static void prepare(const Board *b,const Net *net,const Table *table,Base *z,Cache *c){
  z->b=*b;forward(b,net,table,c);
  memset(z->h,0,sizeof z->h);
  for(int i=0;i<F;i++)
#pragma omp simd
    for(int j=0;j<H;j++)z->h[j]+=c->x[i]*net->dense[i][j];
}
// Value b, which has the base's horizon, by the patches in which it differs from the base.
// Its hidden sums, before activation. For a board that is not finished.
static inline void shifted(const Base *z,const Board *b,const Net *net,const Table *table,float *h){
  float x[Bands][H];int used=0;
  memcpy(h,z->h,sizeof z->h);
  for(int y=0;y<20;y++){
    int r=row(b,y-1),m=row(b,y),t=row(b,y+1),r0=row(&z->b,y-1),m0=row(&z->b,y),t0=row(&z->b,y+1);
    if(r==r0&&m==m0&&t==t0)continue;
    int a=y/BANDROWS;
    if(!(used>>a&1)){used|=1<<a;memset(x[a],0,sizeof x[a]);}
    for(int j=0;j<10;j++){
      int p=patch(r0,m0,t0,j),q=patch(r,m,t,j);if(p==q)continue;
      const float *u=table->t[p],*v=table->t[q];
#pragma omp simd
      for(int k=0;k<H;k++)x[a][k]+=v[k]-u[k];
    }
  }
  for(int a=0;a<Bands;a++)if(used>>a&1)for(int k=0;k<H;k++){
    float d=x[a][k]*BANDSCALE;const float *w=net->dense[a*H+k];
#pragma omp simd
    for(int j=0;j<H;j++)h[j]+=d*w[j];
  }
}
static float nearby(const Base *z,const Board *b,const Net *net,const Table *table){
  if(b->finished)return 0;
  float h[H];shifted(z,b,net,table,h);
  float v=0;
#pragma omp simd reduction(+ : v)
  for(int j=0;j<H;j++)v+=act(h[j])*net->out[j];
  return v;
}
#endif
// Gradients for errors e in the value and d in the second output.
static void backBoth(Cache *c,float e,float d,Net *g,Table *dt,const Board *b){
  g->win[H]+=d;
  for(int j=0;j<H;j++){
    g->win[j]+=d*c->h[j];
    g->out[j]+=e*c->h[j];
    c->h[j]=(e*s.net.out[j]+d*s.net.win[j])*deriv(c->h[j]);
  }
  for (int i = 0; i < F; i++) {
    float grad = 0;
#pragma omp simd reduction(+ : grad)
    for (int j = 0; j < H; j++) {
      g->dense[i][j] += c->x[i] * c->h[j];
      grad += s.net.dense[i][j] * c->h[j];
    }
    c->x[i] = grad * BANDSCALE;
  }
  for (int y = 0; y < 20; y++) {
    int r = row(b, y - 1), m = row(b, y), t = row(b, y + 1);
#if SLIDING
    float z[H]={0};
    for(int a=y<4?0:y-4;a<=y && a<Bands;a++){
#pragma omp simd
      for(int k=0;k<H;k++)z[k]+=c->x[a*H+k];
    }
#else
    float *z = c->x + (y / BANDROWS) * H;
#endif
    for (int j = 0; j < 10; j++) {
      float *w = dt->t[patch(r, m, t, j)];
#pragma omp simd
      for (int k = 0; k < H; k++)
        w[k] += z[k];
    }
  }
}
static void back(Cache *c,float e,float label,Net *g,Table *dt,const Board *b){
  backBoth(c,e,SURVIVAL*(1.f/(1.f+expf(-logit(&s.net,c)))-label),g,dt,b);
}
#endif
static void clockAt(int n,int scale,float *x){ // the clock inputs with n pieces left, in a network with CLOCK=scale
 for(int j=0;j<14;j++){double d=j-13*log1p(n)/log1p(scale);x[j]=BUMPS?exp(-.5*d*d):0;}
 x[14]=n/(float)scale;x[15]=1;
}
static void clockInputs(int n,float *x){clockAt(n,CLOCK,x);}
#if DIAL
// The inputs for a price: its place on the dial from -1 to 1, 9 bumps along it, and 1.
static double dialPrice[DIAL+2];
static void dialInputs(double price,float *x){
 double u=2*log(price/(DIAL_LOW))/log((DIAL_HIGH)/(DIAL_LOW))-1;memset(x,0,16*sizeof *x);
 x[0]=u;for(int j=0;j<9;j++){double d=(u-(j-4)/4.)*4;x[1+j]=exp(-.5*d*d);}x[15]=1;
}
static void initBasis(void){
#if BUDGETS
 initBudgets();
#endif
#if CLOCKED
 for(int n=1;n<=CLOCKED;n++){float *x=basis[DIAL+1+n];dialInputs(fmin(DIAL_HIGH,fmax(DIAL_LOW,1200*CLOCKWORTH*n)),x);clockAt(n,CLOCKSCALE,x+16);}
#endif
#if CLOCKED && RACING
 for(int n=1;n<DIAL+2;n++)clockAt(CLOCKED-1,CLOCKSCALE,basis[n]+16);
 for(int n=1;n<=CLOCKED;n++)memset(basis[DIAL+1+n],0,16*sizeof(float));
#endif
 for(int n=2;n<DIAL+2;n++){dialPrice[n]=(DIAL_LOW)*pow((DIAL_HIGH)/(DIAL_LOW),(n-2)/(DIAL-1.));dialInputs(dialPrice[n],basis[n]);}
}
#else
static void initBasis(void){
#if BUDGETS
 initBudgets();
#endif
#if LINESLEFT
 for(int h=1;h<=CLOCKS;h++){
  int l=linesAt(h),n=(10*l+84)/4-(h-1)%Fills;float *x=basis[h];clockAt(n<1?1:n>340?340:n,340,x);
  for(int j=0;j<14;j++){double d=j-13*log1p(l)/log1p(CAP);x[16+j]=exp(-.5*d*d);}
  for(int j=0;j<4;j++)x[30+j]=l%4==j;
 }
#else
 for(int n=0;n<=CAP;n++)clockInputs(n,basis[n]);
#endif
}
#endif
#include <stddef.h>
// A network from a file, which may be from before the inputs of BUDGETS or TOLD. Those then begin at nothing.
static void readNet(const char *path,Net *net){
 FILE *f=fopen(path,"rb");assert(f);
#if BUDGETS || TOLD
 enum {New=Extra*sizeof net->dense[0],Before=offsetof(Net,dense)+sizeof net->dense-New,After=sizeof(Net)-Before-New};
 fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);
 if(size==(long)(sizeof(Net)-New)){memset(net,0,sizeof *net);assert(fread(net,Before,1,f)==1&&fread((char*)net+Before+New,After,1,f)==1&&fgetc(f)==EOF);fclose(f);return;}
#endif
 assert(fread(net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);
}
static float probability(const Net *net,const Cache *c){
  return 1.f/(1.f+expf(-logit(net,c)));
}
#ifndef RATE
#define RATE .0015f
#endif
static const float baseRate=RATE;
static float learningRate=RATE;
// Apply PARAM to every weight.
#define MATRIX(field,n,m) for(int i=0;i<(n);i++)for(int j=0;j<(m);j++)PARAM(field[i][j])
#if SPATIAL && ATTENTION
#define EACH_PARAM do{for(int i=0;i<Weights;i++)PARAM(all[i]);}while(0)
#elif SPATIAL
#if SEES
static float seenRate=1; // the new weights' learning rate, times the others'
#define EACH_SEEN {float r_=learningRate;learningRate*=seenRate;MATRIX(seen,Seen+1,UNITS);MATRIX(shown,UNITS,D);learningRate=r_;}
#else
#define EACH_SEEN
#endif
#define EACH_PARAM do{EACH_SEEN MATRIX(kernel,Bits+1,H);for(int l=0;l<DEEP;l++)MATRIX(conv[l],9*H+1,H);MATRIX(rows,10*H+1,R);MATRIX(cols,18*H+1,C);MATRIX(dense,F,D);\
 MATRIX(residual,D+1,D);for(int j=0;j<=D;j++){PARAM(out[j]);PARAM(win[j]);}}while(0)
#elif COLUMNS
#define EACH_PARAM do{MATRIX(dense,F,H);for(int j=0;j<H;j++){PARAM(out[j]);PARAM(win[j]);}PARAM(win[H]);}while(0)
#else
#define EACH_PARAM do{for(int j=0;j<H;j++){PARAM(out[j]);PARAM(win[j]);\
 for(int i=0;i<F;i++)PARAM(dense[i][j]);for(int i=0;i<10;i++)PARAM(kernel[i][j]);}PARAM(win[H]);}while(0)
#endif
// PLAINADAM=1 is Adam as published, with its bias correction and epsilon of 1e-8. adamStep counts optimiser steps.
#ifndef PLAINADAM
#define PLAINADAM 0
#endif
static long adamStep;static float correctM=1,correctV=1;
static void nextStep(void){adamStep++;correctM=1/(1-pow(.9,adamStep));correctV=1/(1-pow(.999,adamStep));}
static void step(float *x, float *m, float *v, float d) {
  *m = .9f * *m + .1f * d;
  *v = .999f * *v + .001f * d * d;
#if PLAINADAM
  *x -= learningRate * *m * correctM / (sqrtf(*v * correctV) + 1e-8f);
#else
  *x -= learningRate * *m / (sqrtf(*v) + 1e-6f);
#endif
}
#if !SPATIAL && !COLUMNS
// Accumulate gradients by patch before differentiating the shared filters.
static void kernelGradient(Net *g, const Table *dt) {
  for (int p = 0; p < Patterns; p++)
    for (int j = 0; j < H; j++) {
      float d = dt->t[p][j] * deriv(online.t[p][j]);
      g->kernel[Bits][j] += d;
      for (int i = 0; i < Bits; i++)
        if (p >> i & 1)
          g->kernel[i][j] += d;
    }
}
#endif
// Train only the dial's inputs and the risk output: selfprice's FREEZE=1. The rest gets no gradient, so it stays to the last bit.
static int onlyDial;
#if TOGETHER
#include "together.h"
#endif
static void update(Net *g){
#if TOGETHER
 together(g);
#endif
#if DIAL && SPATIAL
 if(onlyDial){static Net all;all=*g;memset(g,0,sizeof *g);memcpy(g->dense[Spatial],all.dense[Spatial],16*sizeof g->dense[0]);memcpy(g->win,all.win,sizeof g->win);}
#endif
 if(PLAINADAM)nextStep();
#if THREADS>1
 float *x=(float*)&s.net,*m=(float*)&s.m,*v=(float*)&s.v,*d=(float*)g;
#pragma omp parallel for num_threads(team()) schedule(static)
 for(int i=0;i<(int)(sizeof(Net)/sizeof(float));i++)step(x+i,m+i,v+i,d[i]);
 build(&s.net,&online);return;
#endif
#define PARAM(x) step(&s.net.x,&s.m.x,&s.v.x,g->x)
 EACH_PARAM;
#undef PARAM
 build(&s.net,&online);
}
// How far the target network moves towards the learner after each update.
#ifndef FOLLOW
#define FOLLOW .1f
#endif
static void ema(void){
#define PARAM(x) s.target.x+=(FOLLOW)*(s.net.x-s.target.x)
 EACH_PARAM;
#undef PARAM
 build(&s.target,&slow);
}
