/* Luck in the endless game, as the app's players would have it: the endless player with the app's search (endlessapp.c), and pieces dealt by a rule of luck. For tools/luckendless.py.

   luckendless FIRST GAMES PIECES     games of at most PIECES from an empty board, each ended by topping out. PRICE, SEARCH and HEAD as endlessapp.c's; NES=app/nes-value.weights
     A line a game: game, pieces, Tetrises, lines cleared otherwise, 1 if it topped out, push spent (sum of the mean squares of x), the most in one deal, the most it was ever over what its pieces had added, that much left at the end
   WORTH=nes      a piece is worth the points of its best landing, made and in the next 100 pieces by nes-value, never below 0, over 3,700. The app's rule until now
         look     Tetrises made and to come by the endless player's own forecast, the next 100 pieces
         come     Tetrises made and to come, a piece further on counting .99 as much, less the risk of topping out x what an empty board has to come
     The last two value a board both ways round and take the better, as the app's score does
   PULL=s         the odds go as e^(s x worth). RULE=tab TABLE=file LEVEL=l the table's (luckpurse.h) from a budget: START pieces' worth of push at first, and a piece's more with each
   POWER=a,M,sd   instead of a table: the price is sd / 2 root(c) x (S / Mc)^-a
   OWN=n          worths are counted in units of how much this game's own deals differ: the root of the average mean square of worth less its average, each deal counting 1/n, from the level's own in the table's last line
   SLIP=p         any landing at all on that share of moves. LOOSE=t: landings at odds e^(Tetrises made and forecast / t). OTHER=command: another player, src/matchmove.c's
   REPLAY=1       at the end of each game its boards alone are gone over again, and every worth, x and amount saved compared, to the last bit. Then again from half-way with what's saved 1 part in 1,000 off, and with nothing saved: the largest change in any
                  odds after 0, 10, 100 and 1,000 more pieces. A line each on stderr
   MARKS=file     every 500 pieces of every game: game, pieces, push spent so far, saved
   JUDGE=file JUDGE_LIB=lib JUDGE_PRICE=p JUDGE_HEAD=file       with WORTH=look: the dealer judges by this network, whoever plays (luckjudge.c)
   FORECAST=file  instead of games: GAMES episodes from seed FIRST, in the records tools/appforecast.py fits a third output to (WORTH=look)
   KEEP=file      every deal: int32 game and piece number, float32 the push left before it, its push, then int32 the piece dealt, float32 seven worths of each kind, 24 numbers and one more, 1 if the piece topped out */
#define main endlessMain
#include "endlessapp.c"
#undef main
#include "nesvalue.h"
#include "luckpurse.h"
#ifndef PICKED
#define PICKED 0 // 1: `come` is instead the Tetrises made and to come after the landing the endless player likes best at once
#endif
static double none; // what an empty board has to come, Tetrises
typedef struct{double nes,look,come;}Worths;
static double seen(const Board*b,double*look,double*come){Cache c;float q,l;double v=valueOf(b,&q,&l,&c);*look=ofF(&c);*come=q/1.2-exp(l)*none;return v;}
static Worths worthsOf(const Board*b,int piece,int kinds){
 Board c[MAXC];int n=choices(b,piece,c);Worths w={0,0,0};double top=-INFINITY,at=0;
 for(int i=0;i<n;i++){
  double made=c[i].score-b->score>0,a=0,d=0,x;int lines=c[i].linesCleared-b->linesCleared;
  if(kinds&1){double y=0;if(!c[i].finished){float z=nes(c+i,100);y=.5*(z+sqrt(z*z+.01));}y=((int[]){0,40,100,300,1200}[lines]+1000*y)/3700;if(!i||y>w.nes)w.nes=y;}
  if(!(kinds&2))continue;
  if(!c[i].finished){double v=seen(c+i,&a,&d),a2,d2,v2;Board m=turnedRound(c+i);if((v2=seen(&m,&a2,&d2))>v)a=a2,d=d2,v=v2;v+=1200*made;if(PICKED&&v>top)top=v,at=a+made;}else if(PICKED&&dead()>top)top=dead(),at=0;
  a+=made;d+=made;if(!i||a>w.look)w.look=a;if(!i||d>w.come)w.come=d;}
 if(PICKED)w.come=at;
 return w;}
