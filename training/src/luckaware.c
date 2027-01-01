/* One network for a race to ten Tetrises that knows how much luck there is: what a board is worth with so many Tetrises to go, at a level of luck, with so many coins saved.
   The dealer needs nothing else: it takes the piece that is worth the most to the player (the least, below 0) with the coins that are left once it's paid for. So network and dealer learn together.
   PLAN.md, "One network that knows the luck".

   luckaware train SEED UPDATES     self-play from random weights, one thread, in the folder it's started in. Rerun to carry on. law-SEED-UPDATE.bin every KEEP (5,000) updates and at the end:
                                    the average over about the last 1,000. log-SEED.csv: update, seconds, error, then for clean play at no luck, levels 1 to 5, 6 to 20, -1 to -5 and -6 to -20
                                    the pieces a Tetris takes and the top-outs, then the pieces an empty board is said to need (see `pieces`) at levels 0, 2, 5, 10, 20, -2, -5, -10, -20
   Built with -shared -DLIBRARY it's what src/luckawarerace.c plays and deals by: the functions at the end.

   The rule of the coins. All seven run a fair race, each at a random distance, -ln of an even number. Each level of luck brings a coin with every piece, unspent ones are kept. A coin makes a piece
   Coin (1.006) times as fast. The dealer pays the fewest coins that make a piece the nearest, only when that changes the piece and never more than there are. Below level 0 the coins are spent against the player.

   V is minus what's to come, in units of q pieces: each piece counts LOOK times as much as the one before (1 - 1/500 at the end, so it stays finite where bad luck never lets a race end).
   A top-out starts the race over, coins kept, and costs as much as 150 pieces besides, or it would pay to start over rather than to clear a bad board.
   Build: -DCAP=99 -DINPUTS=48 -DTETRIS_ONLY=1 -DSURVIVAL=0 -DWIDTH=16 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1 -DDECAY=0 -DBANDROWS=5 -DROLL=0 -DSLIDING=0 */
