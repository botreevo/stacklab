// Fit a student network to a teacher's values of every landing, on boards from teacher and student
// play, then race it. Fresh boards every step, so there is nothing to overfit.
// usage: distil SHAPE SEED STEPS TEACHER.weights [out.bin]     distil teacher 0 0 TEACHER.weights races the teacher
// STEPS may be a budget such as 600s: training CPU seconds, not counting races. Use one thread for that.
// SHAPE is as in shapes.py, for example c3x16/r24c16/d64 or c3x32/bands/d32.
#define _GNU_SOURCE
#include "../src/board.h"
#include <assert.h>
#include <math.h>
#include <omp.h>
#include <time.h>
#ifndef RACE_H
#define RACE_H 340
#endif
int gen_load(const char *); float gen_value(const uint32_t *,const uint16_t *,int);
enum { R=15, Batch=64, Slots=4096, MaxParams=1<<20, LEFTOVER=4*RACE_H>1300?4*RACE_H-1300:0 };
static double cpu(void){ struct timespec t; clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t); return t.tv_sec+1e-9*t.tv_nsec; }
static double now(void){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec+1e-9*t.tv_nsec; }
// Pieces left as lines left in a 130-line game, the teacher's own input. Same mapping as src/race.c.
static int linesLeft(const Board *b,int n){
  int c=4*n-LEFTOVER; for(int i=0;i<20;i++) c+=__builtin_popcount(b->rows[i]);
  c/=10; return c>130?130:c<1?1:c;
}
static float teach(const Board *b,int n){ return b->finished||!n?0:.001f*gen_value(b->cols,b->rows,linesLeft(b,n)); }

// ---- network: optional convolutions, one summary, dense layers ----
static int nc,ck[4],cn[4],sumKind,rn,qn,nd,dw[4],size0; // sumKind 0 rows/columns, 1 flat, 2 per-row sums, 3 five-row bands
static int oc[4],or_,oq,od[4],oo,np; // parameter offsets. Each layer's matrix is input-major, then its biases.
static float basis[131][16];
static int nl,lo[12],li[12],ln[12]; // every layer: offset, inputs, outputs
static int layer(int in,int out){ int o=np; lo[nl]=o; li[nl]=in; ln[nl++]=out; np+=(in+1)*out; assert(np<=MaxParams); return o; }
static void parse(const char *s){
  char a[64]="",m[64],d[64]; if(*s=='/') assert(sscanf(s,"/%63[^/]/%63s",m,d)==2); else assert(sscanf(s,"%63[^/]/%63[^/]/%63s",a,m,d)==3);
  for(char *p=a;*p;){ int n; assert(sscanf(p,"c%dx%d%n",ck+nc,cn+nc,&n)==2); nc++; p+=n; if(*p==',')p++; }
  int c=1; for(int i=0;i<nc;i++){ oc[i]=layer(i?ck[i]*ck[i]*c:ck[i]*ck[i],cn[i]); c=cn[i]; }
  if(!strcmp(m,"flat")){ sumKind=1; size0=150*c; }
  else if(!strcmp(m,"sums")){ sumKind=2; size0=15*c; }
  else if(!strcmp(m,"bands")){ sumKind=3; size0=3*c; }
  else{ char *p=m; int n; if(sscanf(p,"r%d%n",&rn,&n)==1) p+=n; if(sscanf(p,"c%d%n",&qn,&n)==1) p+=n; assert(!*p&&rn+qn); size0=15*rn+10*qn;
    if(rn) or_=layer(10*c,rn); if(qn) oq=layer(15*c,qn); }
  int in=size0+16; for(char *p=d;*p;){ int n; assert(sscanf(p,"d%d%n",dw+nd,&n)==1); p+=n; od[nd]=layer(in,dw[nd]); in=dw[nd++]; }
  oo=layer(in,1);
  for(int n=0;n<=130;n++){ for(int j=0;j<14;j++){ double x=j-13*log1p(n)/log1p(130); basis[n][j]=exp(-.5*x*x); } basis[n][14]=n/130.f; basis[n][15]=1; }
}
typedef struct { float x[4][150*64], s[150*64+16], h[4][256]; int16_t cell[150]; } Act;
#ifdef TEST // linear, so that finite differences are exact and only wiring mistakes show
static inline float act(float x){ return .7f*x; }
static inline float slope(float x){ (void)x; return .7f; }
#else
static inline float act(float x){ return x>0?x:.05f*x; }
static inline float slope(float x){ return x>0?1:.05f; }
#endif
 // act keeps the sign, so this works on outputs too