static void(*judgeWorth)(const uint16_t*,const uint32_t*,double*); // JUDGE: another network's word for what a piece is worth
static FILE*ask,*told_;
#include <unistd.h>
static void other(const char*cmd){int a[2],b[2];assert(!pipe(a)&&!pipe(b));if(!fork()){dup2(a[0],0);dup2(b[1],1);close(a[1]);close(b[0]);execl("/bin/sh","sh","-c",cmd,(char*)0);_exit(1);}close(a[0]);close(b[1]);ask=fdopen(a[1],"w");told_=fdopen(b[0],"r");}
static uint64_t dice;static double dieRoll(void){return(mix64(dice+=0x9e3779b97f4a7c15ull)>>11)*0x1p-53;}
static double slip,loose;
typedef struct{Board b;int q;double left,x[7],w[7];}Past;static Past*past;static long pasts,room_;
static void replay(const Purse*t,int g,int kinds,int k,double level,double add,double start){
 double left=start;long wrong=0;long double sum=start;double off=0;
 for(long n=0;n<pasts;n++){char r[61];for(int y=0;y<20;y++)sprintf(r+3*y,"%03x",past[n].b.rows[y]);Board b=fromRows(r);double w[7],x[7];for(int i=0;i<7;i++){Worths v=worthsOf(&b,i,kinds);w[i]=k==1?v.look:k?v.come:v.nes;}
  left+=add;sum+=add;double had=left,m=purseDeal(t,w,left,level,x);left-=m;sum-=m;off=fmax(off,fabs((double)(sum-left)));wrong+=had!=past[n].left||memcmp(w,past[n].w,sizeof w)||memcmp(x,past[n].x,sizeof x);}
 fprintf(stderr,"game %d: %ld deals gone over, %ld differ, rounding of what's saved at most %.2g of a piece's worth",g,pasts,wrong,off/add);
 for(int way=0;way<2;way++){long half=pasts/2;double s=way?add:past[half].left*1.001,far[4]={0};for(long n=half;n<pasts;n++){double x[7],p[7],q[7],m=purseDeal(t,past[n].w,s,level,x);purseOdds(x,p);purseOdds(past[n].x,q);for(int j=0;j<4;j++)if(n-half>=((int[]){0,10,100,1000})[j])for(int i=0;i<7;i++)far[j]=fmax(far[j],fabs(p[i]-q[i]));s+=add-m;}
  fprintf(stderr,"; %s: %.2g %.2g %.2g %.2g",way?"from nothing":"a thousandth off",far[0],far[1],far[2],far[3]);}
 fputc('\n',stderr);}
static void lands(const Board*b,int piece,Board*o){
 if(ask){char r[70];int tetris,dead;fputs("1\n",ask);for(int y=0;y<20;y++)fprintf(ask,"%03x",b->rows[y]);fprintf(ask,",%d\n",piece);fflush(ask);assert(fscanf(told_," %60[^,],%d,%d%*[^\n]",r,&tetris,&dead)==3);*o=fromRows(r);o->finished=dead;return;}
 if(!(slip>0&&dieRoll()<slip)&&!(loose>0)){moveOn(b,piece,o);return;}
 Board c[MAXC];int n=choices(b,piece,c);if(!n){*o=*b;o->finished=1;return;}if(!(loose>0)){*o=c[(int)(dieRoll()*n)];int out=o->finished;*o=clean(*o);o->finished=out;return;}
 double v[MAXC],top=-INFINITY,sum=0;for(int i=0;i<n;i++){double l=0,t,d;v[i]=0;if(!c[i].finished){double y=seen(c+i,&l,&d);Board m=turnedRound(c+i);if(seen(&m,&t,&d)>y)l=t;v[i]=l+(c[i].score>b->score);}top=fmax(top,v[i]);}for(int i=0;i<n;i++)sum+=v[i]=exp((v[i]-top)/loose);
 double u=dieRoll()*sum;int k=0;for(;k<n-1&&(u-=v[k])>=0;k++);*o=c[k];int out=o->finished;*o=clean(*o);o->finished=out;}
