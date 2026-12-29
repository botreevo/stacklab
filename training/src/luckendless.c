/* Luck in the endless game, as the app's players would have it: the endless player with the app's search (endlessapp.c), and pieces dealt by a rule of luck. For tools/luckendless.py.

   luckendless FIRST GAMES PIECES     games of at most PIECES from an empty board, each ended by topping out. PRICE, SEARCH and HEAD as endlessapp.c's; NES=app/nes-value.weights
     A line a game: game, pieces, Tetrises, lines cleared otherwise, 1 if it topped out, push spent (sum of the mean squares of x), the most in one deal, the most it was ever over what its pieces had added, that much left at the end
   WORTH=nes      a piece is worth the points of its best landing, made and in the next 100 pieces by nes-value, never below 0, over 3,700. The app's rule until now
         look     Tetrises made and to come by the endless player's own forecast, the next 100 pieces
         come     Tetrises made and to come, a piece further on counting .99 as much, less the risk of topping out x what an empty board has to come
     The last two value a board both ways round and take the better, as the app's score does
   PULL=s         the odds go as e^(s x worth). RULE=tab TABLE=file LEVEL=l the table's (luckpurse.h) from a budget: START pieces' worth of push at first, and a piece's more with each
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
int main(int argc,char**argv){
 assert(argc==4&&getenv("PRICE")&&getenv("HEAD"));initTables();initBasis();FILE*f=fopen(getenv("MODEL"),"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
 setPrice(atof(getenv("PRICE")));refresh();deeper();f=fopen(getenv("HEAD"),"rb");assert(f&&fread(head,4,D+1,f)==D+1);fclose(f);if(getenv("SEARCH"))keepBest=atoi(getenv("SEARCH"));nesOpen(getenv("NES"));
 {Board e={0};double a,b;e.horizon=1;none=0;seen(&e,&a,&b);none=b;}
 const char*kind=getenv("WORTH")?getenv("WORTH"):"nes";int k=!strcmp(kind,"nes")?0:!strcmp(kind,"look")?1:2;double pull=getenv("PULL")?atof(getenv("PULL")):0,level=getenv("LEVEL")?atof(getenv("LEVEL")):0,add=.0425*.0425*level*level,start=getenv("START")?atof(getenv("START"))*add:0;
 static Purse t;int tab=getenv("TABLE")!=0;if(tab)purseRead(&t,getenv("TABLE"));FILE*keep=getenv("KEEP")?fopen(getenv("KEEP"),"wb"):0;int kinds=keep?3:k?2:1;long pieces=atol(argv[3]);
 for(int g=atoi(argv[1]),e=g+atoi(argv[2]);g<e;g++){
  LongPieces r={mix64(g+0x51d3ull)};Board b=clean((Board){0});long n=0;int made=0,other=0,out=0;double spent=0,most=0,over=-1e9,left=start;
  while(n<pieces&&!out){
   double w[3][7],x[7],p[7],m=0,mean=0;for(int i=0;i<7;i++){Worths v=worthsOf(&b,i,kinds);w[0][i]=v.nes;w[1][i]=v.look;w[2][i]=v.come;}
   left+=add;double had=left;
   if(tab)m=purseDeal(&t,w[k],left,level,x);
   else{for(int i=0;i<7;i++)mean+=w[k][i]/7;for(int i=0;i<7;i++)x[i]=pull*(w[k][i]-mean),m+=x[i]*x[i]/7;}
   purseOdds(x,p);left-=m;spent+=m;most=fmax(most,m);over=fmax(over,-left);
   uint64_t z=mix64(r.state+=0x9e3779b97f4a7c15ull);double u=(z>>11)*0x1p-53;int q=0;for(;q<6&&(u-=p[q])>=0;q++);
   Board o;moveOn(&b,q,&o);n++;out=o.finished;
   if(!out){int d=40;for(int y=0;y<20;y++)d+=10*0+__builtin_popcount(b.rows[y])*10-__builtin_popcount(o.rows[y])*10;d/=100;if(d==4)made++;else other+=d;b=o;}
   if(keep){int32_t h[2]={g,n-1};float y[2]={had,m};int32_t q4=q;float v[22];for(int a=0;a<3;a++)for(int i=0;i<7;i++)v[7*a+i]=w[a][i];v[21]=out;fwrite(h,4,2,keep);fwrite(y,4,2,keep);fwrite(&q4,4,1,keep);fwrite(v,4,22,keep);}
  }
  printf("%d,%ld,%d,%d,%d,%.6f,%.6f,%.3g,%.6f\n",g,n,made,other,out,spent,most,over,left);fflush(stdout);
 }
 if(keep)fclose(keep);return 0;
}
