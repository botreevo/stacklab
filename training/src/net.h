#include "board.h"
#include <assert.h>
#ifndef SYM
#define SYM 0
#endif
#if SLIDING
enum { H=WIDTH, Bits=9, Patterns=512, Bands=16, F=Bands*H+16 };
#else
enum { H=WIDTH, Bits=9, Patterns=512, F=4*H+16 };
#endif
typedef struct {float kernel[10][H],dense[F][H],out[H],win[H+1];} Net;
typedef struct {float x[F],h[H];} Cache;
typedef struct {float t[Patterns][H];} Table;
static struct {Net net,target,m,v;} s;
static const float baseRate=.0015f;
static float learningRate=.0015f;
static Table online,slow;
static float basis[CAP+1][16];
static void initBasis(void){
 for(int n=0;n<=CAP;n++){
  for(int j=0;j<14;j++){
   double d=j-13*log1p(n)/log1p(CAP);
   basis[n][j]=exp(-.5*d*d);
  }
  basis[n][14]=n/(float)CAP;basis[n][15]=1;
 }
}
static float logit(const Net *net,const Cache *c){
  float z=net->win[H];
  for(int j=0;j<H;j++)z+=net->win[j]*c->h[j];
  return z;
}
static float probability(const Net *net,const Cache *c){
  return 1.f/(1.f+expf(-logit(net,c)));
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
    float *z = c->x + (y / 5) * H;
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
  memcpy(c->x+Bands*H,basis[b->horizon],sizeof basis[0]);
#else
  for (int i = 0; i < 4 * H; i++)
    c->x[i] *= .1f;
  memcpy(c->x+4*H,basis[b->horizon],sizeof basis[0]);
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
static void back(Cache *c,float e,float label,Net *g,Table *dt,const Board *b){
  float d=.1f*(probability(&s.net,c)-label);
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
    c->x[i] = grad * .1f;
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
    float *z = c->x + (y / 5) * H;
#endif
    for (int j = 0; j < 10; j++) {
      float *w = dt->t[patch(r, m, t, j)];
#pragma omp simd
      for (int k = 0; k < H; k++)
        w[k] += z[k];
    }
  }
}
static void step(float *x, float *m, float *v, float d) {
  *m = .9f * *m + .1f * d;
  *v = .999f * *v + .001f * d * d;
  *x -= learningRate * *m / (sqrtf(*v) + 1e-6f);
}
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

static void update(Net *g){
#define PARAM(x) step(&s.net.x,&s.m.x,&s.v.x,g->x)
 for(int j=0;j<H;j++){
   PARAM(out[j]);PARAM(win[j]);
   for(int i=0;i<F;i++)PARAM(dense[i][j]);
   for(int i=0;i<10;i++)PARAM(kernel[i][j]);
 }
 PARAM(win[H]);
#undef PARAM
 build(&s.net,&online);
}
static void ema(void){
#define PARAM(x) s.target.x+=.1f*(s.net.x-s.target.x)
 for(int j=0;j<H;j++){
   PARAM(out[j]);PARAM(win[j]);
   for(int i=0;i<F;i++)PARAM(dense[i][j]);
   for(int i=0;i<10;i++)PARAM(kernel[i][j]);
 }
 PARAM(win[H]);
#undef PARAM
 build(&s.target,&slow);
}