// Fixed sizes compile to a few vector instructions, which matters: most calls are this short.
#define SIZES(F) switch(n){ case 8:F(8) break; case 16:F(16) break; case 24:F(24) break; case 32:F(32) break; case 48:F(48) break; case 64:F(64) break; default:F(n) }
static inline __attribute__((always_inline)) void add(float *restrict y,const float *restrict w,float x,int n){
#define ADD(N) _Pragma("omp simd") for(int k=0;k<N;k++) y[k]+=x*w[k];
  SIZES(ADD)
}
static inline __attribute__((always_inline)) float dot(const float *restrict y,const float *restrict w,int n){ float v=0;
#define DOT(N) _Pragma("omp simd reduction(+:v)") for(int k=0;k<N;k++) v+=y[k]*w[k];
  SIZES(DOT)
  return v; }
typedef float V8 __attribute__((vector_size(32),aligned(4)));
// y += x W for an input-major W. Sums stay in registers, in two sets, so no step waits on a store.
#define GEMV(N) { V8 a[2][(N)/8]={{{0}}}; int i=0; \
  for(;i+1<in;i+=2) for(int k=0;k<(N)/8;k++){ a[0][k]+=x[i]*((const V8*)(W+i*(N)))[k]; a[1][k]+=x[i+1]*((const V8*)(W+(i+1)*(N)))[k]; } \
  for(;i<in;i++) for(int k=0;k<(N)/8;k++) a[0][k]+=x[i]*((const V8*)(W+i*(N)))[k]; \
  for(int k=0;k<(N)/8;k++) ((V8*)y)[k]+=a[0][k]+a[1][k]; }
static void gemv(float *restrict y,const float *restrict W,const float *restrict x,int in,int n){
  switch(n){ case 8: GEMV(8) break; case 16: GEMV(16) break; case 24: GEMV(24) break; case 32: GEMV(32) break; case 48: GEMV(48) break; case 64: GEMV(64) break;
    default: for(int i=0;i<in;i++) add(y,W+i*n,x[i],n); }
}
// First layer: walls and floor solid, open above. A K-wide patch starts one up and one left. Tables hold
// the response to every pattern: one of 512 for 3x3, two halves of 256 for 4x4.
typedef struct { float t[2][512][64]; } Table;
static void tabulate(const float *P,Table *T){
  if(!nc) return; int k=ck[0],n=cn[0],half=k==4?8:9; const float *w=P+oc[0],*b=w+k*k*n;
  for(int h=0;h<(k==4?2:1);h++) for(int p=0;p<1<<half;p++){
    float *t=T->t[h][p]; if(h) memset(t,0,n*sizeof *t); else memcpy(t,b,n*sizeof *t);
    for(int i=0;i<half;i++) if(p>>i&1) add(t,w+(h*8+i)*n,1,n);
  }
}
static void walls(const Board *b,int *m){ for(int i=-1;i<17;i++) m[i+1]=i<0?1<<12|3:i>=15?0x3fff:(int)b->rows[i+5]<<2|1<<12|3; }
static inline int bits(int m,int j,int k){ // k cells from column j-1, leftmost cell in the lowest bit
  int v=0; for(int i=0;i<k;i++) v|=(m>>(12-j-i)&1)<<i; return v; }