#include "zen.c"
enum {Goal=10,Grid=7,Draws=32,Pool=1<<16,OutOfReach=6000,PileMost=12000,Apart=Goal+1}; // spots: Apart x (place on the grid) + to go, and the last row is for anything else
#ifndef FAR // pieces it looks ahead: each counts 1 - 1/FAR as much as the one before
#define FAR 500.
#endif
_Static_assert(CAP==99&&INPUTS==48,"see the build line");
static const double Coin=1.006;static const float q=12.9f,share_[Grid]={0,.03f,.1f,.25f,.5f,.75f,1};
static float keepOn=1-1/(float)FAR,fall_; // fall_: a top-out besides the race that starts over
static void lookTo(double away){keepOn=1-away;fall_=(1-pow(keepOn,150))/away/q;}
// ---- what the network is told ----
static void tell(int spot,int k,double level,int coins){
 static __thread double was=1e9;static __thread float at[12];float *x=basis[spot];memset(x,0,sizeof basis[0]);
 if(level!=was){was=level;double a=asinh(level/2)/asinh(10);at[0]=a;at[1]=level/20;at[2]=fabs(level)/20;for(int j=0;j<9;j++){double d=(a-(j-4)/4.)*4;at[3+j]=exp(-.5*d*d);}}
 memcpy(x,at,sizeof at);double s=log1p(coins/8.)/log1p(1500),g=level<0?-s:s;
 x[12]=g;x[13]=s;for(int j=0;j<11;j++){float d=(g-(j-5)/5.)*5;x[14+j]=expf(-.5f*d*d);}
 x[24+k]=1;x[35]=k/10.f;x[36]=s*k/10;x[37]=at[0]*k/10;x[38]=g*k/10;x[39]=at[1]*s;x[47]=1;clockKnown[0][spot]=0; // x[25] to x[34]: to go
}
static float bonus; // what a Tetris is worth besides, early in training only: see main
static float says(const Board *b,int spot){Cache c;Board x=*b;x.finished=0;x.horizon=spot;float y=cached(&x,&s.target,&c);return bonus?y:fminf(0,y);}
static int both;
static float heard(const Board *b,int spot){float y=says(b,spot);if(both){Board m=flipped(*b);y=fmaxf(y,says(&m,spot));}return y;}
// ---- the deal ----
typedef struct {int least[7];} Prices;
static Prices pool[Pool];
static Prices pricesOf(const double *far){
 int near=0;for(int p=1;p<7;p++)if(far[p]<far[near])near=p;Prices out;static double log_;if(!log_)log_=log(Coin);
 for(int p=0;p<7;p++){double k=p==near?0:ceil(log(far[p]/far[near])/log_-1e-9);out.least[p]=k>OutOfReach?OutOfReach:(int)k;if(p!=near&&!out.least[p])out.least[p]=1;}return out;
}
static void fillPool(void){Pieces r={12345};for(int i=0;i<Pool;i++){double d[7];for(int p=0;p<7;p++)d[p]=-log(uniform(&r)+1e-12);pool[i]=pricesOf(d);}}
typedef struct {int grid,coins[Grid];float q[7][Grid],dead[Grid];Board to[7];} Worths; // each piece's best landing with all coins kept, and what it's worth with fewer
static int landed(const Board *b,int piece,Board *a){Board x=*b;x.score=x.linesCleared=x.tetrises=x.finished=0;x.horizon=100;return choices(&x,piece,a);}
static const Board empty;
// Ready for boards with k to go, and for k - 1, and for an empty one with all to go
static void ready_(Worths *w,int k,double level,int have){
 w->grid=0;if(level==0)w->coins[w->grid++]=0;else for(int i=0;i<Grid;i++){int c=(int)(have*share_[i]+.5f);if(!w->grid||c>w->coins[w->grid-1])w->coins[w->grid++]=c;}
 for(int i=0;i<w->grid;i++){int c=w->coins[i];tell(Apart*i+k,k,level,c);if(k>1)tell(Apart*i+k-1,k-1,level,c);if(k<Goal)tell(Apart*i+Goal,Goal,level,c);w->dead[i]=heard(&empty,Apart*i+Goal)-fall_;}
}
static float worthOf(const Worths *w,const Board *a,int k,int i){int to=k-(a->tetrises>0);return a->finished?w->dead[i]:(to?heard(a,Apart*i+to):0)+(a->tetrises?bonus:0);}
static void worths(const Board *b,int k,double level,int have,Worths *w){
 ready_(w,k,level,have);int all=w->grid-1;
 for(int p=0;p<7;p++){
  Board a[MAXC];int n=landed(b,p,a);float top=-INFINITY;int at=-1;
  for(int i=0;i<n;i++)if(!a[i].finished){float u=worthOf(w,a+i,k,all);if(u>top)top=u,at=i;}
  if(at<0){w->to[p]=*b;w->to[p].tetrises=0;w->to[p].finished=1;}else w->to[p]=a[at];
  w->q[p][all]=at<0?w->dead[all]:top;for(int i=0;i<all;i++)w->q[p][i]=worthOf(w,w->to+p,k,i);
 }
}
static float at_(const Worths *w,const float *line,int coins){int i=0;if(w->grid==1)return line[0];while(i<w->grid-2&&coins>w->coins[i+1])i++;return line[i]+(line[i+1]-line[i])*(coins-w->coins[i])/(float)(w->coins[i+1]-w->coins[i]);}
// Which piece the dealer takes. have: with this piece's own coins. Of two worth the same the cheaper one
static int dealt(const Worths *w,const Prices *c,int have,int way,float *worth){
 int pick=-1;float best=-INFINITY;
 for(int p=0;p<7;p++){int pay=c->least[p];if(pay>have||pay>=OutOfReach)continue;float u=way*at_(w,w->q[p],have-pay);if(u>best+1e-6f||(u>best-1e-6f&&pay<c->least[pick]))best=u,pick=p;}
 *worth=way*best;return pick;
}
static int coinsAt(double level){return (int)floor(fabs(level));}
// What the board is worth before its piece is dealt, by what comes next: the mean over Draws deals
static float ahead_(const Board *b,int k,double level,int saved,Worths *w,unsigned from){
 int have=saved+coinsAt(level);worths(b,k,level,have,w);float sum=0;
 if(level==0)for(int p=0;p<7;p++)sum+=w->q[p][0]/7;else for(int i=0;i<Draws;i++){float u;dealt(w,pool+(from+i)%Pool,have,level<0?-1:1,&u);sum+=u/Draws;}
 return -1/q+keepOn*sum;
}
#ifndef LIBRARY
// ---- training ----
typedef struct {Board b;int k,saved,age,spell;double level;} Game;
typedef struct {Board b;float y,v,level;int k,saved,then;} Seen;
enum {Bank=4096,Long=400,Kinds=5};
static struct {int up,at;double seconds;Game on[Streams];Board bank[Bank];long banked;Pieces dice;double pieces[Kinds],made[Kinds],outs[Kinds],miss;int most;float mean[sizeof(Net)/4];double weight;} t;
static int kindOf(double l){return l==0?0:l>0?l<=5?1:2:l>=-5?3:4;}
static int clean(int j){return j%2==0;} // no random landings, and always from an empty board with ten to go: for the log
static void begin(Game *g,int j){ // a new race, by chance from a board met before
 double u=uniform(&t.dice);g->level=0;g->age=g->spell=g->saved=0;
 if(u>.15){double sum=0;for(int l=1;l<=20;l++)sum+=1./(l+4);double r=uniform(&t.dice)*sum;int l=1;for(;l<20&&(r-=1./(l+4))>0;l++);g->level=uniform(&t.dice)<.5?-l:l;}
 if(clean(j)){g->b=empty;g->k=Goal;return;}
 int c=coinsAt(g->level);u=uniform(&t.dice);if(c&&u>.6)g->saved=u<.9?(int)(c*40*uniform(&t.dice)):(int)exp(log(PileMost)*uniform(&t.dice));
 g->k=uniform(&t.dice)<.3?Goal:1+(int)(uniform(&t.dice)*Goal);g->b=empty;
 if(t.banked&&uniform(&t.dice)<.6){g->b=t.bank[(int)(uniform(&t.dice)*(t.banked<Bank?t.banked:Bank))];if(uniform(&t.dice)<.5)g->b=flipped(g->b);}
}
static void writeMean(unsigned seed){char n[100];sprintf(n,"law-%u-%d.part",seed,t.up);FILE *f=fopen(n,"wb");assert(f&&fwrite(t.mean,sizeof t.mean,1,f)==1&&!fclose(f));char to[100];sprintf(to,"law-%u-%d.bin",seed,t.up);assert(!rename(n,to));}
static void state(unsigned seed,int in){
 char n[100],p[110];sprintf(n,"resume-%u.bin",seed);sprintf(p,"%s.part",n);FILE *f=fopen(in?n:p,in?"rb":"wb");if(!f){assert(in);return;}
 struct {void *at;size_t size;} all[]={{&t,sizeof t},{&s,sizeof s},{&shuffle,sizeof shuffle},{stream,sizeof stream}};for(int i=0;i<4;i++)assert((in?fread(all[i].at,all[i].size,1,f):fwrite(all[i].at,all[i].size,1,f))==1);fclose(f);if(!in)assert(!rename(p,n));
}
static double pieces(double level,int k,int saved){tell(Apart*Grid+k,k,level,saved);return -q*says(&empty,Apart*Grid+k);}
static void sgd(Seen *got){
 for(int e=0;e<EPOCHS;e++){
  for(int i=0;i<N;i++){int k=i+(int)(uniform(&shuffle)*(N-i));Seen x=got[i];got[i]=got[k];got[k]=x;}
  for(int i=0;i<N;i+=MINI){static Table dt;static Net g;memset(&dt,0,sizeof dt);memset(&g,0,sizeof g);
   for(int j=i;j<i+MINI;j++){Cache c;Board b=got[j].b;b.horizon=Apart*Grid;tell(b.horizon,got[j].k,got[j].level,got[j].saved);float d=forward(&b,&s.net,&online,&c)-got[j].y;t.miss+=d*d;d=d>2?2:d<-2?-2:d;back(&c,d,0,&g,&dt,&b);}
   kernelGradient(&g,&dt);update(&g);}}
}
int main(int argc,char **v){
 assert(argc==4&&!strcmp(v[1],"train"));unsigned seed=atoi(v[2]);int updates=atoi(v[3]),every=getenv("KEEP")?atoi(getenv("KEEP")):5000;init(seed);fillPool();
 t.dice.state=seed^0x1b2f77u;for(int j=0;j<Streams;j++)begin(t.on+j,j);state(seed,1);build(&s.net,&online);build(&s.target,&slow);
 double Fade=getenv("FADE")?atof(getenv("FADE")):4000,extra=getenv("BONUS")?atof(getenv("BONUS")):1,near=getenv("NEAR")?atof(getenv("NEAR")):.02;char name[60];sprintf(name,"log-%u.csv",seed);FILE *out=fopen(name,"a");double t0=now()-t.seconds,saved=now();static Seen got[N];
 while(t.up<updates){
  t.up++;double ramp=fmin(1,fmax(0,(t.up-Fade)/(20000.-Fade)));lookTo(exp(log(near)+ramp*(log(1/FAR)-log(near)))); // first 50 pieces ahead, 500 from update 20,000 on
  bonus=extra*fmin(1,fmax(0,(3*Fade-t.up)/(2.*Fade))); // with ten to go and none ever made, one more looks worth nothing: without a bonus it never learned to make them
  int last[Streams];memset(last,-1,sizeof last);
  for(int n=0;n<N;n++){
   int j=t.at;t.at=(t.at+1)%Streams;Game *g=t.on+j;static Worths w;float u;
   got[n]=(Seen){g->b,ahead_(&g->b,g->k,g->level,g->saved,&w,(unsigned)(uniform(&t.dice)*Pool)),0,g->level,g->k,g->saved,-1};
   tell(Apart*Grid,g->k,g->level,g->saved);got[n].v=says(&g->b,Apart*Grid);if(last[j]>=0)got[last[j]].then=n;last[j]=n;
   int have=g->saved+coinsAt(g->level);double far[7];for(int p=0;p<7;p++)far[p]=-log(uniform(&stream[j])+1e-12);Prices c=pricesOf(far);int p=dealt(&w,&c,have,g->level<0?-1:1,&u);
   Board a=w.to[p];g->saved=g->level==0?0:have-c.least[p];if(g->saved>PileMost)g->saved=PileMost;if(g->saved>t.most)t.most=g->saved;
   if(!clean(j)){if(!g->spell&&uniform(&t.dice)<.01)g->spell=1+(int)(6*uniform(&t.dice));
    if(g->spell){g->spell--;Board all[MAXC];int m=landed(&g->b,p,all),live=0;for(int i=0;i<m;i++)if(!all[i].finished)all[live++]=all[i];if(live)a=all[(int)(uniform(&t.dice)*live)];last[j]=-1;}}
   else{int z=kindOf(g->level);t.pieces[z]++;t.made[z]+=a.tetrises>0;t.outs[z]+=a.finished;}
   g->age++;if(a.tetrises)g->k--;int over=a.finished;a.score=a.linesCleared=a.tetrises=a.finished=0;
   if(uniform(&t.dice)<.01&&!over)t.bank[t.banked++%Bank]=a;
   if(over){g->b=empty;g->k=Goal;last[j]=-1;if(!clean(j)||g->age>=Long)begin(g,j);}else{g->b=a;if(!g->k||g->age>=Long){last[j]=-1;begin(g,j);}}
  }
  for(int n=N-1;n>=0;n--){if(got[n].then>=0){Seen *z=got+got[n].then;got[n].y+=keepOn*TRACE*(z->y-z->v);}if(!bonus)got[n].y=fminf(0,got[n].y);}
  sgd(got);ema();t.weight=t.weight?1-.001:0;for(size_t i=0;i<sizeof(Net)/4;i++)t.mean[i]=t.weight*t.mean[i]+(1-t.weight)*((float*)&s.net)[i];if(!t.weight)t.weight=1;
  if(t.up%100==0){fprintf(out,"%d,%.0f,%.4f",t.up,now()-t0,sqrt(t.miss/(100.*N*EPOCHS)));for(int z=0;z<Kinds;z++)fprintf(out,",%.1f,%.0f",t.pieces[z]/fmax(1,t.made[z]),t.outs[z]);
   static const double ls[]={0,2,5,10,20,-2,-5,-10,-20};for(int i=0;i<9;i++)fprintf(out,",%.1f",pieces(ls[i],Goal,0));fprintf(out,",%d\n",t.most);fflush(out);memset(t.pieces,0,sizeof t.pieces);memset(t.made,0,sizeof t.made);memset(t.outs,0,sizeof t.outs);t.miss=0;t.most=0;}
  if(t.up%every==0||t.up==updates)writeMean(seed);
  if(now()-saved>300||t.up==updates){t.seconds=now()-t0;state(seed,0);saved=now();}
 }
}
#else
// ---- for other programs. Boards as 20 rows, the left column the highest bit ----
static Board boardOf(const uint16_t *rows){Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(rows[y]>>(9-x)&1)flip(&b,y,x);return b;}
void lawOpen(const char *file,int ways){init(1);fillPool();both=ways;lookTo(1/FAR);FILE *f=fopen(file,"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);}
// What a board is worth, in pieces, each counted a 500th less than the one before. Less is better
double lawSays(const uint16_t *rows,int k,double level,int saved){Board b=boardOf(rows);tell(Apart*Grid,k,level,saved);return -q*heard(&b,Apart*Grid);}
// The piece that's dealt by these distances, with the worths worked out for just the coins that would be left
int lawDeal(const uint16_t *rows,int k,double level,int saved,const double *far,int *left){
 Board b=boardOf(rows);static Worths w;int have=saved+coinsAt(level),way=level<0?-1:1,pick=-1;Prices c=pricesOf(far);if(level==0){for(int p=0;p<7;p++)if(!c.least[p])pick=p;*left=0;return pick;}
 worths(&b,k,level,have,&w);float best=-INFINITY;
 for(int p=0;p<7;p++){int pay=c.least[p],to=k-(w.to[p].tetrises>0);if(pay>have||pay>=OutOfReach)continue;int rest=have-pay;float u=0;
  if(w.to[p].finished){tell(Apart*Grid,Goal,level,rest);u=heard(&empty,Apart*Grid)-fall_;}else if(to){tell(Apart*Grid,to,level,rest);u=heard(w.to+p,Apart*Grid);}
  u*=way;if(u>best+1e-6f||(u>best-1e-6f&&pay<c.least[pick]))best=u,pick=p;}
 *left=have-c.least[pick];return pick;
}
// Where the network puts a piece, `saved` coins left once it was dealt: of its best `wide` landings the one that's best a piece later, or with 0 the best at once. Returns 1 for a Tetris, -1 if none lives
int lawMove(const uint16_t *rows,int piece,int k,double level,int saved,int wide,uint16_t *to){
 Board b=boardOf(rows),a[MAXC];int n=landed(&b,piece,a),pick=-1;float u[MAXC],top=-INFINITY;tell(Apart*Grid,k,level,saved);if(k>1)tell(Apart*Grid+1,k-1,level,saved);
 for(int i=0;i<n;i++){int made=a[i].tetrises>0;u[i]=a[i].finished?-INFINITY:k==made?0:heard(a+i,Apart*Grid+made);if(u[i]>top)top=u[i],pick=i;}
 if(pick<0)return -1;
 if(wide>1&&!(k==1&&a[pick].tetrises)){static Worths w;top=-INFINITY;int first=pick;for(int c=0;c<wide;c++){int i=-1;for(int j=0;j<n;j++)if(u[j]>-INFINITY&&(i<0||u[j]>u[i]))i=j;if(i<0)break;u[i]=-INFINITY;float v=ahead_(a+i,k-(a[i].tetrises>0),level,saved,&w,0);if(v>top)top=v,first=i;}pick=first;}
 memcpy(to,a[pick].rows,40);return a[pick].tetrises>0;
}
#endif
