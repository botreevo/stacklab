/* The player: the rules, a small neural network and its search, with no libraries, so that the same file
   builds as WebAssembly for the page and as a native program to check it against (see build.sh).

   Both builds must play identically. Every float operation is written out in one order with vectors of four, never
   fused, and exp is our own, so the arithmetic is the same IEEE operations wherever it runs.

   The game: 10 columns, pieces drawn independently and uniformly. A game ends when a column is above 15 rows after
   a piece lands and lines clear. Points are 40, 100, 300 and 1200 for one to four lines. */
#include <stdint.h>
#ifdef __wasm__
#define EXPORT(name) __attribute__((export_name(#name)))
void *memset(void *d,int c,unsigned long n){return __builtin_memset(d,c,n);} // memory.fill
void *memcpy(void *d,const void *s,unsigned long n){return __builtin_memcpy(d,s,n);}
#else
#include <string.h>
#define EXPORT(name)
#endif
typedef float f4 __attribute__((vector_size(16)));
typedef float f4u __attribute__((vector_size(16),aligned(4),may_alias)); // the weights aren't all aligned
typedef int32_t i4 __attribute__((vector_size(16)));
// The network's shape: filters, row features, column features and hidden units. All but D are multiples of 4, D of 16.
enum {H=24,R=36,C=24,D=96,F=18*R+10*C+16,Patterns=4096,Ways=256,Ceiling=15,MaxC=256};
static const int worth[5]={0,0,0,0,1200}; // only tricks score, as where the network was trained

// ---------------------------------------------------------------- the rules
// Pieces I O J L S Z T with four turns each, as 4x4 grids read from the top left.
static const int GRIDS[28]={0x00F0,0x2222,0x00F0,0x2222,0x0660,0x0660,0x0660,0x0660,0x0E20,0x44C0,0x8E00,0x6440,
 0x0E80,0xC440,0x2E00,0x4460,0x06C0,0x4620,0x06C0,0x4620,0x0C60,0x2640,0x0C60,0x2640,0x0E40,0x4C40,0x4E00,0x4640};