static float forward(const float *P,const Table *T,const Board *b,int lines,Act *a){
  int c=1; const float *top;
  if(nc){
    int m[18],k=ck[0],n=c=cn[0]; walls(b,m);
    for(int i=0;i<15;i++) for(int j=0;j<10;j++){
      int p=0; for(int q=0;q<k;q++) p|=bits(m[i+q],j,k)<<q*k;
      float *y=a->x[0]+(i*10+j)*n; a->cell[i*10+j]=p;
      const float *t=T->t[0][k==4?p&255:p],*u=T->t[1][p>>8&255];
      if(k==4){
#pragma omp simd
        for(int z=0;z<n;z++) y[z]=act(t[z]+u[z]);
      }else for(int z=0;z<n;z++) y[z]=act(t[z]);
    }
    for(int l=1;l<nc;l++){
      int K=ck[l],N=cn[l]; const float *w=P+oc[l],*bias=w+K*K*c*N;
      for(int i=0;i<15;i++) for(int j=0;j<10;j++){
        float y[64]; memcpy(y,bias,N*sizeof *y);
        for(int q=0;q<K;q++) for(int r=0;r<K;r++){ int ii=i+q-1,jj=j+r-1; if(ii<0||jj<0||ii>=15||jj>=10) continue;
          const float *x=a->x[l-1]+(ii*10+jj)*c; gemv(y,w+(q*K+r)*c*N,x,c,N); }
        for(int z=0;z<N;z++) a->x[l][(i*10+j)*N+z]=act(y[z]);
      }
      c=N;
    }
    top=a->x[nc-1];
  }else{ for(int i=0;i<15;i++) for(int j=0;j<10;j++) a->x[0][i*10+j]=b->rows[i+5]>>(9-j)&1; top=a->x[0]; }
  float *s=a->s;
  if(sumKind==1) memcpy(s,top,size0*sizeof *s);
  else if(sumKind){ memset(s,0,size0*sizeof *s); int g=sumKind==2?1:5; float f=sumKind==2?.3f:.1f; for(int i=0;i<150;i++) add(s+i/10/g*c,top+i*c,f,c); }
  else{
    float *u=s+15*rn;
    if(rn) for(int i=0;i<15;i++) memcpy(s+i*rn,P+or_+10*c*rn,rn*sizeof *s);
    if(qn) for(int j=0;j<10;j++) memcpy(u+j*qn,P+oq+15*c*qn,qn*sizeof *s);
    if(rn) for(int i=0;i<15;i++) gemv(s+i*rn,P+or_,top+i*10*c,10*c,rn);
    if(qn) for(int j=0;j<10;j++){ float col[15*64]; for(int i=0;i<15;i++) memcpy(col+i*c,top+(i*10+j)*c,c*sizeof *col); gemv(u+j*qn,P+oq,col,15*c,qn); }
    for(int i=0;i<size0;i++) s[i]=act(s[i]);
  }
  memcpy(s+size0,basis[lines],sizeof basis[0]);
  const float *in=s; int n=size0+16;
  for(int l=0;l<nd;l++){ float *h=a->h[l]; const float *w=P+od[l]; memcpy(h,w+n*dw[l],dw[l]*sizeof *h);
    gemv(h,w,in,n,dw[l]); for(int i=0;i<dw[l];i++) h[i]=act(h[i]); in=h; n=dw[l]; }
  return .205f*lines+P[oo+n]+dot(in,P+oo,n); // about 205 points a line, so only the difference is learned
}
// The backward pass works on output-major copies, so each step is a few long vector additions.
static float Q_[MaxParams];
static void flipTo(const float *P,float *Q){ for(int l=0;l<nl;l++){ int in=li[l],n=ln[l]; const float *p=P+lo[l]; float *q=Q+lo[l];
  for(int i=0;i<in;i++) for(int k=0;k<n;k++) q[k*in+i]=p[i*n+k]; memcpy(q+in*n,p+in*n,n*sizeof *q); } }
static void flipBack(const float *Q,float *P){ for(int l=0;l<nl;l++){ int in=li[l],n=ln[l]; const float *q=Q+lo[l]; float *p=P+lo[l];
  for(int i=0;i<in;i++) for(int k=0;k<n;k++) p[i*n+k]=q[k*in+i]; memcpy(p+in*n,q+in*n,n*sizeof *q); } }
