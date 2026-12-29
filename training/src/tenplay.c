/* Plays for ten Tetrises in 100 pieces, the last a known I (TEN=1, ten.h).
   tenplay FIRST GAMES LOOK MODEL...    More models are averaged (the log of the chance). LOOK=0: the landing with the best value. LOOK=n: the best n of those are valued again by the
   mean over the next piece of its best reply. A line for each game: game,left,made,chance,ten. The chance is the exact one of the first
   board that has it, or that has 3 pieces to come (0 if the game was lost before), left the pieces then to come and made the Tetrises by then. ten is
   how it ended. The mean chance and the mean of ten estimate the same thing, the first with far less noise.
   TRACK=file adds ten float32 a game: the chance after 10, 20, ... 90 pieces as the network sees it, and the exact one after 97, all before
   the next piece is seen. For src/kind.c.
   EVERY=file adds 102 float32 a game for tools/newgame.py, as TRACK in src/goals.c does, but the last is the exact chance.
   CLAIMS=file adds three float32 for one board in five: pieces to come, the chance as app-luck/ten-luck.js has it (counted out only from four
   pieces to come), and what came of it, the exact chance once known. A game that's lost by the table plays on while the network has hope.
   DEPTH=4 leaves the player the exact chances from only 4 pieces to come, as app-luck/ten-luck.js has them; then left is 4 or fewer.
   KIND=1 deals the last three pieces as the game does while ten is possible: n types that work come up n times in 4 third from last, and
   only the one that works second from last. chance stays the plain one, so ten should average 12.25 times it.
   LATE=file: from ten pieces to come, with one Tetris to make, every landing of all seven pieces with 4 to 9 to come after it that isn't
   plainly dead: uint64, the pieces to come << 40 with the lowest four rows below (bit 10y+9-column), and its chance, float32. For tools/tenlate.py.
   LATENET=file: with one Tetris to make and 4 to 9 pieces to come the player and CLAIMS (which adds .5 to the pieces to come there) go by this small network (tools/tenlate.py, H1 and H2 its
   layers, 96 and 48) instead. For use with DEPTH=3, so that chances are counted out only from three pieces to come.
   SAYS=8: CLAIMS go by exact chances from 8 pieces to come, as app-luck/ten-luck.js does, and .5 is added to the pieces to come there. With DEPTH=8 that's its player.
   BOARDS=file, with CLAIMS: twenty uint16, the rows of each of those boards, in the same order.
   TRIO=name: each game is played three times from 11 pieces to come, with exact chances from 3, 10 and 8, to name-3.csv, -10.csv and standard output. CLAIMS are of the last.
   COUNT=20000: from 9 pieces to come after the landing (8 with one Tetris to make), all landings are counted out when that takes so many boards or fewer, as `rate` does in app-luck/ten-luck.js.
   Then it plays perfectly, and chance is that count. CLAIMS' last column is counted for the boards after it too. Not with TRIO.
   AGAIN=file, the same games' lines from a run without COUNT: only those not settled with 10 or more to come are played, as COUNT can't change the others. tools/tenmerge.py puts them back together.
   DEEP=.03: with 10 or more to come after the landing, the best 5 within 1.5 in the log of the chance are valued as with LOOK. Those within .03 of the best by that are then looked at another piece ahead, and the best of these is played.
   QUICK=8,.645,1 with DEEP and CURVE: the near ties are also played on 8 times for STEPS (6) pieces by the network alone, the same pieces for each and their luck taken out. The one with the highest
   .645 x its mean over the mean of all of them + 1 x ln(its value three ahead) is played. CURVE: the chance with 10 to come, as src/tenmore.c has it.
   WIDER=3,1 with DEEP: that third piece ahead with 3 replies within 1 of the best, and next to no pruning.
   SLIPS=10,60,.3,.1: an untidy start. The first 10 to 60 pieces, any number alike, are placed by the network alone without a search, and .3 of them go to a landing picked blindly from all with at least .1 of the best one's chance. CLAIMS begin after them.
   LUCKY=10,80,1.4691: a lucky start. The first 10 to 80 pieces, any number alike, are dealt by luck as the app deals them: the odds go as the chance after a piece's best landing, none less than a thousandth of the best one's,
   to that power (1.4691 is level +20, .5608 +10, .27657 +5). Even pieces from there. CLAIMS begin after them.
   LUCK=1 adds a column, luck: summed over the moves until chance is known, how much better the dealt piece's best landing is than the mean of all seven's, by the network. Its mean is 0 for any player,
   so chance - luck has the mean of chance, with far less noise. Not with DEALS.
   TIMES=file adds two float32 a move: the pieces to come with it, and its seconds.
   DEALS=file plays given pieces, 97 bytes a game, 0-6 for IOJLSZT, from game FIRST on. The last three still come from the game's number. */
