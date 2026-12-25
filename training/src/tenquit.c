/* Perfect tens with restarts, without search: what counts is pieces for each ten, those of games given up too.
     tenquit MODEL COST FIRST GAMES     a line a game: game,pieces,chance (true odds of a ten where it stopped, 0 if lost),quit,changed,won: by COST's own reckoning, how much more chance the landings played are worth than those with the best chance
   COST=none: the landing with the best chance, never given up. Or a file by tools/tenquit.py: a small network's answer for what going on from a board will cost, C, in chance: the price of
   the pieces it will play and the chance thrown away by giving up. A landing is worth its chance less SCALE (1) x C, the most is played, and the game is given up when its chance less all of C is under 0.
   Once the chance is known exactly it goes on to the end if chance is over the price of the pieces to come, and stops there: chance and all those pieces count.
   PATHS=file: 102 float32 a game as tenplay's EVERY, but with the pieces to the end in pieces. KEEP=file: one board in four: int32 game, int32 to come, float32 chance (true odds), 64 float32, the last sums. These are of games played on when they'd be given up.
   PRICE=r with COST=none, only for the last step. Built as src/tenplay.c. env TEN_TABLE, DEPTH */
#define ONLYVAL 1
#include "eval.c"
enum{In=66,Hid=32};static struct{float price,mean[In],scale[In],a[Hid][In],b[Hid],c[Hid][Hid],d[Hid],e[Hid],f;}fix;
static const float Real=1.3f; /* hunts by this network end in 1.3 times as many tens as it says, at any number to come */
static float soft(float x){return x/(1+fabsf(x));}
static float costs(const float*h,float q,int n){float x[In],y[Hid],z[Hid],o=fix.f;memcpy(x,h,256);x[64]=logf(q+1e-7f);x[65]=n/100.f;for(int i=0;i<In;i++)x[i]=(x[i]-fix.mean[i])*fix.scale[i];
 for(int i=0;i<Hid;i++){float s=fix.b[i];for(int j=0;j<In;j++)s+=fix.a[i][j]*x[j];y[i]=soft(s);}for(int i=0;i<Hid;i++){float s=fix.d[i];for(int j=0;j<Hid;j++)s+=fix.c[i][j]*y[j];z[i]=soft(s);}for(int i=0;i<Hid;i++)o+=fix.e[i]*z[i];
 return fix.price*n/(1+expf(-o));} // the most it can cost is every piece to the end
static double exact(const Board*b,int n){float v;double sum=0;if(tenKnown(b,n,&v))return v;for(int q=0;q<7;q++){Board a[MAXC];int m=choices(b,q,a);double top=0;for(int j=0;j<m;j++){double u=exact(a+j,n-1);if(u>top)top=u;}sum+=top;}return sum/7;}
static float chance(const Board*b,int n,float*h){float v;if(tenKnown(b,n,&v)){h[0]=NAN;return 12.25f*v;}if(n<=3){h[0]=NAN;return 12.25f*exact(b,n);} /* the kind ending deals the last three, and 12.25 is for a chance before it */Board x=*b;x.horizon=n;Cache c;cacheAt=0;float z=cached(&x,nets,&c);memcpy(h,c.sum,256);_Static_assert(sizeof c.sum==256,"64 sums");return fminf(1,Real*12.25f*tenChance(z));}
int main(int argc,char**argv){assert(argc==5);char*m[]={"","",argv[1]};setup(3,m);tenSetup();if(getenv("DEPTH"))tenDepth=atoi(getenv("DEPTH"));int by=strcmp(argv[2],"none"),first=atoi(argv[3]),games=atoi(argv[4]);float scale=getenv("SCALE")?atof(getenv("SCALE")):1;
 if(by){FILE*f=fopen(argv[2],"rb");assert(f&&fread(&fix,sizeof fix,1,f)==1);fclose(f);}float price=by?fix.price:getenv("PRICE")?atof(getenv("PRICE")):0;FILE*paths=getenv("PATHS")?fopen(getenv("PATHS"),"wb"):0,*keep=getenv("KEEP")?fopen(getenv("KEEP"),"wb"):0;
 for(int g=first;g<first+games;g++){Pieces r={mix64(g+0x7e4ull)};Board b={0};int pieces=0,quit=0,changed=0;double won=0;float got=0,every[102],h[64];for(int i=0;i<100;i++)every[i]=-1;float q=chance(&b,100,h);
  for(int n=100;;){every[100-n]=q/12.25f;if(keep&&n<100&&(mix64(g*131ull+n)&3)==0){int a[2]={g,n};fwrite(a,4,2,keep);fwrite(&q,4,1,keep);fwrite(h,4,64,keep);}
   if(by&&n<100&&!quit&&q<costs(h,q,n)){quit=1;if(!keep)break;}
   int p=nextPiece(&r);static Board a[MAXC];int m=choices(&b,p,a),best=-1,safe=-1;float top=-1e9,high=-1,plain=0,H[64];pieces++;n--;
   for(int j=0;j<m;j++){float u[64],c=chance(a+j,n,u);if(c<=0)continue;float w=c;if(by)w-=u[0]!=u[0]?fminf(c,price*n):scale*costs(u,c,n);if(c>high)high=c,safe=j,plain=w;if(w>top)top=w,best=j,q=c,memcpy(H,u,256);}
   if(best<0)break;changed+=best!=safe;won+=fmaxf(0,top)-fmaxf(0,plain);b=a[best];memcpy(h,H,256);if(h[0]!=h[0]){every[100-n]=-1;if(q>price*n)got=q,pieces+=n;break;}}
  printf("%d,%d,%.6g,%d,%d,%.6g\n",g,pieces,got,quit,changed,won);if(paths){every[100]=pieces;every[101]=got/12.25f;fwrite(every,4,102,paths);}}
 if(paths)fclose(paths);if(keep)fclose(keep);}
