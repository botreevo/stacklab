/* The trained dealer for points games with the same push for each. b is the push left: b^2 is what's in the purse, and its sign says help (+) or hurt (-). A level's is b = .425 x level for 100 pieces, and a deal spends the mean of x^2 over the seven.
   V(board, n, b): thousands of points in the next n pieces, dealt by this same dealer from b with nothing paid in, played by nes-value, who's blind to luck. V is a share of the most there could be, .03 (its cells + 4n): 10 cells a row, 1,200 points for four rows. ln odds of the share = nes-value's own + a sum of six curves of b, each smooth, rising and 0 at b = 0. A small network says how much of each a board gets, never less than none.
   Without that ceiling the dealer picked the pieces most overrated, learned from its own claims, and at +20 believed in 14,000 points from 100 pieces and dealt badly.
   So at 0 it's nes-value, more push never works backwards, and one formula runs from -20 to +20.
   A deal: the x that makes most (or least) of sum of odds x (points now + V(what's left once x is paid for)), by repeating x = 7 p (V - its average) / (2 x what a little more in the purse is worth), as src/pursenet.h does for hunts. Use after dealer.h. */
#pragma once
enum{PurseIn=HIDDENS+15+2,PurseH=48,Curves=6};
typedef struct{float mean[HIDDENS],scale[HIDDENS],a[PurseIn+1][PurseH],b[PurseH+1][PurseH],o[PurseH+1][Curves];}Purse;
typedef struct{float x[PurseIn],h1[PurseH],h2[PurseH],o[Curves];}PurseCache;
typedef struct{float z,c[Curves],now,most;int on;}PurseCurve; // z: ln odds of the share of most at b = 0. now: thousands of points at once. on: 0 when nothing more is to come
static inline void purseBasis(float b,float*f,float*d){float r=b/4,k=1/sqrtf(1+b*b),l=1/sqrtf(1+r*r),t=sqrtf(b*b+4),u=sqrtf(b*b+36);
 f[0]=b;d[0]=1;f[1]=b*k;d[1]=k*k*k;f[2]=b*l;d[2]=l*l*l;f[3]=t+b-2;d[3]=b/t+1;f[4]=b+2-t;d[4]=1-b/t;f[5]=u+b-6;d[5]=b/u+1;}
static inline float purseSoft(float o){return o>15?o:logf(1+expf(o));}
static float nesHidden(const float*before,int n,float*e){ // nes-value's 128 hidden numbers and its answer, from dealerBefore's sums
 float*h=e,*g=e+64,v=nob;memcpy(h,before,256);for(int i=0;i<15;i++)for(int k=0;k<64;k++)h[k]+=nbasis[n][i]*nd1[592+i][k];
 for(int k=0;k<64;k++)h[k]=nl(h[k]);memcpy(g,nb2,256);for(int i=0;i<64;i++)for(int k=0;k<64;k++)g[k]+=h[i]*nd2[i][k];for(int k=0;k<64;k++){g[k]=nl(g[k]);v+=(g[k]+h[k])*nok[k];}return v;}
static inline __attribute__((always_inline)) void purseLayer(int n,int m,const float*restrict x,const float*restrict w,float*restrict z){memcpy(z,w+n*m,m*sizeof*z);for(int i=0;i<n;i++){
#pragma omp simd
 for(int j=0;j<m;j++)z[j]+=x[i]*w[i*m+j];}}
static void purseWorth(const Purse*d,const float*before,int cells,int n,PurseCurve*v,PurseCache*k){PurseCache own;if(!k)k=&own; // n >= 1 pieces to come after the board
 float e[HIDDENS],size=sqrtf(n/100.f);v->most=.03f*(cells+4*n);float q=nesHidden(before,n,e);q=.5f*(q+sqrtf(q*q+.01f))/v->most;q=fminf(q,.998f);v->z=logf(q/(1-q));v->on=1;for(int i=0;i<HIDDENS;i++)k->x[i]=(e[i]-d->mean[i])*d->scale[i];memcpy(k->x+HIDDENS,nbasis[n],60);k->x[HIDDENS+15]=v->z/2;k->x[HIDDENS+16]=cells/50.f-1;
 purseLayer(PurseIn,PurseH,k->x,d->a[0],k->h1);for(int j=0;j<PurseH;j++)k->h1[j]/=1+fabsf(k->h1[j]);
 purseLayer(PurseH,PurseH,k->h1,d->b[0],k->h2);for(int j=0;j<PurseH;j++)k->h2[j]/=1+fabsf(k->h2[j]);
 purseLayer(PurseH,Curves,k->h2,d->o[0],k->o);for(int j=0;j<Curves;j++)v->c[j]=purseSoft(k->o[j])*size;}