static const int TURNS[7]={2,1,4,4,2,2,4};
static int cellY[28][4],cellX[28][4];
typedef struct {uint32_t cols[10];uint16_t rows[20];int lines,dead;int8_t slot,row,col;} Board; // cols: bit 0 is the floor
static int height(uint32_t v){return v?32-__builtin_clz(v):0;}
static void after(const Board *b,int slot,int row,int col,Board *a){
 *a=*b;a->lines=a->dead=0;a->slot=slot;a->row=row;a->col=col;
 for(int c=0;c<4;c++){int i=row+cellY[slot][c],j=col+cellX[slot][c];if(i<0)continue;a->rows[i]^=1<<(9-j);a->cols[j]^=1u<<(19-i);}
 for(int i=0;i<20;i++)if(a->rows[i]==0x3ff){
  for(int r=i;r;r--)a->rows[r]=a->rows[r-1];
  a->rows[0]=0;uint32_t keep=(1u<<(19-i))-1;a->lines++;
  for(int j=0;j<10;j++){uint32_t v=a->cols[j];a->cols[j]=(~keep&v>>1)|(keep&v);}
 }
 for(int j=0;j<10;j++)if(height(a->cols[j])>Ceiling)a->dead=1;
}
// Every landing a piece can reach by falling, shifting and turning, in the order the network was trained with (it
// settles ties): first those a drop and one move reach, then the rest. Each bit of a mask is a height of the grid.
static int landings(const Board *b,int piece,Board *out){
 enum {S=14,Mask=0xffffff};
 int rest[400],nr=0;
 for(int j=0;j<10;j++){
  uint32_t v=b->cols[j];int h=height(v);
  if(h!=20){rest[nr++]=19-h;rest[nr++]=j;}
  if(v==(1u<<h)-1)continue;
  for(int i=21-h;i<20;i++)if(!(v>>(19-i)&1)&&(i==19||v>>(18-i)&1)){rest[nr++]=i;rest[nr++]=j;}
 }
 uint32_t legal[4*S]={0},drop[4*S]={0},reach[4*S]={0},near[4*S]={0};int turns=TURNS[piece];
 for(int r=0;r<turns;r++)for(int x=-2;x<=9;x++){
  uint32_t blocked=0;
  for(int c=0;c<4;c++){int j=x+cellX[piece*4+r][c],dy=cellY[piece*4+r][c];if(j<0||j>9){blocked=Mask;break;}blocked|=b->cols[j]<<dy|((1u<<dy)-1);}
  legal[r*S+x+3]=Mask^blocked;drop[r*S+x+3]=(uint32_t)((uint64_t)Mask<<height(blocked))&Mask;
 }
 for(int first=1,changed=1;changed;first=0){
  uint32_t *from=first?drop:reach;changed=0;
  for(int r=0;r<turns;r++){
   int cw=((r+1)%turns-r)*S,ccw=((r+turns-1)%turns-r)*S;
   for(int k=r*S+1;k<(r+1)*S-1;k++){
    uint32_t here=from[k],next=here|(legal[k]&(here>>1|from[k-1]|from[k+1]|from[k+cw]|from[k+ccw]));
    if(first)near[k]=next;
    changed|=next!=here;reach[k]=next;
   }
  }
 }
 int n=0,late=0,ls[MaxC],lr[MaxC],lc[MaxC];
 for(int r=0;r<turns;r++)for(int c=0;c<4;c++)for(int p=0;p<nr;p+=2){
  int slot=piece*4+r,row=rest[p]-cellY[slot][c],col=rest[p+1]-cellX[slot][c],k=r*S+col+3;uint32_t bit=1u<<(19-row);
  if(!(reach[k]&bit))continue;
  reach[k]^=bit;
  if(n+late>=MaxC)__builtin_trap();
  if(near[k]&bit)after(b,slot,row,col,out+n++);else{ls[late]=slot;lr[late]=row;lc[late++]=col;}
 }
 for(int i=0;i<late;i++)after(b,ls[i],lr[i],lc[i],out+n++);
 return n;
}
// splitmix64
static uint64_t mix(uint64_t z){z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;return z^z>>31;}