#define ONLYVAL 1
#include <time.h>
#include "eval.c"
#include "goalsearch.h" // the margin is in the log of the chance, the same as log odds here
static float reply(const Board *b,int n,int deeper){
 float v,sum=0;if(tenKnown(b,n,&v))return TENPAY*v;
 Favour f;favours(b,n,&f);
 for(int q=0;q<7;q++){
  Board a[MAXC];float w[MAXC];int m=candidates(b,q,&f,a);float top=0;for(int j=0;j<m;j++){w[j]=value(a[j],n-1);if(w[j]>top)top=w[j];}
  if(deeper&&top>0){
   float least=top*expf(-margin),best=0;
   for(int c=0;c<replies&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(w[j]>w[i])i=j;if(w[i]<=0||(c&&w[i]<least))break;w[i]=-1;float u=reply(a+i,n-1,0);if(u>best)best=u;}
   top=best;
  }
  sum+=top;
 }
 return sum/7;
}
// With 3 pieces or fewer to come it's quick to go on to boards in the table. Without this a few games would each count as 1.
static double exact(const Board *b,int n){
 float v;double sum=0;if(tenKnown(b,n,&v))return v;
 for(int q=0;q<7;q++){Board a[MAXC];int m=choices(b,q,a);double top=0;for(int j=0;j<m;j++){double u=exact(a+j,n-1);if(u>top)top=u;}sum+=top;}
 return sum/7;
}
#include "late.h"
#include "counted.h"
// The mean over the next piece of its best reply, `more` pieces further ahead for the best `replies` of them
static float ahead(const Board*b,int n,int more){float v,sum=0;if(tenKnown(b,n,&v))return TENPAY*v;Favour f;favours(b,n,&f);
 for(int q=0;q<7;q++){Board a[MAXC];float w[MAXC];int m=candidates(b,q,&f,a);float top=0;for(int j=0;j<m;j++){w[j]=value(a[j],n-1);if(w[j]>top)top=w[j];}
  if(more&&top>0){float least=top*expf(-margin),best=0;for(int c=0;c<replies&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(w[j]>w[i])i=j;if(w[i]<=0||(c&&w[i]<least))break;w[i]=-1;float u=ahead(a+i,n-1,more-1);if(u>best)best=u;}top=best;}
  sum+=top;}
 return sum/7;}
// The chance with 10 to come: the average one piece ahead, corrected (CURVE: a file with 11, that many ln's and what to add to each)
static float curveLn[32],curveW[32];static int curves;
static double ends(const Board*b){float v;if(tenKnown(b,10,&v))return 12.25*v;double s=0;Board a[MAXC];for(int q=0;q<7;q++){int m=choices(b,q,a);float top=0;for(int j=0;j<m;j++){float w=value(a[j],9);if(w>top)top=w;}s+=top;}
 double x=12.25*s/7/TENPAY;if(x<=0)return 0;double y=log(x),w;int i=0;if(y<=curveLn[0])w=curveW[0];else if(y>=curveLn[curves-1])w=curveW[curves-1];else{while(y>curveLn[i+1])i++;w=curveW[i]+(y-curveLn[i])/(curveLn[i+1]-curveLn[i])*(curveW[i+1]-curveW[i]);}
 return fmin(1,x*exp(w));}