// endlessapp.c's `forecast`, records and all, with every piece dealt by the rule: what the third output is fitted on for a player who meets this dealer
static void follow100Lucky(const Purse*t,double level,double add,int seed,long episodes,const char*name){
 enum{After=200,Marks=12};static const int mark[Marks]={0,1,2,4,7,12,20,30,45,60,80,100};
 FILE*f=fopen(name,"wb");assert(f);Pieces luck={(uint32_t)seed*2654435761u};Board b=clean((Board){0});double left=0;
 for(long e=0;e<episodes;e++){
  int spoil=e%4?(int)(uniform(&luck)*17):0,m=0,made[After+1]={0},died=After+1;float record[Marks][9+D];if(e%4==0)b=clean((Board){0}),left=0;
  for(int n=-spoil;n<After;n++){
   double w[7],x[7],p[7];if(judgeWorth)judgeWorth(b.rows,b.cols,w);else for(int i=0;i<7;i++)w[i]=worthsOf(&b,i,2).look;
   left+=add;left-=purseDeal(t,w,left,level,x);purseOdds(x,p);double u=uniform(&luck);int q=0;for(;q<6&&(u-=p[q])>=0;q++);
   if(n<0){Board c[MAXC];int k=choices(&b,q,c);if(!k){n=-1;continue;}Board o=c[(int)(uniform(&luck)*k)];if(o.finished){n=-1;continue;}b=clean(o);continue;}
   if(m<Marks&&mark[m]==n){float*r=record[m++];Cache c;float v,l;valueOf(&b,&v,&l,&c);r[0]=e;r[1]=n;r[2]=maxHeight(&b);r[3]=0;for(int y=0;y<20;y++)r[3]+=__builtin_popcount(b.rows[y]);r[4]=buried(&b);r[5]=v;r[6]=l;memcpy(r+9,c.sum,D*sizeof(float));}
   Board o;moveOn(&b,q,&o);if(o.finished){died=n;for(int k=n+1;k<=After;k++)made[k]=made[n];b=clean((Board){0});left=0;break;}
   int cells=0;for(int y=0;y<20;y++)cells+=__builtin_popcount(o.rows[y])-__builtin_popcount(b.rows[y]);made[n+1]=made[n]+(cells==-36);b=o;
  }
  for(int k=0;k<m;k++){int n=mark[k];record[k][7]=made[n+100]-made[n];record[k][8]=died<n+100;fwrite(record[k],sizeof(float),9+D,f);}
 }
 fclose(f);}
