// Shared library for fitted.py: baseline self-play boards, child expansion and exact values.
// A board is 15 row masks, bottom row last. Live boards have five empty rows above those.
#include "../src/net.h"
enum { R=15 };
void setup(void){ initTables(); initBasis(); }

static Board unpack(const uint16_t *r){
  Board b={0};
  for(int i=0;i<R;i++){
    b.rows[i+5]=r[i];
    for(int j=0;j<10;j++) if(r[i]>>(9-j)&1) b.cols[j]|=1u<<(14-i);
  }
  return b;
}
static void pack(const Board *b, uint16_t *r){ for(int i=0;i<R;i++) r[i]=b->rows[i+5]; }

// ---- population ----
static Net gnet; static Table gtab;
static Board greedy(Board b,int piece,int future){
  Board c[MAXC]; int n=choices(&b,piece,c),best=0; float top=-INFINITY;
  if(!n){ b.finished=1; return b; }
  for(int i=0;i<n;i++){
    float v=c[i].score-b.score; Cache k;
    if(!c[i].finished && future){ c[i].horizon=future; v+=1000*forward(c+i,&gnet,&gtab,&k); }
    if(v>top){ top=v; best=i; }
  }
  return c[best];
}
// Rolling countdowns for one baseline, as in training. After warm-up, every `gap` rounds save each
// slot's board, and a copy after 1-4 random placements. Returns boards of each kind written.
int population(const char *model, unsigned seed, int want, int gap, uint16_t *normal, uint16_t *disrupted){
  enum { P=20, warm=400 };
  FILE *f=fopen(model,"rb"); assert(f && fread(&gnet,sizeof gnet,1,f)==1 && fgetc(f)==EOF); fclose(f);
  build(&gnet,&gtab);
  Board b[P]={0}; int phase[P]; Pieces s[P], rng={seed^0x5bd1e995u};
  for(int i=0;i<P;i++){ s[i].state=seed+11111111u*(i+1); phase[i]=CAP-i*CAP/P; }
  int n=0;
  for(int t=1;n<want;t++) for(int i=0;i<P;i++){
    b[i]=greedy(b[i],nextPiece(s+i),phase[i]-1);
    phase[i]=phase[i]==1?CAP:phase[i]-1;
    while(b[i].finished) b[i]=b[(int)(uniform(&rng)*P)];
    if(t<warm || t%gap || n==want) continue;
    pack(b+i,normal+n*R);
    for(;;){
      Board d=b[i]; int k=1+(int)(uniform(&rng)*4);
      while(k-- && !d.finished){
        Board c[MAXC]; int m=choices(&d,nextPiece(&rng),c);
        if(!m) d.finished=1; else d=c[(int)(uniform(&rng)*m)];
      }
      if(!d.finished){ pack(&d,disrupted+n*R); break; }
    }
    n++;
  }
  return n;
}

// ---- children: groups are board*7+piece ----
long expand(const uint16_t *boards,int n,long cap,uint16_t *child,float *reward,uint8_t *dead,int64_t *start){
  long k=0;
  for(int i=0;i<n;i++){
    Board b=unpack(boards+i*R);
    for(int p=0;p<7;p++){
      Board c[MAXC]; int m=choices(&b,p,c);
      start[i*7+p]=k;
      if(k+m>cap) return -1;
      for(int j=0;j<m;j++,k++){ pack(c+j,child+k*R); reward[k]=c[j].score; dead[k]=c[j].finished; }
    }
  }
  start[n*7]=k;
  return k;
}