// Where a playout ends, other networks may say what the board is worth too (src/tenleaves.c's JUDGE): the mean of the logs of networks 1 to `others`, in otherEnd. Needs ONE_OF
static double otherEnd;static int others;
#ifdef ONE_OF
static void otherSays(const Board*b,int n){if(!others)return;int one=oneOf,more=oneMore;oneOf=1;oneMore=others-1;otherEnd=n==10?ends(b):12.25*value(*b,n)/TENPAY;oneOf=one;oneMore=more;}
#else
#define otherSays(b,n) (void)(b)
#endif
// One short playout by the network alone: its answer, and in luck how much more the pieces were worth than the mean piece
static double shortPlay(Board b,int n,Pieces r,int steps,double*luck){*luck=0;for(int k=0;;k++){float v;if(b.finished)return otherEnd=0;if(n==10){otherSays(&b,n);return ends(&b);}if(tenKnown(&b,n,&v))return otherEnd=12.25*v;if(k==steps){otherSays(&b,n);return 12.25*value(b,n)/TENPAY;}
  static Board a[MAXC],x;int p=nextPiece(&r);float mean=0,mine=0;for(int q=0;q<7;q++){int m=choices(&b,q,a),i=-1;float top=0;for(int j=0;j<m;j++){float w=value(a[j],n-1);if(w>top)top=w,i=j;}mean+=top/7;if(q==p){mine=top;if(i>=0)x=a[i];}}
  *luck+=12.25*(mine-mean)/TENPAY;if(mine<=0)return 0;b=x;n--;}}
static int quicks,quickSteps=6,wider;static float quickWeight,aheadWeight,widerSlack;static uint64_t quickSeed; // main sets the seed for each move: never the game's own pieces
static float third(const Board*b,int n){if(!wider)return ahead(b,n,2);int was=pruneReplies,had=replies;float mass=massReplies,mar=margin;pruneReplies=30;massReplies=.999;margin=widerSlack;replies=wider;float v=ahead(b,n,2);pruneReplies=was;massReplies=mass;margin=mar;replies=had;return v;}
static int closest(const Board*a,const float*v,int m,int n,float within){ // the landing DEEP plays, by the network's values v
 float u[MAXC],one[5],top=0;int at[5],k=0,pick;memcpy(u,v,m*sizeof*u);
 for(;k<5&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(k&&u[i]<v[at[0]]*expf(-1.5))break;at[k]=i;u[i]=-1;}
 pick=at[0];if(k==1||v[pick]<=0)return pick;
 for(int i=0;i<k;i++){one[i]=ahead(a+at[i],n,1);if(one[i]>top)top=one[i],pick=at[i];}
 int near=0;for(int i=0;i<k;i++)near+=one[i]>=top*expf(-within);if(near<2||top<=0)return pick;
 float best=-1,t[5];for(int i=0;i<k;i++)if(one[i]>=top*expf(-within)){t[i]=third(a+at[i],n);if(t[i]>best)best=t[i],pick=at[i];}
 if(!quicks||best<=0)return pick;
 double x[5]={0},all=0,high=-INFINITY;for(int i=0;i<k;i++)if(one[i]>=top*expf(-within)){for(int h=0;h<quicks;h++){double l,y=shortPlay(a[at[i]],n,(Pieces){mix64(quickSeed+h*31ull)},quickSteps,&l);x[i]+=(y-l)/quicks;}all+=x[i]/near;}
 if(all<=0)return pick;
 for(int i=0;i<k;i++)if(one[i]>=top*expf(-within)&&t[i]>0){double y=quickWeight*x[i]/all+aheadWeight*log(t[i]);if(y>high)high=y,pick=at[i];}
 return pick;}