// ---------------------------------------------------------------- the network
// Filters over 4x3 windows; each row and each column of windows becomes features; a hidden layer, a residual layer,
// and two outputs: the points to come and the log of the risk of dying.
static struct {float kernel[13][H],rows[10*H+1][R],cols[18*H+1][C],dense[F][D],residual[D+1][D],out[D+1],risk[D+1];} net __attribute__((aligned(16)));
static float filters[Patterns][H] __attribute__((aligned(16)));
static float rowTable[10][Patterns][R] __attribute__((aligned(16))),colTable[18][Patterns][C] __attribute__((aligned(16)));
// A row's share of the hidden sums depends on 4 board rows and a column's on 3 board columns, so both are kept.
static f4 rowPart[18][Ways][D/4],colPart[10][Ways][D/4],start[D/4];
static uint64_t rowKey[18][Ways],colKey[10][Ways];
static inline f4 all(float x){return (f4){x,x,x,x};}
static inline f4 leaky(f4 x){i4 up=x>0;return (f4)(((i4)x&up)|((i4)(x*all(.05f))&~up));}
static inline f4 at(const float *p){return *(const f4u*)p;}
static double power(double x){ // e to the x
 if(x<-700)return 0;
 double k=__builtin_floor(x*1.4426950408889634+.5),r=x-k*6.93147180369123816490e-01-k*1.90821492927058770002e-10,s=1;
 for(int i=13;i;i--)s=1+s*r/i;
 union {uint64_t i;double d;} two={(uint64_t)((int64_t)k+1023)<<52};return s*two.d;
}
static inline __attribute__((always_inline)) void product(int n,const float *x,const float *w,f4 *h){ // h += x w, n by D
 for(int j=0;j<D/4;j+=4){
  f4 a=h[j],b=h[j+1],c=h[j+2],d=h[j+3];const float *u=w+j*4;
  for(int i=0;i<n;i++,u+=D){f4 v=all(x[i]);a+=v*at(u);b+=v*at(u+4);c+=v*at(u+8);d+=v*at(u+12);}
  h[j]=a;h[j+1]=b;h[j+2]=c;h[j+3]=d;
 }
}
static void tabulate(void){
 memset(rowKey,0,sizeof rowKey);memset(colKey,0,sizeof colKey);memset(rowTable,0,sizeof rowTable);memset(colTable,0,sizeof colTable);
 for(int p=0;p<Patterns;p++)for(int j=0;j<H;j++){float z=net.kernel[12][j];for(int i=0;i<12;i++)if(p>>i&1)z+=net.kernel[i][j];filters[p][j]=z>0?z:.05f*z;}
 for(int x=0;x<10;x++)for(int p=0;p<Patterns;p++)for(int i=0;i<H;i++)for(int j=0;j<R;j+=4)*(f4u*)(rowTable[x][p]+j)+=all(filters[p][i])*at(net.rows[x*H+i]+j);
 for(int y=0;y<18;y++)for(int p=0;p<Patterns;p++)for(int i=0;i<H;i++)for(int j=0;j<C;j+=4)*(f4u*)(colTable[y][p]+j)+=all(filters[p][i])*at(net.cols[y*H+i]+j);
}
static double logarithm(double x){ // the y at which power(y) is x, for x above 0
 union {double d;uint64_t i;} u={x};double y=((int)(u.i>>52)-1023)*.6931471805599453;
 for(int i=0;i<8;i++){double e=power(y);y+=2*(x-e)/(x+e);}
 return y;
}
// The network plays for whatever price it is told dying has. That enters as its place on a log scale from low to high,
// -1 to 1, and 9 bumps along it.
static double low,high,discount,afterlife;static int reborn; // reborn: a death is worth an empty board, `afterlife`, not nothing
static void dial(double x){
 double u=2*logarithm(x/low)/logarithm(high/low)-1;float told[16]={0};told[0]=u;told[15]=1;
 for(int j=0;j<9;j++){double d=(u-(j-4)/4.)*4;told[1+j]=power(-.5*d*d);}
 memset(start,0,sizeof start);product(16,told,net.dense[F-16],start);
}
static inline int cells(const Board *b,int y){return y==20?4095:2049|b->rows[y]<<1;} // with walls
static inline int window(const Board *b,int y,int x){return (cells(b,y)>>x&7)|(cells(b,y+1)>>x&7)<<3|(cells(b,y+2)>>x&7)<<6|(cells(b,y+3)>>x&7)<<9;}
static inline int way(uint64_t key){return (key*0x9E3779B97F4A7C15ull>>40)%Ways;}
static const f4 *rowShare(const Board *b,int y){
 uint64_t key=1ull<<63|(uint64_t)cells(b,y)<<36|(uint64_t)cells(b,y+1)<<24|cells(b,y+2)<<12|cells(b,y+3);int w=way(key);f4 *part=rowPart[y][w];
 if(rowKey[y][w]==key)return part;
 f4 z[R/4];for(int j=0;j<R/4;j++)z[j]=at(net.rows[10*H]+j*4);
 for(int x=0;x<10;x++){const float *t=rowTable[x][window(b,y,x)];for(int j=0;j<R/4;j++)z[j]+=at(t+j*4);}
 for(int j=0;j<R/4;j++)z[j]=leaky(z[j]);
 memset(part,0,sizeof rowPart[0][0]);product(R,(float*)z,net.dense[y*R],part);rowKey[y][w]=key;return part;
}
static const f4 *colShare(const Board *b,int x){
 uint64_t key=1ull<<63|(uint64_t)(x<9?b->cols[8-x]:0xfffff)<<40|(uint64_t)b->cols[9-x]<<20|(x?b->cols[10-x]:0xfffff);int w=way(key);f4 *part=colPart[x][w];
 if(colKey[x][w]==key)return part;
 f4 z[C/4];for(int j=0;j<C/4;j++)z[j]=at(net.cols[18*H]+j*4);
 for(int y=0;y<18;y++){const float *t=colTable[y][window(b,y,x)];for(int j=0;j<C/4;j++)z[j]+=at(t+j*4);}
 for(int j=0;j<C/4;j++)z[j]=leaky(z[j]);
 memset(part,0,sizeof colPart[0][0]);product(C,(float*)z,net.dense[18*R+x*C],part);colKey[x][w]=key;return part;
}
typedef struct {float points,risk;} Value; // points in thousands, risk as a log, at most 0
static Value judge(const Board *b){
 if(b->dead)return (Value){afterlife,0};
 f4 h[D/4],g[D/4],p=all(0),q=all(0);memcpy(h,start,sizeof h);
 for(int y=0;y<18;y++){const f4 *t=rowShare(b,y);for(int j=0;j<D/4;j++)h[j]+=t[j];}
 for(int x=0;x<10;x++){const f4 *t=colShare(b,x);for(int j=0;j<D/4;j++)h[j]+=t[j];}
 for(int j=0;j<D/4;j++){h[j]=leaky(h[j]);g[j]=at(net.residual[D]+j*4);}
 product(D,(float*)h,net.residual[0],g);
 for(int j=0;j<D/4;j++){f4 s=h[j]+leaky(g[j]);p+=s*at(net.out+j*4);q+=s*at(net.risk+j*4);}
 Value v={net.out[D]+(p[0]+p[1]+p[2]+p[3]),net.risk[D]+(q[0]+q[1]+q[2]+q[3])};if(v.risk>0)v.risk=0;return v;
}

