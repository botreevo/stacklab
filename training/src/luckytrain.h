/* Training under the budget rule of luck (luckpurse.h), for both.c and selfprice.c with -DLUCKY=1 and one thread. What's saved goes with each board. In the environment:
     LEVEL, TABLE        the level of luck and the rule's table
     JUDGE_LIB           src/luckjudge.c as a library
     JUDGE, JUDGE_PRICE, JUDGE_HEAD     the network that says what a piece is worth, its price in points and its third output: a dealer that never changes
     JUDGE=own           the dealer judges by the network being trained: its slow copy as of the last multiple of 10 updates, at today's price. JUDGE_HEAD is only the third output to begin with
   The third output (Tetrises in the next 100 pieces) is fitted anew as training goes, whoever judges, on boards of ordinary games and clean ones that no random landing followed within the 100 pieces: a constant
   and a multiple of the points to come, plus a correction kept small. Boards count half as much Fade updates later. It never touches the rest of the network. */
#include "luckpurse.h"
enum{Window=100,Watched=Streams+8,Dim=D+1};static const double Fade=1000,Shrink=2e5,Enough=3e4;
static Purse purse;static double curveY[PS],curveD[PS],luckLevel,luckAdd;static int ownJudge;
enum{Judges=8};static int judges=1; // JUDGES=n in the environment: that many threads ask what pieces are worth, each a copy of the library of its own (JUDGE_LIB, then JUDGE_LIB.1 and so on). Nothing learned depends on it
static void(*judgeSet[Judges])(const void*,double,const float*);static void(*judgeWorth[Judges])(const uint16_t*,const uint32_t*,double*);
static double asked[Watched][7]; // what each game's next seven pieces are worth
// Asks for n games' boards: game k's is at b + k. None of them depends on another.
static void ask(const Board*b,int first,int from,int n,int of){
#pragma omp parallel for num_threads(judges) schedule(static,1)
 for(int t=0;t<judges;t++)for(int i=t;i<n;i+=judges){int k=(from+i)%of;judgeWorth[t](b[k].rows,b[k].cols,asked[first+k]);}}
static struct{
 double a[Dim][Dim],y[Dim],weight;float head[Dim];                       // sums for the fit, and the third output
 struct{Board b[Window];int made[Window];long n;int total;}ring[Watched];
 double pieces,spent,over,forecast,came,square,judged,spread;            // since the last line of the log
 Pieces dice;
}lucky;
static void sums(const Board*b,double*z){Cache c;Board a=*b;a.horizon=1;cached(&a,&s.target,&c);for(int j=0;j<D;j++)z[j]=c.sum[j];z[D]=1;}
static double third(const double*z){double f=0;for(int j=0;j<Dim;j++)f+=lucky.head[j]*z[j];return f<0?0:f;}
static void lesson100(const Board*b,int made){
 double z[Dim];sums(b,z);double f=third(z);lucky.forecast+=f;lucky.came+=made;lucky.square+=(f-made)*(f-made);lucky.judged++;
 for(int i=0;i<Dim;i++){lucky.y[i]+=z[i]*made;for(int j=0;j<=i;j++)lucky.a[i][j]+=z[i]*z[j];}lucky.weight++;}
// Game k played board b on, with a Tetris or not, and died or not. broken: the landing was a random one.
static void watch(int k,const Board*b,int tetris,int dead,int broken){
 if(broken){lucky.ring[k].n=lucky.ring[k].total=0;return;}
 long n=lucky.ring[k].n;lucky.ring[k].b[n%Window]=*b;lucky.ring[k].made[n%Window]=lucky.ring[k].total;n=++lucky.ring[k].n;lucky.ring[k].total+=tetris;
 if(dead){for(long i=n>Window?n-Window:0;i<n;i++)lesson100(lucky.ring[k].b+i%Window,lucky.ring[k].total-lucky.ring[k].made[i%Window]);lucky.ring[k].n=lucky.ring[k].total=0;}
 else if(n>=Window)lesson100(lucky.ring[k].b+n%Window,lucky.ring[k].total-lucky.ring[k].made[n%Window]);}
static void solve(int n,double*m,double*v){ // m x = v, m symmetric and positive, by elimination. The answer is left in v
 for(int i=0;i<n;i++){double p=m[i*n+i];assert(p>0);for(int r=i+1;r<n;r++){double f=m[r*n+i]/p;if(!f)continue;for(int c=i;c<n;c++)m[r*n+c]-=f*m[i*n+c];v[r]-=f*v[i];}}
 for(int i=n;i--;){for(int c=i+1;c<n;c++)v[i]-=m[i*n+c]*v[c];v[i]/=m[i*n+i];}}