static inline float purseAt(const PurseCurve*c,const float*f){if(!c->on)return c->now;float z=c->z;for(int j=0;j<Curves;j++)z+=c->c[j]*f[j];return c->now+c->most/(1+expf(-z));}
static inline float purseV(const PurseCurve*c,float b){float f[Curves],d[Curves];purseBasis(b,f,d);return purseAt(c,f);}
static inline float purseLeft(float b,float m){float r=sqrtf(fmaxf(0,b*b-m));return b<0?-r:r;}
static float purseTry(const PurseCurve*c,float b0,float*restrict x,float*restrict p,int rounds,float*won){ // from the x given
 float B=b0*b0,sign=b0<0?-1:1,m=0,Z[7],C[Curves][7],N[7],M[7],v[7],f[Curves],d[Curves];
 for(int i=0;i<7;i++){N[i]=c[i].now;M[i]=c[i].on?c[i].most:0;Z[i]=c[i].on?c[i].z:0;for(int j=0;j<Curves;j++)C[j][i]=c[i].on?c[i].c[j]:0;m+=x[i]*x[i]/7;}
 for(int n=0;;n++){float bb=sign*sqrtf(fmaxf(B*1e-4f,B-m)),top=-1e9f,sum=0,e=0,rate=0,mean=0,z[7];purseBasis(bb,f,d);
  for(int i=0;i<7;i++)top=fmaxf(top,x[i]);
#pragma omp simd reduction(+:sum)
  for(int i=0;i<7;i++){p[i]=expf(x[i]-top);sum+=p[i];}
#pragma omp simd reduction(+:e,rate)
  for(int i=0;i<7;i++){p[i]/=sum;float y=Z[i],g=0;for(int j=0;j<Curves;j++)y+=C[j][i]*f[j],g+=C[j][i]*d[j];y=fmaxf(-30,fminf(30,y));float r=1/(1+expf(-y));v[i]=N[i]+M[i]*r;e+=p[i]*v[i];rate+=p[i]*M[i]*r/(1+expf(y))*g;}
  if(n==rounds){*won=sign*e;return m;}
  rate=fmaxf(rate/(2*fabsf(bb)),1e-6f);for(int i=0;i<7;i++)mean+=(z[i]=fmaxf(-12,fminf(12,sign*7*p[i]*(v[i]-e)/(2*rate))))/7;
  float k=n<rounds*3/5?.5f:.25f;m=0;for(int i=0;i<7;i++)x[i]+=k*(z[i]-mean-x[i]),m+=x[i]*x[i]/7;
  if(m>B){k=sqrtf(B/m);for(int i=0;i<7;i++)x[i]*=k;m=B;}}}
// Seven curves and the purse. Gives the xs and their odds p, returns the push spent. Two starts, from no push and from the best piece (or the worst) ahead; the better one counts
static float purseDeal(const PurseCurve*c,float b0,float*restrict x,float*restrict p,int rounds){memset(x,0,7*sizeof*x);for(int i=0;i<7;i++)p[i]=1/7.f;float B=b0*b0,sign=b0<0?-1:1;if(!(B>1e-8f))return 0;
 float a,b,m=purseTry(c,b0,x,p,rounds,&a),y[7],q[7],f[Curves],d[Curves],n;int best=0;purseBasis(b0*.9f,f,d);for(int i=1;i<7;i++)if(sign*purseAt(c+i,f)>sign*purseAt(c+best,f))best=i;
 float s=fminf(2.5f,sqrtf(B/2));for(int i=0;i<7;i++)y[i]=i==best?s*6/7:-s/7;n=purseTry(c,b0,y,q,rounds,&b);if(b>a+1e-5f){memcpy(x,y,sizeof y);memcpy(p,q,sizeof q);return n;}return m;}
static int cellsOf(const Board*b){int c=0;for(int i=0;i<20;i++)c+=__builtin_popcount(b->rows[i]);return c;}
static int purseRead(Purse*d,const char*f){FILE*g=fopen(f,"rb");int ok=g&&fread(d,sizeof*d,1,g)==1;if(g)fclose(g);const float*w=(float*)d;for(int i=0;ok&&i<sizeof*d/4;i++){uint32_t u;memcpy(&u,w+i,4);if((u&0x7f800000)==0x7f800000)ok=0;}return ok;}
typedef struct{float s;int32_t game;uint8_t dealt,last,over[8];int16_t gain[7];float p[7];_Float16 f[8][64];}PurseDeal; // as src/dealer.c keeps them; s is the level