// ---- exact optimal value, no network ----
typedef struct { uint64_t key; double v; } Slot;
typedef struct { Slot *t; uint64_t mask; } Memo;
static uint64_t hash(const Board *b,int n){
  uint64_t h=0x9e3779b97f4a7c15ull*n;
  for(int i=5;i<20;i+=3){
    h^=(uint64_t)b->rows[i]|(uint64_t)b->rows[i+1]<<16|(uint64_t)b->rows[i+2]<<32;
    h*=0xff51afd7ed558ccdull; h^=h>>32; h*=0xc4ceb9fe1a85ec53ull; h^=h>>29;
  }
  return h|1;
}
// Cells only ever fill a row, so a row missing more than 4n cells can't clear in n pieces.
static int hopeless(const Board *b,int n){
  for(int i=5;i<20;i++) if(10-__builtin_popcount(b->rows[i])<=4*n) return 0;
  return 1;
}
// Can this piece clear anything? Its cells in a row are one run, so a full row needs a gap of exactly
// that run. Ignores reachability, so it only ever says yes too often.
static int mayClear(const Board *b,int piece){
  for(int r=0;r<=FIRST[piece*4+3];r++){
    int g=GRIDS[piece*4+r];
    for(int k=0;k<4;k++){
      int run=g>>(12-4*k)&15; if(!run) continue;
      int len=__builtin_popcount(run), low=__builtin_ctz(run);
      for(int i=5;i<20;i++){
        int gap=1023^b->rows[i];
        if(__builtin_popcount(gap)!=len) continue;
        int at=__builtin_ctz(gap);
        if(gap>>at!=(1<<len)-1) continue;
        int ok=1; // the rest of the piece must fit too
        for(int q=0;q<4&&ok;q++){
          int cells=g>>(12-4*q)&15, y=i+q-k; if(!cells) continue;
          int sh=at-low, w=sh>=0?cells<<sh:cells>>-sh;
          if(y>19 || __builtin_popcount(w&1023)!=__builtin_popcount(cells) || (y>=0 && b->rows[y]&w)) ok=0;
        }
        if(ok) return 1;
      }
    }
  }
  return 0;
}
static double value(const Board *b,int n,Memo *m,int prune){
  if(!n || b->finished || (prune && hopeless(b,n))) return 0;
  Slot *s=NULL; uint64_t h=0;
  if(m && n>1){ h=hash(b,n); s=m->t+(h>>8&m->mask); if(s->key==h) return s->v; }
  double sum=0; Board c[MAXC];
  for(int p=0;p<7;p++){
    if(prune && n==1 && !mayClear(b,p)) continue;
    int k=choices(b,p,c); double top=0;
    for(int i=0;i<k;i++){
      double v=c[i].score-b->score+value(c+i,n-1,m,prune);
      if(v>top) top=v;
    }
    sum+=top;
  }
  sum/=7;
  if(s){ s->key=h; s->v=sum; }
  return sum;
}
// fast=0 disables the memo and the pruning, for checking them.
void exact(const uint16_t *boards,int count,int n,int fast,double *out){
  Memo m={NULL,(1u<<21)-1};
  if(fast){ m.t=calloc(m.mask+1,sizeof(Slot)); assert(m.t); }
  for(int i=0;i<count;i++){ Board b=unpack(boards+i*R); out[i]=value(&b,n,fast?&m:NULL,fast); }
  free(m.t);
}

// ---- fast inference. Patches run top row to bottom over all 20 rows, 10 per row. ----
static void patchRow(const uint16_t *r,int16_t *out){
  int m[22]; m[0]=2049; m[21]=4095;
  for(int i=0;i<20;i++) m[i+1]=2049|(i<5?0:r[i-5]<<1);
  for(int i=0;i<20;i++) for(int j=0;j<10;j++) out[i*10+j]=patch(m[i],m[i+1],m[i+2],j);
}
void patches(const uint16_t *b,long n,int16_t *out){ for(long i=0;i<n;i++) patchRow(b+i*R,out+i*200); }
static inline void addmul(float *restrict y,const float *restrict w,float x,int n){
#pragma omp simd
  for(int k=0;k<n;k++) y[k]+=x*w[k];
}
static float head(const float *x,int nx,const float *a,const float *ab,const float *b,float bb,int h){
  float z[256]; memcpy(z,ab,h*sizeof *z);
  for(int i=0;i<nx;i++) addmul(z,a+i*h,x[i],h);
  float v=bb;
#pragma omp simd reduction(+:v)
  for(int k=0;k<h;k++) v+=b[k]*(z[k]>0?z[k]:.05f*z[k]);
  return v;
}
// Weight matrices are input-major.
void bands(const uint16_t *b,long n,int w,const float *t,const float *a,const float *ab,const float *o,float ob,float *out){
  for(long i=0;i<n;i++){
    int16_t p[200]; patchRow(b+i*R,p); float x[4*256]={0};
    for(int k=0;k<200;k++) addmul(x+k/50*w,t+p[k]*w,.1f,w);
    out[i]=head(x,4*w,a,ab,o,ob,w);
  }
}
void position(const uint16_t *b,long n,const float *t,const float *r,const float *rb,const float *c,const float *cb,
              const float *a,const float *ab,const float *o,float ob,float *out){
  for(long i=0;i<n;i++){
    int16_t p[200]; patchRow(b+i*R,p); float x[15*24+10*16];
    float *y=x+15*24;
    for(int j=0;j<10;j++) memcpy(y+j*16,cb,16*sizeof(float));
    for(int u=0;u<15;u++){
      memcpy(x+u*24,rb,24*sizeof(float));
      for(int j=0;j<10;j++){
        const float *q=t+p[50+u*10+j]*16;
        for(int k=0;k<16;k++){ addmul(x+u*24,r+(j*16+k)*24,q[k],24); addmul(y+j*16,c+(u*16+k)*16,q[k],16); }
      }
    }
    for(int k=0;k<15*24+160;k++) x[k]=x[k]>0?x[k]:.05f*x[k];
    out[i]=head(x,520,a,ab,o,ob,64);
  }
}

// The trainer's own forward pass on a saved baseline, to check the port against.
void original(const char *model,const uint16_t *b,long n,int horizon,float *out){
  FILE *f=fopen(model,"rb"); assert(f && fread(&gnet,sizeof gnet,1,f)==1); fclose(f); build(&gnet,&gtab);
  for(long i=0;i<n;i++){ Board x=unpack(b+i*R); x.horizon=horizon; Cache k; out[i]=1000*forward(&x,&gnet,&gtab,&k); }
}