// ---------------------------------------------------------------- the pruner
// One pass over a board scores every landing of all seven pieces, so that a search need judge only the likeliest. Filters over
// 4x3 windows as above, a hidden and a residual layer, then 19 turns by 10 left edges, each dropped straight or tucked under something.
enum {PH=16,PR=24,PD=128,PJ=18*PR+10*PH+3,Drops=192};
static struct {float kernel[13][PH],rows[10*PH+1][PR],cols[18*PH+1][PH],dense[PJ+1][PD],residual[PD+1][PD],out[PD+1][380];} pruneNet __attribute__((aligned(16)));
static float pruneFilters[Patterns][PH] __attribute__((aligned(16))),pruneRow[10][Patterns][PR] __attribute__((aligned(16))),pruneCol[18][Patterns][PH] __attribute__((aligned(16)));
static f4 pruneRowPart[18][Ways][PD/4],pruneColPart[10][Ways][PD/4],pruneStart[PD/4],pruneOut[2][PD+1][Drops/4];static uint64_t pruneRowKey[18][Ways],pruneColKey[10][Ways];
static int slotAt[28]; // where a turn's scores begin, less its left edge
static inline f4 cut(f4 x){return (f4)((i4)x&(i4)(x>0));}
static void tabulatePruner(void){
 memset(pruneRowKey,0,sizeof pruneRowKey);memset(pruneColKey,0,sizeof pruneColKey);memset(pruneRow,0,sizeof pruneRow);memset(pruneCol,0,sizeof pruneCol);
 // its filters were numbered with each row from the left; the bits here go from the right
 for(int p=0;p<Patterns;p++)for(int j=0;j<PH;j++){float z=pruneNet.kernel[12][j];for(int i=0;i<12;i++)if(p>>i&1)z+=pruneNet.kernel[i/3*3+2-i%3][j];pruneFilters[p][j]=z>0?z:0;}
 for(int x=0;x<10;x++)for(int p=0;p<Patterns;p++)for(int i=0;i<PH;i++)for(int j=0;j<PR;j+=4)*(f4u*)(pruneRow[x][p]+j)+=all(pruneFilters[p][i])*at(pruneNet.rows[(9-x)*PH+i]+j);
 for(int y=0;y<18;y++)for(int p=0;p<Patterns;p++)for(int i=0;i<PH;i++)for(int j=0;j<PH;j+=4)*(f4u*)(pruneCol[y][p]+j)+=all(pruneFilters[p][i])*at(pruneNet.cols[y*PH+i]+j);
 // it was told how many lines were left, and here there are always plenty
 for(int j=0;j<PD/4;j++)pruneStart[j]=at(pruneNet.dense[PJ]+j*4)+at(pruneNet.dense[PJ-3]+j*4)+at(pruneNet.dense[PJ-2]+j*4);
 for(int k=0;k<2;k++)for(int i=0;i<=PD;i++)for(int j=0;j<190;j++)((float*)pruneOut[k][i])[j]=pruneNet.out[i][2*j+k];
 for(int s=0,n=0;s<28;s++)if(s%4<TURNS[s/4]){int left=4;for(int k=0;k<4;k++)if(cellX[s][k]<left)left=cellX[s][k];slotAt[s]=n++*10+left;}
}
static void weigh(int n,const float *x,const float *w,f4 *h){for(int i=0;i<n;i++){f4 v=all(x[i]);for(int j=0;j<PD/4;j++)h[j]+=v*at(w+i*PD+j*4);}}
typedef struct {f4 hidden[PD/4],score[2][Drops/4];int has[2];} Scores;
static void scored(Scores *s,int k){ // straight drops, or tucks. Few boards have tucks
 if(s->has[k])return;
 s->has[k]=1;memcpy(s->score[k],pruneOut[k][PD],sizeof s->score[k]);
 for(int i=0;i<PD;i++){float g=((float*)s->hidden)[i];if(g!=0)for(int j=0;j<Drops/4;j++)s->score[k][j]+=all(g)*pruneOut[k][i][j];}
}
static void guess(const Board *b,Scores *s){
 f4 h[PD/4],g[PD/4];memcpy(h,pruneStart,sizeof h);
 for(int y=0;y<18;y++){
  uint64_t key=1ull<<63|(uint64_t)cells(b,y)<<36|(uint64_t)cells(b,y+1)<<24|cells(b,y+2)<<12|cells(b,y+3);int w=way(key);f4 *part=pruneRowPart[y][w];
  if(pruneRowKey[y][w]!=key){
   f4 z[PR/4];for(int j=0;j<PR/4;j++)z[j]=at(pruneNet.rows[10*PH]+j*4);
   for(int x=0;x<10;x++){const float *t=pruneRow[x][window(b,y,x)];for(int j=0;j<PR/4;j++)z[j]+=at(t+j*4);}
   for(int j=0;j<PR/4;j++)z[j]=cut(z[j]);
   memset(part,0,sizeof pruneRowPart[0][0]);weigh(PR,(float*)z,pruneNet.dense[y*PR],part);pruneRowKey[y][w]=key;
  }
  for(int j=0;j<PD/4;j++)h[j]+=part[j];
 }
 for(int x=0;x<10;x++){
  uint64_t key=1ull<<63|(uint64_t)(x<9?b->cols[8-x]:0xfffff)<<40|(uint64_t)b->cols[9-x]<<20|(x?b->cols[10-x]:0xfffff);int w=way(key);f4 *part=pruneColPart[x][w];
  if(pruneColKey[x][w]!=key){
   f4 z[PH/4];for(int j=0;j<PH/4;j++)z[j]=at(pruneNet.cols[18*PH]+j*4);
   for(int y=0;y<18;y++){const float *t=pruneCol[y][window(b,y,x)];for(int j=0;j<PH/4;j++)z[j]+=at(t+j*4);}
   for(int j=0;j<PH/4;j++)z[j]=cut(z[j]);
   memset(part,0,sizeof pruneColPart[0][0]);weigh(PH,(float*)z,pruneNet.dense[18*PR+(9-x)*PH],part);pruneColKey[x][w]=key;
  }
  for(int j=0;j<PD/4;j++)h[j]+=part[j];
 }
 for(int j=0;j<PD/4;j++){h[j]=cut(h[j]);g[j]=at(pruneNet.residual[PD]+j*4);}
 for(int i=0;i<PD;i++){float x=((float*)h)[i];if(x!=0)for(int j=0;j<PD/4;j++)g[j]+=all(x)*at(pruneNet.residual[i]+j*4);}
 for(int j=0;j<PD/4;j++)s->hidden[j]=h[j]+cut(g[j]);
 s->has[0]=s->has[1]=0;
}
static double share; // of the pruner's odds that the replies it keeps must hold. 0 keeps them all
// Moves the fewest landings that hold that share to the front, likeliest first, and returns how many.
static int likely(const Board *b,Scores *s,Board *c,int n){
 float y[MaxC],top=-1e30f;double p[MaxC],sum=0,got=0;int order[MaxC],k=0;Board kept[MaxC];
 for(int i=0;i<n;i++){
  int tuck=0;for(int q=0;q<4;q++)tuck|=20-(c[i].row+cellY[c[i].slot][q])<=height(b->cols[c[i].col+cellX[c[i].slot][q]]);
  scored(s,tuck);y[i]=((float*)s->score[tuck])[slotAt[c[i].slot]+c[i].col];if(y[i]>top)top=y[i];
 }
 for(int i=0;i<n;i++)sum+=p[i]=power(y[i]-top);
 while(k<n&&(!k||got<share*sum)){int m=0;for(int i=1;i<n;i++)if(p[i]>p[m])m=i;order[k++]=m;got+=p[m];p[m]=-1;}
 for(int i=0;i<k;i++)kept[i]=c[order[i]];
 for(int i=0;i<k;i++)c[i]=kept[i];
 return k;
}