int main(int argc,char**argv){
 assert(argc==4&&getenv("PRICE")&&getenv("HEAD"));initTables();initBasis();FILE*f=fopen(getenv("MODEL"),"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
 setPrice(atof(getenv("PRICE")));refresh();deeper();f=fopen(getenv("HEAD"),"rb");assert(f&&fread(head,4,D+1,f)==D+1);fclose(f);if(getenv("SEARCH"))keepBest=atoi(getenv("SEARCH"));nesOpen(getenv("NES"));
 {Board e={0};double a,b;e.horizon=1;none=0;seen(&e,&a,&b);none=b;}
 const char*kind=getenv("WORTH")?getenv("WORTH"):"nes";int k=!strcmp(kind,"nes")?0:!strcmp(kind,"look")?1:2;double pull=getenv("PULL")?atof(getenv("PULL")):0,level=getenv("LEVEL")?atof(getenv("LEVEL")):0,add=.0425*.0425*level*level,start=getenv("START")?atof(getenv("START"))*add:0;
 slip=getenv("SLIP")?atof(getenv("SLIP")):0;loose=getenv("LOOSE")?atof(getenv("LOOSE")):0;if(getenv("OTHER"))other(getenv("OTHER"));FILE*marks=getenv("MARKS")?fopen(getenv("MARKS"),"w"):0;double own=getenv("OWN")?atof(getenv("OWN")):0,power[3];int pow_=getenv("POWER")&&sscanf(getenv("POWER"),"%lf,%lf,%lf",power,power+1,power+2)==3;
 if(getenv("JUDGE")){assert(k==1&&!getenv("KEEP")&&!getenv("REPLAY"));void*lib=dlopen(getenv("JUDGE_LIB"),RTLD_NOW|RTLD_LOCAL);if(!lib){fprintf(stderr,"%s\n",dlerror());return 1;}
  static Net other_;float third[D+1];f=fopen(getenv("JUDGE"),"rb");assert(f&&fread(&other_,sizeof other_,1,f)==1&&fgetc(f)==EOF);fclose(f);f=fopen(getenv("JUDGE_HEAD"),"rb");assert(f&&fread(third,4,D+1,f)==D+1);fclose(f);
  ((void(*)(const void*,double,const float*))dlsym(lib,"judgeSet"))(&other_,atof(getenv("JUDGE_PRICE")),third);judgeWorth=(void(*)(const uint16_t*,const uint32_t*,double*))dlsym(lib,"judgeWorth");}
 static Purse t;int tab=getenv("TABLE")!=0;if(tab)purseRead(&t,getenv("TABLE"));FILE*keep=getenv("KEEP")?fopen(getenv("KEEP"),"wb"):0;int kinds=keep?3:k?2:1;long pieces=atol(argv[3]);
 if(getenv("FORECAST")){follow100Lucky(&t,level,add,atoi(argv[1]),atol(argv[2]),getenv("FORECAST"));return 0;}
 for(int g=atoi(argv[1]),e=g+atoi(argv[2]);g<e;g++){
  LongPieces r={mix64(g+0x51d3ull)};Board b=clean((Board){0});long n=0;int made=0,other=0,out=0;dice=mix64(g*7919ull+17);double usual=purseUsual(&t,level),fair=usual;double spent=0,most=0,over=-1e9,left=start;
  while(n<pieces&&!out){
   double w[3][7]={{0}},x[7],p[7],m=0,mean=0;if(judgeWorth)judgeWorth(b.rows,b.cols,w[1]);else for(int i=0;i<7;i++){Worths v=worthsOf(&b,i,kinds);w[0][i]=v.nes;w[1][i]=v.look;w[2][i]=v.come;}
   left+=add;double had=left;
   double sq=0,z7[7];for(int i=0;i<7;i++)mean+=w[k][i]/7;for(int i=0;i<7;i++)sq+=(w[k][i]-mean)*(w[k][i]-mean)/7;mean=0;
   if(own&&tab){usual+=(sq-usual)/own;double r=sqrt(fair/usual);for(int i=0;i<7;i++)z7[i]=w[k][i]*r;m=purseDeal(&t,z7,left,level,x);}
   else if(pow_)m=pursePower(power[0],power[1],power[2],w[k],left,level,x);
   else if(tab)m=purseDeal(&t,w[k],left,level,x);
   else{for(int i=0;i<7;i++)mean+=w[k][i]/7;for(int i=0;i<7;i++)x[i]=pull*(w[k][i]-mean),m+=x[i]*x[i]/7;}
   if(getenv("REPLAY")){if(!n)pasts=0;if(pasts==room_)past=realloc(past,(room_=2*room_+1024)*sizeof*past);Past*a=past+pasts++;a->b=b;a->left=left;memcpy(a->x,x,sizeof x);memcpy(a->w,w[k],sizeof a->w);}
   purseOdds(x,p);left-=m;spent+=m;most=fmax(most,m);over=fmax(over,-left);
   uint64_t z=mix64(r.state+=0x9e3779b97f4a7c15ull);double u=(z>>11)*0x1p-53;int q=0;for(;q<6&&(u-=p[q])>=0;q++);
   Board o;lands(&b,q,&o);n++;if(marks&&n%500==0)fprintf(marks,"%d,%ld,%.6g,%.6g\n",g,n,spent,left);out=o.finished;
   if(!out){int d=40;for(int y=0;y<20;y++)d+=10*0+__builtin_popcount(b.rows[y])*10-__builtin_popcount(o.rows[y])*10;d/=100;if(d==4)made++;else other+=d;b=o;}
   if(keep){int32_t h[2]={g,n-1};float y[2]={had,m};int32_t q4=q;float v[22];for(int a=0;a<3;a++)for(int i=0;i<7;i++)v[7*a+i]=w[a][i];v[21]=out;fwrite(h,4,2,keep);fwrite(y,4,2,keep);fwrite(&q4,4,1,keep);fwrite(v,4,22,keep);}
  }
  if(getenv("REPLAY"))replay(&t,g,kinds,k,level,add,start);
  printf("%d,%ld,%d,%d,%d,%.6f,%.6f,%.3g,%.6f\n",g,n,made,other,out,spent,most,over,left);fflush(stdout);
 }
 if(keep)fclose(keep);return 0;
}