// One layer at offset o: g is the gradient at its n outputs, x its inputs. Adds to G, and to dx if given.
static void back1(int o,int in,int n,const float *restrict g,const float *restrict x,float *restrict G,float *restrict dx){
  const float *restrict W=Q_+o; float *restrict H=G+o;
  for(int k=0;k<n;k++){ float e=g[k];
#pragma omp simd
    for(int i=0;i<in;i++) H[k*in+i]+=e*x[i];
    H[in*n+k]+=e; }
  if(dx) for(int k=0;k<n;k+=4){ float a=g[k],b=k+1<n?g[k+1]:0,c=k+2<n?g[k+2]:0,d=k+3<n?g[k+3]:0;
    const float *w0=W+k*in,*w1=k+1<n?w0+in:w0,*w2=k+2<n?w0+2*in:w0,*w3=k+3<n?w0+3*in:w0;
#pragma omp simd
    for(int i=0;i<in;i++) dx[i]+=a*w0[i]+b*w1[i]+c*w2[i]+d*w3[i]; }
}
// Adds e times the gradient of the output to G, which is output-major. Needs flipTo(P,Q_) first.
static void backward(Act *a,float e,float *G){
  float g[256],b1[150*64+16],b2[150*64+16],*next=b1,*prev=b2; int c=nc?cn[nc-1]:1,n=nd?dw[nd-1]:size0+16;
  memset(next,0,n*sizeof *next); back1(oo,n,1,&e,nd?a->h[nd-1]:a->s,G,next);
  for(int l=nd-1;l>=0;l--){
    int w=dw[l]; for(int i=0;i<w;i++) g[i]=next[i]*slope(a->h[l][i]);
    n=l?dw[l-1]:size0+16; memset(prev,0,n*sizeof *prev); back1(od[l],n,w,g,l?a->h[l-1]:a->s,G,prev);
    float *t=next; next=prev; prev=t;
  }
  float *d=prev; const float *top=a->x[nc?nc-1:0]; memset(d,0,150*c*sizeof *d);
  if(sumKind==1){ d=next; }
  else if(sumKind){ int q=sumKind==2?1:5; float f=sumKind==2?.3f:.1f; for(int i=0;i<150;i++) add(d+i*c,next+i/10/q*c,f,c); }
  else{
    for(int i=0;i<size0;i++) next[i]*=slope(a->s[i]);
    float *u=next+15*rn;
    if(rn) for(int i=0;i<15;i++) back1(or_,10*c,rn,next+i*rn,top+i*10*c,G,nc?d+i*10*c:NULL);
    if(qn) for(int j=0;j<10;j++){ float col[15*64],dc[15*64]={0}; for(int i=0;i<15;i++) memcpy(col+i*c,top+(i*10+j)*c,c*sizeof *col);
      back1(oq,15*c,qn,u+j*qn,col,G,nc?dc:NULL); if(nc) for(int i=0;i<15;i++) add(d+(i*10+j)*c,dc+i*c,1,c); }
  }
  for(int l=nc-1;l>0;l--){
    int K=ck[l],N=cn[l]; c=cn[l-1]; float *e2=d==b1?b2:b1; memset(e2,0,150*c*sizeof *e2);
    for(int i=0;i<15;i++) for(int j=0;j<10;j++){
      float y[64],x[16*64],dx[16*64]; int in=K*K*c; for(int z=0;z<N;z++) y[z]=d[(i*10+j)*N+z]*slope(a->x[l][(i*10+j)*N+z]);
      memset(dx,0,in*sizeof *dx); memset(x,0,in*sizeof *x);
      for(int q=0;q<K;q++) for(int r=0;r<K;r++){ int ii=i+q-1,jj=j+r-1; if(ii>=0&&jj>=0&&ii<15&&jj<10) memcpy(x+(q*K+r)*c,a->x[l-1]+(ii*10+jj)*c,c*sizeof *x); }
      back1(oc[l],in,N,y,x,G,dx);
      for(int q=0;q<K;q++) for(int r=0;r<K;r++){ int ii=i+q-1,jj=j+r-1; if(ii>=0&&jj>=0&&ii<15&&jj<10) add(e2+(ii*10+jj)*c,dx+(q*K+r)*c,1,c); }
    }
    d=e2;
  }
  if(nc){ int K=ck[0],N=cn[0],in=K*K; float *w=G+oc[0],t[17][64]; memset(t,0,sizeof t);
    for(int i=0;i<150;i++){ float y[64]; for(int z=0;z<N;z++) y[z]=d[i*N+z]*slope(a->x[0][i*N+z]);
      add(t[in],y,1,N); for(int p=(uint16_t)a->cell[i];p;p&=p-1) add(t[__builtin_ctz(p)],y,1,N); }
    for(int z=0;z<N;z++){ for(int q=0;q<in;q++) w[z*in+q]+=t[q][z]; w[in*N+z]+=t[in][z]; } }
}

