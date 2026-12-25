/* The trained dealer for points games where luck is paid for by how unlikely the pieces are. One price a level and nothing else: no purse, no strength beside it.
   A deal's odds are e^x, x = s (points now + V of the board after it) / 3700, and s = 3700 / price. Below 0 it hurts. At 0 the deal is even.
   V(board, n, s): thousands of points in the next n pieces with this dealer's luck, less what that luck costs: price x the sum of p ln(7p). For the best dealer at that price it is, exactly,
      V = 3.7 / s x ln of the even average over the seven of e^(s (points now + V after, n - 1) / 3.7),
   on either side of 0. So it needs only fair pieces to define it, and there's nothing for training to chase. The dealer asks for 100 pieces ahead always, so endless is the same as any other game.
   V = most x sigmoid(z + six curves of b). most: 30 points for every cell on the board and to come, 1,200 for four rows. z: ln odds of nes-value's own answer as a share of most. b = 2 asinh(s / 2). The curves are smooth, rising and 0 at b = 0, and a small network says how much of each a board gets, never less than none. So at 0 it's nes-value, and more luck is never worth less.
   Use after dealer.h. */
#pragma once
enum{PIn=HIDDENS+15+2,PH=48,PC=6};
typedef struct{float mean[HIDDENS],scale[HIDDENS],a[PIn+1][PH],b[PH+1][PH],o[PH+1][PC];}Price;
typedef struct{float x[PIn],h1[PH],h2[PH],o[PC];}PriceCache;
static inline float priceB(double s){return 2*asinh(s/2);}
static inline void priceBasis(float b,float*f){float r=b/4,k=1/sqrtf(1+b*b),l=1/sqrtf(1+r*r),t=sqrtf(b*b+4),u=sqrtf(b*b+36);f[0]=b;f[1]=b*k;f[2]=b*l;f[3]=t+b-2;f[4]=b+2-t;f[5]=u+b-6;}
static inline float priceSoft(float o){return o>15?o:logf(1+expf(fmaxf(o,-40)));}
static inline void priceLayer(int n,int m,const float*restrict x,const float*restrict w,float*restrict z){memcpy(z,w+n*m,m*sizeof*z);for(int i=0;i<n;i++)for(int j=0;j<m;j++)z[j]+=x[i]*w[i*m+j];}
static float nesHidden(const float*before,int n,float*e){ // nes-value's 128 hidden numbers and its answer, from dealerBefore's sums
 float*h=e,*g=e+64,v=nob;memcpy(h,before,256);for(int i=0;i<15;i++)for(int k=0;k<64;k++)h[k]+=nbasis[n][i]*nd1[592+i][k];
 for(int k=0;k<64;k++)h[k]=nl(h[k]);memcpy(g,nb2,256);for(int i=0;i<64;i++)for(int k=0;k<64;k++)g[k]+=h[i]*nd2[i][k];for(int k=0;k<64;k++){g[k]=nl(g[k]);v+=(g[k]+h[k])*nok[k];}return .5f*(v+sqrtf(v*v+.01f));}
static float priceMost(int cells,int n){return .03f*(cells+4*n);}
// V of a board with n >= 1 pieces to come. f: priceBasis. share: V over most
static float priceWorth(const Price*d,const float*before,int cells,int n,const float*f,PriceCache*k,float*share){PriceCache own;if(!k)k=&own;
 float e[HIDDENS],most=priceMost(cells,n),q=nesHidden(before,n,e)/most;q=fminf(.998f,fmaxf(1e-5f,q));float z=logf(q/(1-q));for(int i=0;i<HIDDENS;i++)k->x[i]=(e[i]-d->mean[i])*d->scale[i];memcpy(k->x+HIDDENS,nbasis[n],60);k->x[HIDDENS+15]=z/3;k->x[HIDDENS+16]=cells/50.f-1;
 priceLayer(PIn,PH,k->x,d->a[0],k->h1);for(int j=0;j<PH;j++)k->h1[j]/=1+fabsf(k->h1[j]);priceLayer(PH,PH,k->h1,d->b[0],k->h2);for(int j=0;j<PH;j++)k->h2[j]/=1+fabsf(k->h2[j]);priceLayer(PH,PC,k->h2,d->o[0],k->o);
 for(int j=0;j<PC;j++)z+=priceSoft(k->o[j])*f[j];z=fmaxf(-30,fminf(30,z));q=1/(1+expf(-z));if(share)*share=q;return most*q;}
// The odds for seven totals (points now + V after, thousands), and the average they give; returns V by the formula above
static float priceDeal(const float*v,double s,float*p){float t=s/3.7f,top=-1e30f,sum=0;for(int i=0;i<7;i++)top=fmaxf(top,t*v[i]);for(int i=0;i<7;i++)sum+=p[i]=expf(t*v[i]-top);for(int i=0;i<7;i++)p[i]/=sum;
 if(fabsf(t)<1e-3f){float m=0;for(int i=0;i<7;i++)m+=v[i]/7;return m;}return (top+logf(sum/7))/t;}
static int priceRead(Price*d,const char*f){FILE*g=fopen(f,"rb");int ok=g&&fread(d,sizeof*d,1,g)==1;if(g)fclose(g);const uint32_t*w=(uint32_t*)d;for(int i=0;ok&&i<sizeof*d/4;i++)if((w[i]&0x7f800000)==0x7f800000)ok=0;return ok;}
static int cellsOf(const Board*b){int c=0;for(int i=0;i<20;i++)c+=__builtin_popcount(b->rows[i]);return c;}
typedef struct{float s;int32_t game;uint8_t dealt,last,over[8],cells[8];int16_t gain[7];float p[7];_Float16 f[8][64];}PriceRec; // f[0], cells[0]: the board; the others after each piece. over: nothing more to come
