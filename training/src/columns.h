// Hand-made inputs instead of filters (COLUMNS=n), for very small networks: a few numbers about the board and the
// clock, HID=WIDTH leaky hidden units, and the two outputs.
//  COLUMNS=1: each column's height and holes, 20 numbers
//  COLUMNS=2: those and the 9 differences in height between neighbours, 29
//  COLUMNS=3: 14 totals: the heights of the two edge columns, the highest and mean of the rest, holes, rows with a
//             hole, cells above the topmost hole of each column, changes along rows and up columns, wells and their
//             triangular sum, the deepest well, bumpiness, and full rows but for one cell
//  COLUMNS=4: each column's height, holes and depth below its lower neighbour, and 6 totals: the highest column, holes,
//             changes along rows and up columns, rows with a hole, and full rows but for one cell, 36
// With BUMPS=0 the 14 clock inputs that are always 0 have weights in the file that nothing uses.
#if COLUMNS==1
enum {Inputs=20};
#elif COLUMNS==2
enum {Inputs=29};
#elif COLUMNS==3
enum {Inputs=14};
#elif COLUMNS==4
enum {Inputs=36};
#else
#error "COLUMNS is 1 to 4"
#endif
enum {H=WIDTH,F=Inputs+16};
typedef struct {float dense[F][H],out[H],win[H+1];} Net;
typedef struct {float x[F],h[H];} Cache;
typedef struct {float unused;} Table;
static struct {Net net,target,m,v;} s;
static Table online,slow;
#ifndef CLOCK
#define CLOCK CAP
#endif
static float basis[CAP+1+DIAL][16];
static float logit(const Net *net,const Cache *c){float z=net->win[H];for(int j=0;j<H;j++)z+=net->win[j]*c->h[j];return z;}
static float act(float x){return x>0?x:.05f*x;}
static float deriv(float x){return x>0?1:.05f;}
static void build(const Net *net,Table *table){(void)net;(void)table;}
static void look(const Board *b,float *x){
 int height[10],holes[10];
 for(int i=0;i<10;i++){height[i]=bitLength(b->cols[i]);holes[i]=height[i]-__builtin_popcount(b->cols[i]);}
#if COLUMNS!=3
 for(int i=0;i<10;i++){x[i]=.1f*height[i];x[10+i]=.25f*holes[i];}
#if COLUMNS==2
 for(int i=0;i<9;i++)x[20+i]=.2f*abs(height[i]-height[i+1]);
#elif COLUMNS==4
 int top=0,hole=0,along=0,up=0,rows=0,near=0;unsigned covered=0;
 for(int i=0;i<10;i++){
  int l=i?height[i-1]:20,r=i<9?height[i+1]:20,d=(l<r?l:r)-height[i];x[20+i]=.2f*(d>0?d:0);
  if(height[i]>top)top=height[i];
  hole+=holes[i];uint32_t c=b->cols[i];up+=__builtin_popcount(c^(c<<1|1))-1;
 }
 for(int y=20-top;y<20;y++){
  unsigned r=b->rows[y],full=2049|r<<1;
  along+=__builtin_popcount((full^full>>1)&2047);rows+=(covered&~r)!=0;near+=__builtin_popcount(r)==9;covered|=r;
 }
 float z[6]={.1f*top,.1f*hole,.05f*along,.05f*up,.2f*rows,.2f*near};memcpy(x+30,z,sizeof z);
#endif
#else
 int most=0,sum=0,hole=0,above=0,up=0,along=0,rows=0,near=0,wells=0,triangle=0,deepest=0,bumps=0,top=0;
 for(int i=0;i<10;i++){
  if(i>0&&i<9){if(height[i]>most)most=height[i];sum+=height[i];}
  if(height[i]>top)top=height[i];
  hole+=holes[i];
  uint32_t c=b->cols[i];up+=__builtin_popcount(c^(c<<1|1))-1;            // the floor is filled, the space above empty
  if(holes[i])above+=height[i]-bitLength(~c&((1u<<height[i])-1));
  int l=i?height[i-1]:20,r=i<9?height[i+1]:20,d=(l<r?l:r)-height[i];
  if(d>0){wells+=d;triangle+=d*(d+1)/2;if(d>deepest)deepest=d;}
  if(i<9)bumps+=abs(height[i]-height[i+1]);
 }
 uint32_t covered=0;for(int i=0;i<10;i++)covered|=~b->cols[i]&((1u<<height[i])-1);
 rows=__builtin_popcount(covered);
 for(int y=0;y<top;y++){
  int full=2049|b->rows[19-y]<<1;along+=__builtin_popcount((full^full>>1)&2047);near+=__builtin_popcount(b->rows[19-y])==9;
 }
 float z[14]={.1f*height[0],.1f*height[9],.1f*most,.0125f*sum,.2f*hole,.25f*rows,.1f*above,.05f*along,.1f*up,.1f*wells,.05f*triangle,.2f*deepest,.05f*bumps,.25f*near};
 memcpy(x,z,sizeof z);
#endif
}
static float forward(const Board *b,const Net *net,const Table *table,Cache *c){
 (void)table;if(b->finished)return 0;
 look(b,c->x);memcpy(c->x+Inputs,basis[b->horizon],sizeof basis[0]);
 memset(c->h,0,sizeof c->h);
 for(int i=0;i<F;i++)if(c->x[i]!=0)
#pragma omp simd
  for(int j=0;j<H;j++)c->h[j]+=c->x[i]*net->dense[i][j];
 float v=0;
#pragma omp simd reduction(+:v)
 for(int j=0;j<H;j++){c->h[j]=c->h[j]>0?c->h[j]:.05f*c->h[j];v+=c->h[j]*net->out[j];}
 return v;
}
// Nothing to save by valuing differences, so a nearby board is valued afresh.
typedef struct {int horizon;} Base;
static void prepare(const Board *b,const Net *net,const Table *table,Base *z,Cache *c){(void)net;(void)table;(void)c;z->horizon=b->horizon;}
static float nearby(const Base *z,const Board *b,const Net *net,const Table *table){Board a=*b;a.horizon=z->horizon;Cache c;return forward(&a,net,table,&c);}
// Gradients for errors e in the value and d in the second output.
static void backBoth(Cache *c,float e,float d,Net *g,Table *dt,const Board *b){
 (void)dt;(void)b;float q[H];
 g->win[H]+=d;
 for(int j=0;j<H;j++){
  g->win[j]+=d*c->h[j];g->out[j]+=e*c->h[j];
  q[j]=(e*s.net.out[j]+d*s.net.win[j])*deriv(c->h[j]);
 }
 for(int i=0;i<F;i++)if(c->x[i]!=0)
#pragma omp simd
  for(int j=0;j<H;j++)g->dense[i][j]+=c->x[i]*q[j];
}
static void back(Cache *c,float e,float label,Net *g,Table *dt,const Board *b){
 backBoth(c,e,SURVIVAL*(1.f/(1.f+expf(-logit(&s.net,c)))-label),g,dt,b);
}
static void kernelGradient(Net *g,const Table *dt){(void)g;(void)dt;}
static void initNet(Net *net,Pieces *gen){
 for(int j=0;j<H;j++){
  for(int k=0;k<F;k++)net->dense[k][j]=(uniform(gen)-.5);
  net->out[j]=.1*(uniform(gen)-.5);
 }
}