// ---------------------------------------------------------------- the player
static double price;static int keep;
static double total(int points,Value v){return points+1000.*v.points-price*power(v.risk);}
static double deepAbove,wholeAbove,usual;static int keepNext; // above one log risk it thinks one piece deeper, above the other it prunes nothing
// What a board is worth by the best replies to each possible next piece, this many pieces deep.
static double ahead(const Board *b,int depth){
 Scores s;double sum=0;if(share>0)guess(b,&s);
 for(int q=0;q<7;q++){
  Board c[MaxC];double v[MaxC],top=-1e300;int n=landings(b,q,c);if(share>0)n=likely(b,&s,c,n);
  for(int i=0;i<n;i++){v[i]=c[i].dead&&depth>1?-1e300:total(worth[c[i].lines],judge(c+i));if(depth==1&&v[i]>top)top=v[i];}
  if(depth>1)for(int left=keepNext;left--;){
   int k=0;for(int i=1;i<n;i++)if(v[i]>v[k])k=i;
   if(!n||v[k]==-1e300)break;
   double x=worth[c[k].lines]+ahead(c+k,depth-1);if(x>top)top=x;
   v[k]=-1e300;
  }
  sum+=top==-1e300?1000.*afterlife-price:top;
 }
 return discount*sum/7;
}
// The `keep` landings worth most, by points now, points to come and risk, are judged again by the best replies to each possible
// next piece, or one piece deeper if even the best is risky (then *deep is 1). Returns 0 if every landing ends the game.
static int choose(const Board *b,int piece,Board *out,float *risk,int *deep){
 Board c[MaxC];int n=landings(b,piece,c),best=-1;double v[MaxC],top=-1e300;float r[MaxC];*deep=0;
 for(int i=0;i<n;i++){Value x=judge(c+i);r[i]=x.risk;v[i]=c[i].dead?-1e300:total(worth[c[i].lines],x);if(v[i]>top){top=v[i];best=i;}}
 if(best<0){*out=c[0];*risk=0;return 0;}
 int first=best;*deep=r[first]>deepAbove;share=r[first]>wholeAbove?0:usual;top=-1e300;
 for(int left=keep;left--;){
  int k=0;for(int i=1;i<n;i++)if(v[i]>v[k])k=i;
  if(v[k]==-1e300)break;
  double sum=worth[c[k].lines]+ahead(c+k,*deep?2:1);
  if(sum>top){top=sum;best=k;}
  v[k]=-1e300;
 }
 *out=c[best];*risk=r[best];return 1;
}