static float says(const Board *b,int n){ // value(), but with the small network where it knows better
 if(!lateNet||b->finished||n<4||n>9||b->tetrises!=RACE_H/10-1)return value(*b,n);
 return maxHeight(b)>4?0:TENPAY*lateSays(b,n);
}
static int tenSolved(const Board *b,int n,int most){float v;int d=tenDepth;tenDepth=most;int k=n<=most&&tenKnown(b,n,&v);tenDepth=d;return k;}
#ifndef TENPLAY_MAIN // src/tensettled.c has its own
int main(int argc,char **argv){
 assert(argc>4);setup(argc-2,argv+2);tenSetup();int first=atoi(argv[1]),games=atoi(argv[2]),look=atoi(argv[3]);
 double spent=0;long long moves=0;searchSetup();
 int lucky=getenv("LUCK")!=0;assert(!lucky||!getenv("DEALS"));puts(lucky?"game,left,made,chance,ten,luck":"game,left,made,chance,ten");
 FILE *deals=getenv("DEALS")?fopen(getenv("DEALS"),"rb"):0;assert(!getenv("DEALS")||(deals&&!fseek(deals,97L*first,SEEK_SET)));
 FILE *whole=getenv("EVERY")?fopen(getenv("EVERY"),"wb"):0;FILE *track=getenv("TRACK")?fopen(getenv("TRACK"),"wb"):0;
 FILE *claims=getenv("CLAIMS")?fopen(getenv("CLAIMS"),"wb"):0,*boards=getenv("BOARDS")?fopen(getenv("BOARDS"),"wb"):0;FILE *late=getenv("LATE")?fopen(getenv("LATE"),"wb"):0;int kind=getenv("KIND")!=0;if(getenv("DEPTH"))tenDepth=atoi(getenv("DEPTH"));int fullDepth=tenDepth,shows=getenv("SAYS")?atoi(getenv("SAYS")):lateNet||getenv("LATENET")?3:4;if(getenv("LATENET"))lateLoad(getenv("LATENET"));
 int count=getenv("COUNT")?atoi(getenv("COUNT")):0;if(count)countUpTo(16,count);assert(!count||(!getenv("TRIO")&&!deals));
 FILE*times=getenv("TIMES")?fopen(getenv("TIMES"),"wb"):0;float deep=getenv("DEEP")?atof(getenv("DEEP")):0;
 if(getenv("WIDER"))assert(sscanf(getenv("WIDER"),"%d,%f",&wider,&widerSlack)==2&&deep>0);if(getenv("STEPS"))quickSteps=atoi(getenv("STEPS"));
 if(getenv("QUICK")){assert(sscanf(getenv("QUICK"),"%d,%f,%f",&quicks,&quickWeight,&aheadWeight)==3&&deep>0);FILE*c=fopen(getenv("CURVE"),"r");assert(c&&fscanf(c,"%d",&curves)==1);for(int i=0;i<curves;i++)assert(fscanf(c,"%f",curveLn+i)==1);for(int i=0;i<curves;i++)assert(fscanf(c,"%f",curveW+i)==1);fclose(c);}
 int slipLow=0,slipHigh=0;double slipShare=0,slipLeast=0;if(getenv("SLIPS"))assert(sscanf(getenv("SLIPS"),"%d,%d,%lf,%lf",&slipLow,&slipHigh,&slipShare,&slipLeast)==4&&slipHigh<90&&slipHigh>=slipLow);
 int charmLow=0,charmHigh=0;double charm=0;if(getenv("LUCKY"))assert(sscanf(getenv("LUCKY"),"%d,%d,%lf",&charmLow,&charmHigh,&charm)==3&&charmHigh<97&&charmHigh>=charmLow);
 FILE*again=getenv("AGAIN")?fopen(getenv("AGAIN"),"r"):0;assert(!getenv("AGAIN")||(count&&again&&fscanf(again,"%*[^\n]")==0));
 FILE*trio[2]={0};if(getenv("TRIO"))for(int i=0;i<2;i++){char name[300];snprintf(name,300,"%s-%d.csv",getenv("TRIO"),i?10:3);trio[i]=fopen(name,"w");assert(trio[i]);fputs("game,left,made,chance,ten\n",trio[i]);}
 for(int g=first;g<first+games;g++){
  if(again){int id,left;assert(fscanf(again,"%d,%d%*[^\n]",&id,&left)==2&&id==g);if(left>9)continue;}
  float every[RACE_H+2];for(int i=0;i<RACE_H;i++)every[i]=-1;every[RACE_H]=0;
  float trail[10]={0};unsigned char dealt[97];if(deals)assert(fread(dealt,97,1,deals)==1);
  Pieces r={mix64(g+0x7e4ull)};Board b={0};int at=-1,made=0;float chance=0;double luck=0;float said[20][3];uint16_t seen[20][20];int asked=0,sure=0;tenDepth=fullDepth;
  struct{Pieces r;Board b;int asked;}kept;int from=RACE_H,turn=*trio?0:2;
  uint64_t slip=mix64(g+0x51195ull);int careless=slipHigh?slipLow+(int)(slip%(slipHigh-slipLow+1)):0; // so many pieces
  int charmed=charmHigh?charmLow+(int)(mix64(g+0x1c4eull)%(charmHigh-charmLow+1)):0;Pieces charms={mix64(g+0x2c4eull)};
  again:if(*trio)tenDepth=fullDepth=turn==0?3:turn==1?10:8;
  for(int h=from;h>0&&!b.finished;h--){
   if(h==11&&!turn&&from>11){kept.r=r;kept.b=b;kept.asked=asked;from=11;}
   if(whole)every[RACE_H-h]=value(b,h)/TENPAY;
   if(claims&&(h+g)%5==0&&h<=RACE_H-careless&&h<=RACE_H-charmed){
    int d=tenDepth;tenDepth=shows;float v=says(&b,h)/TENPAY;tenDepth=d;
    said[asked][0]=h+((lateNet&&h>3&&h<10&&b.tetrises==RACE_H/10-1)||(shows>4&&h>4&&tenSolved(&b,h,shows))?.5f:0);said[asked][1]=v;said[asked][2]=at<0?-1:!chance?0:sure?(countAfresh(),tally(&b,h)):exact(&b,h);assert(!sure||!over);for(int y=0;y<20;y++)seen[asked][y]=b.rows[y];asked++;
   }
   if(late&&h>4&&h<=10&&b.tetrises==RACE_H/10-1)for(int q=0;q<7;q++){Board a[MAXC];int m=choices(&b,q,a);for(int j=0;j<m;j++)if(!a[j].finished&&maxHeight(a+j)<=4){
    uint64_t k=(uint64_t)(h-1)<<40;for(int y=0;y<4;y++)k|=(uint64_t)a[j].rows[19-y]<<(10*y);float v;assert(tenKnown(a+j,h-1,&v));fwrite(&k,8,1,late);fwrite(&v,4,1,late);}}
   int p=nextPiece(&r);if(h==1)p=0;
   if(h>RACE_H-charmed){double w[7],top=0,sum=0;for(int q=0;q<7;q++){Board a[MAXC];int m=choices(&b,q,a);w[q]=0;for(int j=0;j<m;j++)w[q]=fmax(w[q],value(a[j],h-1));top=fmax(top,w[q]);}
    for(int q=0;q<7;q++)sum+=w[q]=top>0?pow(fmax(w[q]/top,.001),charm):1;double u=uniform(&charms)*sum;for(p=0;p<6&&(u-=w[p])>=0;p++);}
   if(kind&&(h==3||h==2)){
    int works[7],n=0,k=0;for(int q=0;q<7;q++){Board a[MAXC];int m=choices(&b,q,a),ok=0;for(int j=0;j<m&&!ok;j++)ok=exact(a+j,h-1)>0;works[q]=ok;n+=ok;}
    uint64_t z=mix64(g*4ull+h+0x3ad1ull);assert(n<=(h==3?4:1));
    if(n){int in=h==2||(int)(z>>62)<n,of=in?n:7-n,pick=(z&0xffffffff)%of;for(int q=0;q<7;q++)if(works[q]==in&&k++==pick)p=q;}
   }
   if(deals&&h>3)p=dealt[RACE_H-h];
   if(lucky&&at<0){assert(h>3);double mean=0,mine=0;for(int q=0;q<7;q++){Board a[MAXC];int m=choices(&b,q,a);float top=0;for(int j=0;j<m;j++){float w=value(a[j],h-1);if(w>top)top=w;}mean+=top/7;if(q==p)mine=top;}luck+=(mine-mean)/TENPAY;}
   struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);
   Board a[MAXC];float u[MAXC];int m=choices(&b,p,a),best=0;if(!m){b.finished=1;break;}
   for(int j=0;j<m;j++){u[j]=says(a+j,h-1);if(h==1)u[j]=a[j].tetrises==RACE_H/10;if(u[j]>u[best])best=j;}
   double all=-1;if(count&&h>1&&(sure||at<0)){all=counted(a,m,h-1,u);assert(!sure||all>=0);if(all>0){sure=1;for(int j=best=0;j<m;j++)if(u[j]>u[best])best=j;}}
   quickSeed=mix64(mix64(g+0x51c4ull)+h);if(h>RACE_H-careless){slip=mix64(slip+h);if((slip>>32)*0x1p-32<slipShare){int alive=0;for(int j=0;j<m;j++)alive+=u[j]>0&&u[j]>=slipLeast*u[best];if(alive){float least=slipLeast*u[best];int k=(slip&0xffffffff)%alive;for(int j=0;j<m;j++)if(u[j]>0&&u[j]>=least&&!k--){best=j;break;}}}}
   else if(deep&&at<0&&all<0&&h>10)best=closest(a,u,m,h-1,deep);
   else if(look&&at<0&&all<0){
    float top=-1,least=u[best]*expf(-margin);int pick=best,close=0;for(int j=0;j<m;j++)close+=u[j]>=least;
    if(margin==INFINITY||(close>1&&u[best]>0))
    for(int k=0;k<look&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY||(k&&margin<INFINITY&&u[i]<least))break;u[i]=-INFINITY;float v=reply(a+i,h-1,replies>0);if(v>top){top=v;pick=i;}}
    best=pick;
   }
   if(at<0){clock_gettime(CLOCK_MONOTONIC,&t1);double took=t1.tv_sec-t0.tv_sec+1e-9*(t1.tv_nsec-t0.tv_nsec);spent+=took;moves++;if(times){float x[2]={h,took};fwrite(x,8,1,times);}}
   b=a[best];every[RACE_H]=RACE_H-h+1;float known;
   if(track&&!b.finished&&h>3){if(h==4)trail[9]=exact(&b,3);else if((h-1)%10==0&&h>10)trail[9-(h-1)/10]=value(b,h-1)/TENPAY;}
   if(at<0&&h>1&&(all>=0||tenKnown(&b,h-1,&known)||h<=4)){at=h-1;made=b.tetrises;chance=all>=0?all:exact(&b,h-1);if(!chance){if(!claims)break;tenDepth=shows;}}
   if(claims&&at>=0&&!chance&&tenKnown(&b,h-1,&known)&&!known)break;
  }
  if(turn<2){fprintf(trio[turn],"%d,%d,%d,%.7g,%d\n",g,at,made,chance,!b.finished&&b.tetrises==RACE_H/10);turn++;if(from==11){r=kept.r;b=kept.b;asked=kept.asked;at=-1;made=0;chance=0;}else from=0;goto again;}
  printf("%d,%d,%d,%.7g,%d",g,at,made,chance,!b.finished&&b.tetrises==RACE_H/10);if(lucky)printf(",%.7g",luck);putchar('\n');
  every[RACE_H+1]=at<0?0:chance;if(whole)assert(fwrite(every,sizeof every,1,whole)==1);
  if(claims)for(int i=0;i<asked;i++){if(said[i][2]<0)said[i][2]=chance;if(said[i][1]>0)assert(fwrite(said[i],12,1,claims)==1&&(!boards||fwrite(seen[i],40,1,boards)==1));}
  if(track)assert(fwrite(trail,sizeof trail,1,track)==1);
 }
 fprintf(stderr,"%lld moves, %.2f us each\n",moves,1e6*spent/moves);
 for(int i=0;i<2;i++)assert(!trio[i]||!fclose(trio[i]));assert(!track||!fclose(track));assert(!claims||!fclose(claims));assert(!boards||!fclose(boards));assert(!late||!fclose(late));assert(!whole||!fclose(whole));
}
#endif