static void fitThird(void){
 if(lucky.weight<Enough)return;
 static double a[Dim][Dim],m[Dim*Dim];double q[Dim],aq[Dim]={0},one[4]={0},two[2]={0},d[Dim];
 for(int i=0;i<Dim;i++)for(int j=0;j<=i;j++)a[i][j]=a[j][i]=lucky.a[i][j];
 for(int j=0;j<Dim;j++)q[j]=s.target.out[j];for(int i=0;i<Dim;i++)for(int j=0;j<Dim;j++)aq[i]+=a[i][j]*q[j];
 for(int i=0;i<Dim;i++)one[0]+=q[i]*aq[i],two[0]+=q[i]*lucky.y[i];one[1]=one[2]=aq[D];one[3]=a[D][D];two[1]=lucky.y[D];solve(2,one,two);
 for(int i=0;i<Dim;i++){d[i]=lucky.y[i]-two[0]*aq[i]-two[1]*a[i][D];for(int j=0;j<Dim;j++)m[i*Dim+j]=a[i][j];if(i<D){double mean=a[i][D]/a[D][D];m[i*Dim+i]+=Shrink*(a[i][i]/a[D][D]-mean*mean)+1e-6*a[D][D];}}
 solve(Dim,m,d);for(int j=0;j<Dim;j++)lucky.head[j]=two[0]*q[j]+(j==D?two[1]:0)+d[j];}
static void judgeNow(void){
#pragma omp parallel for num_threads(judges) schedule(static,1)
 for(int t=0;t<judges;t++)judgeSet[t](&s.target,price,lucky.head);}
// The odds a board's next piece is dealt at, and what is left saved after it.
static double luckOdds(const Board*b,const double*w,double*p){
 double x[7],left=b->saved+luckAdd,mean=0,sd=0;double m=purseSolve(&purse,curveY,curveD,w,left,luckLevel,x);purseOdds(x,p);lucky.over=fmax(lucky.over,m-left);
 for(int i=0;i<7;i++)mean+=w[i]/7;for(int i=0;i<7;i++)sd+=(w[i]-mean)*(w[i]-mean)/7;lucky.spread+=sqrt(sd);lucky.spent+=m;lucky.pieces++;return left-m;}
static int luckDeal(const double*p){double u=uniform(&lucky.dice);for(int i=0;i<6;i++)if((u-=p[i])<0)return i;return 6;}
static void luckOpen(unsigned seed){
 assert(getenv("LEVEL")&&getenv("TABLE")&&getenv("JUDGE_LIB")&&getenv("JUDGE")&&getenv("JUDGE_HEAD"));luckLevel=atof(getenv("LEVEL"));luckAdd=.0425*.0425*luckLevel*luckLevel;purseRead(&purse,getenv("TABLE"));purseCurve(&purse,luckLevel,curveY,curveD);
 if(getenv("JUDGES"))judges=atoi(getenv("JUDGES"));assert(judges>0&&judges<=Judges);
 for(int t=0;t<judges;t++){char file[500];snprintf(file,sizeof file,t?"%s.%d":"%s",getenv("JUDGE_LIB"),t);void*lib=dlopen(file,RTLD_NOW|RTLD_LOCAL);if(!lib){fprintf(stderr,"%s\n",dlerror());exit(1);}long(*size)(void)=(long(*)(void))dlsym(lib,"judgeSize");judgeSet[t]=(void(*)(const void*,double,const float*))dlsym(lib,"judgeSet");
 judgeWorth[t]=(void(*)(const uint16_t*,const uint32_t*,double*))dlsym(lib,"judgeWorth");assert(size&&judgeSet[t]&&judgeWorth[t]&&size()==sizeof(Net));}
 FILE*f=fopen(getenv("JUDGE_HEAD"),"rb");assert(f&&fread(lucky.head,4,Dim,f)==Dim&&fgetc(f)==EOF);fclose(f);ownJudge=!strcmp(getenv("JUDGE"),"own");lucky.dice.state=seed^0x6a09e667u;
 if(!ownJudge){static Net n;f=fopen(getenv("JUDGE"),"rb");assert(f&&fread(&n,sizeof n,1,f)==1&&fgetc(f)==EOF&&getenv("JUDGE_PRICE"));fclose(f);for(int t=0;t<judges;t++)judgeSet[t](&n,atof(getenv("JUDGE_PRICE")),lucky.head);}}
static void luckNext(long update){double k=exp2(-1./Fade);lucky.weight*=k;for(int i=0;i<Dim;i++){lucky.y[i]*=k;for(int j=0;j<=i;j++)lucky.a[i][j]*=k;}if(update%10==0){fitThird();if(ownJudge)judgeNow();}}
static void saveThird(const char*name){FILE*f=fopen(name,"wb");assert(f&&fwrite(lucky.head,4,Dim,f)==Dim&&!fclose(f));}