// ---------------------------------------------------------------- the adversary
// It blocks nothing. A fixed network trained only to survive says how risky each piece would be on the board, taking
// its safest landing. The piece ranked r of seven, 1 the safest, comes with chance (1 + s (r-4)/3) / 7 at strength s.
// Pieces of equal risk share their ranks. The judge sums filters over 3x3 windows in four bands of five rows.
enum {W=32,Bands=4};
static struct {float kernel[10][W],dense[Bands*W+16][W],out[W],win[W+1];} judgeNet __attribute__((aligned(16)));
static float judgeFilters[512][W] __attribute__((aligned(16)));
static f4 judgeStart[W/4],judgePart[20][Ways][W/4];static uint64_t judgeKey[20][Ways];
static void tabulateJudge(void){
 memset(judgeKey,0,sizeof judgeKey);
 for(int p=0;p<512;p++)for(int j=0;j<W;j++){float z=judgeNet.kernel[9][j];for(int i=0;i<9;i++)if(p>>i&1)z+=judgeNet.kernel[i][j];judgeFilters[p][j]=z>0?z:.05f*z;}
 for(int j=0;j<W/4;j++){judgeStart[j]=all(0);for(int i=0;i<16;i++)judgeStart[j]+=all(i<14?(float)power(-.5*(i-13)*(i-13)):1)*at(judgeNet.dense[Bands*W+i]+j*4);}
}
static const f4 *judgeShare(const Board *b,int y){ // what one row and its neighbours add to the hidden sums
 int up=y?cells(b,y-1):2049,here=cells(b,y),down=cells(b,y+1);uint64_t key=1ull<<63|(uint64_t)up<<24|here<<12|down;int w=way(key);f4 *part=judgePart[y][w];
 if(judgeKey[y][w]==key)return part;
 f4 x[W/4];memset(x,0,sizeof x);
 for(int j=0;j<10;j++){const float *t=judgeFilters[(up>>j&7)|(here>>j&7)<<3|(down>>j&7)<<6];for(int k=0;k<W/4;k++)x[k]+=at(t+k*4);}
 for(int k=0;k<W/4;k++){x[k]*=all(.1f);part[k]=all(0);}
 for(int i=0;i<W;i++){f4 v=all(((float*)x)[i]);for(int k=0;k<W/4;k++)part[k]+=v*at(judgeNet.dense[y/5*W+i]+k*4);}
 judgeKey[y][w]=key;return part;
}
static float judgeRisk(const Board *b){
 f4 h[W/4],v=all(0);memcpy(h,judgeStart,sizeof h);
 for(int y=0;y<20;y++){const f4 *t=judgeShare(b,y);for(int k=0;k<W/4;k++)h[k]+=t[k];}
 for(int k=0;k<W/4;k++)v+=leaky(h[k])*at(judgeNet.out+k*4);
 return v[0]+v[1]+v[2]+v[3]-10; // it was trained from log risk -10
}
static void rank(const Board *b,double *ranks){
 float x[7];
 for(int q=0;q<7;q++){
  Board c[MaxC];int n=landings(b,q,c);x[q]=0;
  for(int i=0;i<n;i++)if(!c[i].dead){float v=judgeRisk(c+i);if(v<x[q])x[q]=v;}
 }
 for(int i=0;i<7;i++){int below=0,same=0;for(int j=0;j<7;j++){below+=x[j]<x[i];same+=x[j]==x[i];}ranks[i]=below+(same+1)/2.;}
}
static int deal(const double *ranks,double strength,double u){
 for(int i=0;i<6;i++)if((u-=(1+strength*(ranks[i]-4)/3)/7)<0)return i;
 return 6;
}