// ---- play ----
typedef struct { Board b; int n; Pieces p; int by; } Slot; // by: 0 teacher, 1 teacher with random moves, 2 student
static float P_[MaxParams]; static Table T_; static int teacherOnly;
static float value(const Board *b,int n){ static _Thread_local Act a; return b->finished||!n?0:teacherOnly?teach(b,n):forward(P_,&T_,b,linesLeft(b,n),&a); }
static double moveTime; // CPU microseconds a move in the last race
static void race(int first,int last,double *mean,double *se,double *tops,double *quads,const char *csv){
  long moves=0; double c0=cpu(); int N=(last-first+1)*256; double *s=malloc(N*sizeof *s); double t=0,d=0,q=0,v=0; tabulate(P_,&T_);
#pragma omp parallel for schedule(dynamic,4) reduction(+:t,d,q,moves)
  for(int g=0;g<N;g++){
    Pieces r={47319980u+first*256+g}; Board b={0};
    for(int h=RACE_H;h>0&&!b.finished;h--){ moves++;
      Board c[MAXC]; int n=choices(&b,nextPiece(&r),c),best=0; if(!n){ b.finished=1; break; }
      float top=-INFINITY; for(int i=0;i<n;i++){ float u=.001f*(c[i].score-b.score)+value(c+i,h-1); if(u>top){ top=u; best=i; } }
      b=c[best];
    }
    s[g]=b.score; t+=b.score; d+=b.finished; q+=b.tetrises;
  }
  t/=N; for(int g=0;g<N;g++) v+=(s[g]-t)*(s[g]-t);
  *mean=t; *se=sqrt(v/N/(N-1)); *tops=d/N; *quads=q/N; moveTime=1e6*(cpu()-c0)/moves;
  if(csv){ FILE *f=fopen(csv,"w"); fprintf(f,"block,race,points\n"); for(int g=0;g<N;g++) fprintf(f,"%d,%d,%.0f\n",first+g/256,g%256,s[g]); fclose(f); }
  free(s);
}
#ifndef TEST
int main(int argc,char **argv){
  assert(argc>=5); initTables(); assert(gen_load(argv[4])); double m,se,d,q,t0=now();
  if(!strcmp(argv[1],"teacher")){ teacherOnly=1; race(0,3,&m,&se,&d,&q,argc>5?argv[5]:NULL); printf("teacher %.0f +- %.0f topped %.3f tetrises %.1f, %.0f s\n",m,se,d,q,now()-t0); return 0; }
  parse(argv[1]); unsigned seed=atoi(argv[2]); int steps=atoi(argv[3]); double budget=strchr(argv[3],'s')?steps:0,spent=0; if(budget) steps=1<<30; int marks=budget?4:10; Pieces g={seed*7919u+17};
  { int o[16],in[16],out[16],k=0,c=1;
    for(int i=0;i<nc;i++){ o[k]=oc[i]; in[k]=ck[i]*ck[i]*c; out[k++]=c=cn[i]; }
    if(rn){ o[k]=or_; in[k]=10*c; out[k++]=rn; } if(qn){ o[k]=oq; in[k]=15*c; out[k++]=qn; }
    int n=size0+16; for(int i=0;i<nd;i++){ o[k]=od[i]; in[k]=n; out[k++]=n=dw[i]; }
    for(int i=0;i<k;i++) for(int j=0;j<in[i]*out[i];j++) P_[o[i]+j]=(2*uniform(&g)-1)*sqrt(1./in[i]); }
  static Slot slot[Slots]; static float M[MaxParams],V[MaxParams],D[MaxParams]; int threads=omp_get_max_threads(); float *G=calloc((size_t)threads*np,sizeof *G); Act *acts=malloc(sizeof(Act)*200*threads); assert(G&&acts);
  for(int i=0;i<Slots;i++) slot[i]=(Slot){.n=1+(int)(uniform(&g)*RACE_H),.p={seed*100003u+7*i+1},.by=(int[]){0,1,2,2}[i%4]};
  printf("%s seed %d, %d weights, %d threads\n",argv[1],seed,np,threads); fflush(stdout);
  double lc=0,ll=0,lr_=0; long count=0; int mark=0; // centred error, level error, regret (all against the teacher)
  float done=0;
  for(int step=1;step<=steps&&done<1;step++){ double c0=cpu();
    tabulate(P_,&T_); flipTo(P_,Q_); memset(G,0,(size_t)threads*np*sizeof *G);
#pragma omp parallel for schedule(static) reduction(+:lc,ll,lr_,count)
    for(int j=0;j<Batch;j++){
      Slot *s=slot+((long)step*Batch+j*61)%Slots; Act *a=acts+omp_get_thread_num()*200; float y[MAXC],e[MAXC],w[MAXC],*Gt=G+(size_t)omp_get_thread_num()*np;
      Board c[MAXC]; int piece=nextPiece(&s->p),n=choices(&s->b,piece,c),bt=0,bs=0; double W=0,mean=0; float ut=-INFINITY,us=-INFINITY,ub=0;
      assert(n<=200);
      if(n){
        for(int i=0;i<n;i++){
          float r=.001f*(c[i].score-s->b.score); w[i]=0; y[i]=e[i]=0;
          if(!c[i].finished&&s->n>1){ y[i]=teach(c+i,s->n-1); e[i]=forward(P_,&T_,c+i,linesLeft(c+i,s->n-1),a+i)-y[i]; w[i]=1; }
          float u=r+y[i]; if(u>ut){ ut=u; bt=i; } if(u+e[i]>us){ us=u+e[i]; bs=i; ub=u; }
        }
        // Placements near the teacher's best matter most: a mistake there is what changes the move.
        for(int i=0;i<n;i++) if(w[i]>0){ float u=.001f*(c[i].score-s->b.score)+y[i]; w[i]=.05f+expf((u-ut)/.3f); W+=w[i]; mean+=w[i]*e[i]; }
        if(W>0){ mean/=W; for(int i=0;i<n;i++) if(w[i]>0){ float z=e[i]-mean; lc+=w[i]/W*z*z;
          float keep=w[i]>.25f?1:w[i]/.25f; // unimportant placements are sampled, and weighted up to match
          if(uniform(&s->p)<keep) backward(a+i,(float)(w[i]/W*(z+.1*mean)/Batch/keep),Gt); } ll+=mean*mean; }
        lr_+=ut-ub; count++;
      }
      Pieces *p=&s->p; int k=s->by==2?bs:bt; if(s->by==1&&uniform(p)<.05) k=(int)(uniform(p)*n);
      if(!n||c[k].finished||--s->n==0){ s->b=(Board){0}; s->n=RACE_H; } else{ s->b=c[k]; }
    }
    for(int t=1;t<threads;t++) for(int i=0;i<np;i++) G[i]+=G[(size_t)t*np+i];
    flipBack(G,D);
    float lr=.002f*(step<500?step/500.f:1)*(.02f+.98f*.5f*(1+cosf((float)M_PI*done))),m1=1/(1-powf(.9f,step)),v1=1/(1-powf(.999f,step));
#pragma omp simd
    for(int i=0;i<np;i++){ float d=D[i]; M[i]=.9f*M[i]+.1f*d; V[i]=.999f*V[i]+.001f*d*d; P_[i]-=lr*M[i]*m1/(sqrtf(V[i]*v1)+1e-8f); }
    spent+=cpu()-c0; done=budget?fminf(1,spent/budget):(float)step/steps;
    if((int)(done*marks)>mark){ mark=done*marks; double t=now();
      race(0,mark==marks?3:0,&m,&se,&d,&q,NULL);
      printf("step %d %.0fs centred %.1f level %.1f regret %.2f | race %.0f +- %.0f topped %.3f tetrises %.1f, %.0f us/move, %.0f ms/step\n",step,t-t0,1000*sqrt(lc/count),1000*sqrt(ll/count),1000*lr_/count,m,se,d,q,moveTime,1000*spent/step);
      fflush(stdout); lc=ll=lr_=count=0; }
  }
  if(argc>5){ FILE *f=fopen(argv[5],"wb"); fwrite(P_,sizeof *P_,np,f); fclose(f); char n[512]; snprintf(n,sizeof n,"%s.csv",argv[5]); race(0,3,&m,&se,&d,&q,n); }
}
#endif