// ---------------------------------------------------------------- a game in progress
enum {Room=1024};
static struct {uint64_t random;uint8_t color[200];uint32_t check;} game; // color: 0 empty, else 1 + piece, from the top left
static struct {int8_t slot,row,col,lines;int32_t flags;float risk;} moves[Room]; // flags: 1 thought one piece deeper, 2 topped out
static Board board;
static double ranks[7];
EXPORT(network) void *network(void){return &net;}
EXPORT(networkSize) int networkSize(void){return sizeof net;}
EXPORT(state) void *state(void){return &game;}
EXPORT(played) void *played(void){return moves;}
EXPORT(judgeNetwork) void *judgeNetwork(void){return &judgeNet;}
EXPORT(judgeSize) int judgeSize(void){return sizeof judgeNet;}
// Ranks the seven pieces for the board as it stands, 1 the kindest.
EXPORT(rankPieces) double *rankPieces(void){rank(&board,ranks);return ranks;}
EXPORT(room) int room(void){return Room;}
EXPORT(pruneNetwork) void *pruneNetwork(void){return &pruneNet;}
EXPORT(pruneSize) int pruneSize(void){return sizeof pruneNet;}
// Call once the weights of all three networks are in place. Then think and setPrice, which can both change at any time.
EXPORT(ready) void ready(double lowest,double highest,double later,int rebirth){
 low=lowest;high=highest;discount=later;reborn=rebirth;
 for(int s=0;s<28;s++)for(int k=0,n=0;k<16;k++)if(GRIDS[s]>>(15-k)&1){cellY[s][n]=k/4;cellX[s][n++]=k%4;}
 tabulate();tabulateJudge();tabulatePruner();
}
// How many landings are judged again, the log risk above which that goes one piece deeper, with how many replies kept, the share of the
// pruner's odds its replies must hold, and the log risk above which it prunes nothing.
EXPORT(think) void think(int top,double twoAbove,int next,double odds,double allAbove){keep=top;deepAbove=twoAbove;keepNext=next;usual=odds;wholeAbove=allAbove;}
EXPORT(setPrice) void setPrice(double x){price=x;dial(x);afterlife=0;if(reborn){Board b={0};afterlife=judge(&b).points;}} // the price of dying, in points
EXPORT(resume) void resume(void){ // after writing to state()
 memset(&board,0,sizeof board);
 for(int i=0;i<20;i++)for(int j=0;j<10;j++)if(game.color[i*10+j]){board.rows[i]|=1<<(9-j);board.cols[j]|=1u<<(19-i);}
}
EXPORT(begin) void begin(uint32_t seed){memset(&game,0,sizeof game);game.random=mix((uint64_t)seed*0x2545f4914f6cdd1dull+1);resume();}
// Puts one piece where the player chooses, as move m. Returns 0 if that ended the game.
static int turn(int m,int piece){
 int deep;float risk;Board a;
 int alive=choose(&board,piece,&a,&risk,&deep);
 for(int c=0;c<4;c++){int i=a.row+cellY[a.slot][c];if(i>=0)game.color[i*10+a.col+cellX[a.slot][c]]=1+piece;}
 for(int i=0;i<20;i++){
  int full=1;for(int j=0;j<10;j++)full&=game.color[i*10+j]!=0;
  if(full){for(int k=i*10+9;k>=10;k--)game.color[k]=game.color[k-10];memset(game.color,0,10);}
 }
 moves[m].slot=a.slot;moves[m].row=a.row;moves[m].col=a.col;moves[m].lines=a.lines;moves[m].flags=deep|!alive<<1;moves[m].risk=risk;
 uint32_t bits;memcpy(&bits,&risk,4);
 game.check=(game.check^(uint32_t)(a.slot<<16|(a.row+4)<<8|(a.col+4)))*16777619u;game.check=(game.check^bits)*16777619u;
 board=a;return alive;
}
// Plays up to n pieces, stopping when the game ends. Returns how many; played() describes them.
// Strength 0 deals ordinary random pieces and never asks the judge.
EXPORT(play) int play(int n,double strength){
 if(n>Room)n=Room;
 for(int m=0;m<n;m++){
  game.random+=0x9e3779b97f4a7c15ull;uint64_t luck=mix(game.random)>>32;int piece;
  if(strength>0){rank(&board,ranks);piece=deal(ranks,strength,luck/4294967296.);}else piece=luck*7>>32;
  if(!turn(m,piece))return m+1;
 }
 return n;
}
// Where each of the seven pieces would go on the board as it stands, without playing any: exactly what playPicked would do.
EXPORT(foresee) void *foresee(void){
 static struct {int8_t slot,row,col,lines;int32_t flags;float risk;} seen[7];
 for(int q=0;q<7;q++){int deep;float risk;Board a;int alive=choose(&board,q,&a,&risk,&deep);
  seen[q].slot=a.slot;seen[q].row=a.row;seen[q].col=a.col;seen[q].lines=a.lines;seen[q].flags=deep|!alive<<1;seen[q].risk=risk;}
 return seen;
}
// Plays one piece picked by a person. The random pieces wait where they were.
EXPORT(playPicked) int playPicked(int piece){turn(0,piece);return 1;}
