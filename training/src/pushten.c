/* Luck as push in the hunt for a perfect ten: 100 pieces, ten Tetrises, worth = ln(the chance of ten after the piece's best landing) as app-luck/ten-luck.js reckons it, by the same network that plays, exact from 8 pieces to come with one Tetris to make.
     pushten S FIRST GAMES LOOK MODEL     x = S x (worth less the seven's average). env: UNDER=.001, no piece counts for less than this share of the best one's chance. EACH, DEALS (push.h). The player's as tenplay.c: TEN_TABLE with 8 layers, KIND doesn't matter, REPLIES, MARGIN, PRUNE, PRUNER_NET
   WORTH=chance: worth is the chance itself, no logarithm and no floor, 0 for a piece that ends the hope. It's in real units, how often a ten comes of it at level 0 with the last three pieces dealt as there: 12.25 times the plain chance, at most 1. A power in ten-luck.js is S with the logarithm.
   WORTH=tilt: worth is ln(1 + S x chance) in those same units and the strength is 1, so the odds go as 1 + S x chance. No floor. RAISE=a: x is a times that, so the odds go as (1 + S x chance) to the power a.
   WORTH=bend: x = RAISE x q / (q + S), q that same chance, less its average. No floor.
   WORTH=budget: every hunt has the same budget of push, S (below 0: it hurts, with -S), and TABLE=file and PACE say how it's spent (pushbudget.h). What's left goes on the third from last.
   WORTH=table: the best rule for a push, on paper, from TABLE=file (tools/bestdeal.py). A piece is worth what the table says of its chance and the pieces to come, V, and the xs are those that make most of (sum of odds x V) - price x (mean square of x). S multiplies the xs, to set the push right: 1 as the table has it.
   DUMP=file: for every deal, the third from last too, ten 32-bit values: game, pieces to come before it, the piece dealt (-1 third from last), then the seven chances in those units (1 or 0 third from last)
   LEFT=file: by pieces to come before the deal (4 to 100): deals counted, sum of the mean square of x, of the mean square of worth less its average, of the average worth. Then the lines "step", for deals with one Tetris to make and 4 to 8 to come after them: pieces to come, pieces that keep a chance by either, the sum of the best landing's chance by the network, the same exactly, and of the difference squared
   THIRD=1: the third from last is lucky too. First three types that can't lead to a ten are taken out, as at level 0, then the four left are pushed like any deal, their worths less those four's average. The last two pieces never end the hope.
   It adds to a line: 1 if the game got there, that deal's mean square of x over its four, the chance of ten once it's dealt, and what ln(4p) of it could be expected to be. None of these are in the other sums. LEFT gets a line for 3
   The player isn't told of any luck. Deals are counted, and lucky, before the last three pieces and while some piece keeps ten possible. A game ends once ten is impossible or three pieces are left.
   A line: game,pieces dealt,works (the types that can still lead to ten with three to come: the game deals each of them 1 time in 4, so the chance of ten is works/4. If the third from last never ends the hope, as ten-luck.js has it above level 0, it's 1 when works > 0),
   deals counted,then sums over them: mean square of x,ln(7p) of the piece dealt,what that could be expected to be,mean square of worth less its average,the part of the first from pieces at the floor,deals with some piece at the floor
   WORTH=net: the trained dealer (dealernet.h), DEALER=file, S the level. S below 0: each game has a level of its own, from .5 to 22, for practice. S below 0 with WORTH=tilt: each game has a K of its own, from 2 to 5,000
   WORTH=purse: the same budget for every hunt by the trained dealer (pursenet.h), DEALER=file. S=0: each game has a budget of its own, for a level from .5 to 22
   WORTH=dealv: the small trained dealer, one rule above and below level 0 (dealv.h), DEALER=file. S the budget, below 0 for a level below 0. S=0: a budget of its own for each game, on either side
   WORTH=even: every hunt gets the level's push (evenpush.h). S the level, EVEN=STRENGTH:K:C. The logarithm's worths and floor, each deal's strength its own. LATER=file for STRENGTH 0
   SPREAD=K, with dealp: a hunt's push so far stays within K deals' worth of what the level gives by then, S/100 a deal, and the purse is S and K deals' worth
   WORTH=dealp: the trained dealer with a price on unlikely luck too (dealp.h), DEALER=file, PRICE from .01 to 1, or PRICE,SHARE (dealp.h). S as with dealv. S=0: a budget and a price of its own for each game
   BOARDS=file, with DUMP: the board before each of its deals, twenty uint16 from the top
   FEEL=file: every deal's odds, for tools/feelluck.py: game, pieces to come, the piece, seven odds
   KEEP=file: every deal but the third from last, for src/dealertrain.c (Deal in dealernet.h)
   DEALMODEL=file: the dealer asks this network and the player MODEL. Two with a + between: the root of the product of their chances. With the plain worths only. TWIN=file, with it and the logarithm: for every deal the player's own network's odds as well, had it dealt that board: game, pieces to come, the piece, the seven odds dealt by, the seven others
   DEALSEARCH, DEALCURVE, SEARCHED: the dealer searches (dealsearch.h). With WORTH=budget
   APPHUNTER=1, with DEALMODEL and LOOK 0: the player is the app's own hunter: the dealer's networks, at once with 21 or more to come after the landing, then the mean over the next piece's best landing, and exact from 8
   CARELESS=.3: another weaker player, who picks a landing with odds in proportion to (its chance / the best one's) to the power 1/.3, with no search
   SLIP=.02: a weaker player, who takes any landing at all on that share of moves. The slips are drawn apart from the pieces, the same in every run */
#define TENPLAY_MAIN
#define ONE_OF
#include "tenplay.c"
#include "push.h"
#include "dealsearch.h"
#include "pushbudget.h"
#include "pursenet.h"
static Purse purseNet;
#include "dealv.h"
static DealV dealV;
#include "dealp.h"
static DealP dealP;
#include "dealernet.h"
static Dealer dealer;
#include "evenpush.h"
static int worksOf(const Board*b){int n=0;static Board a[MAXC];for(int q=0;q<7;q++){int m=choices(b,q,a),ok=0;for(int j=0;j<m&&!ok;j++)ok=exact(a+j,2)>0;n+=ok;}return n;} // the types that keep a ten third from last
static void features(Board b,int n,_Float16*f){Cache c;b.horizon=n;network(&b,0,&c);for(int j=0;j<64;j++)f[j]=c.sum[j];}
static double priced,lastY[4],leaves[101][241]; // the table
static double climb(const double*v,double*x){ // from x to the nearest best one; returns what it's worth
 double p[7],j=0;for(int n=0;n<=80;n++){double top=-1e9,sum=0,m=0;for(int i=0;i<7;i++)if(x[i]>top)top=x[i];for(int i=0;i<7;i++)sum+=p[i]=exp(x[i]-top);for(int i=0;i<7;i++)m+=(p[i]/=sum)*v[i];
  if(n==80){for(int i=0;i<7;i++)j+=p[i]*v[i]-priced*x[i]*x[i]/7;break;}
  for(int i=0;i<7;i++){double to=7*p[i]*(v[i]-m)/(2*priced);x[i]+=(n<50?.6:.3)*(fmax(-12,fmin(12,to))-x[i]);}}
 return j;}
static void byTable(const double*q,int h,double*w){double v[7],x[2][7],j[2];int top=0;for(int i=0;i<7;i++){double u=q[i]>0?(log(q[i])+24)*10:-1;u=fmax(u,q[i]>0?0:-1);int k=u>=240?239:(int)u;v[i]=q[i]>0?leaves[h][k]+(u-k)*(leaves[h][k+1]-leaves[h][k]):0;if(v[i]>v[top])top=i;}
 for(int s=0;s<2;s++){for(int i=0;i<7;i++)x[s][i]=s*2.5*((i==top)-1/7.);j[s]=climb(v,x[s]);}memcpy(w,x[j[1]>j[0]],7*sizeof*w);}
int main(int argc,char**argv){
 assert(argc==6);double s=atof(argv[1]);int first=atoi(argv[2]),games=atoi(argv[3]),look=atoi(argv[4]);char*both[]={argv[3],argv[4],argv[5],getenv("DEALMODEL"),0};int own=both[3]!=0;char*plus=own?strchr(both[3],'+'):0;if(plus)*plus=0,both[4]=plus+1;setup(own?plus?5:4:3,both);tenSetup();searchSetup();pushSetup();seeSetup();int app=getenv("APPHUNTER")!=0;assert(!app||own);double under=getenv("UNDER")?atof(getenv("UNDER")):.001,slip=getenv("SLIP")?atof(getenv("SLIP")):0,careless=getenv("CARELESS")?atof(getenv("CARELESS")):0;Even ev;if(getenv("WORTH")&&!strcmp(getenv("WORTH"),"even"))evenSetup(s);
 int solved=tenDepth;assert(solved==8);char*worth=getenv("WORTH");int tilt=worth&&!strcmp(worth,"tilt"),table=worth&&!strcmp(worth,"table"),bend=worth&&!strcmp(worth,"bend"),net=worth&&!strcmp(worth,"net"),even=worth&&!strcmp(worth,"even"),budget=worth&&!strcmp(worth,"budget"),withPrice=worth&&!strcmp(worth,"dealp"),small=withPrice||(worth&&!strcmp(worth,"dealv")),trained=small||(worth&&!strcmp(worth,"purse")),byChance=worth&&!even&&!tilt&&!table&&!bend&&!net&&!budget&&!trained,third=getenv("THIRD")!=0;double raise=getenv("RAISE")?atof(getenv("RAISE")):1;FILE*feel=getenv("FEEL")?fopen(getenv("FEEL"),"wb"):0;FILE*dump=getenv("DUMP")?fopen(getenv("DUMP"),"wb"):0;FILE*boards=dump&&getenv("BOARDS")?fopen(getenv("BOARDS"),"wb"):0;static double left[101][4],step[9][4];double spent=0;long long moves=0;
 if(trained){if(withPrice)assert(getenv("PRICE")||s==0);assert(withPrice?pRead(&dealP,getenv("DEALER")):small?vRead(&dealV,getenv("DEALER")):purseRead(&purseNet,getenv("DEALER")));budget=1;budSign=small&&s<0?-1:1;}else if(budget){budgetSetup(getenv("TABLE"),getenv("PACE"));budSign=s<0?-1:1;}double purse=0,given=0,spread=getenv("SPREAD")?atof(getenv("SPREAD")):0,fair=fabs(s)/100;assert(!spread||(withPrice&&s));float ps7[7],price=withPrice&&getenv("PRICE")?atof(getenv("PRICE")):0;if(price>0&&strchr(getenv("PRICE"),','))pShare=atof(strchr(getenv("PRICE"),',')+1);FILE*twin=getenv("TWIN")?fopen(getenv("TWIN"),"wb"):0;assert(!own||(!net&&!trained&&!getenv("KEEP")));assert(!twin||(own&&!worth));
 if(table){FILE*f=fopen(getenv("TABLE"),"r");assert(f&&fscanf(f,"%lf%lf%lf%lf",&priced,lastY+1,lastY+2,lastY+3)==4);for(int h=4;h<=100;h++)for(int k=0;k<=240;k++)assert(fscanf(f,"%lf",leaves[h]+k)==1);fclose(f);}
 FILE*keep=getenv("KEEP")?fopen(getenv("KEEP"),"wb"):0;if(net)assert(dealRead(&dealer,getenv("DEALER")));double every=s,secs=0;long deals=0;
 for(int g=first;g<first+games;g++){double peak=0;ev=(Even){0};purse=fabs(s)+spread*fair;given=0;if(trained&&s==0){double level=.5*pow(44,(mix64(g+0x1e7e1ull)>>11)*0x1p-53);purse=.180625*level*level;if(small){budSign=mix64(g+0x51617ull)&1?1:-1;if(withPrice){double u=(mix64(g+0x9e1ceull)>>11)*0x1p-53;price=pStakes&&budSign<0?1e-4*pow(1e4,u):pPractice(u);pShare=pStakes&&budSign>0?pPartOf(g):0;}if(dealV.cost){double b=3.8*((mix64(g+0x1e7e1ull)>>11)*0x1p-53);purse=b*b;}}}
  if(every<0&&(net||tilt)){double u=(mix64(g+0x1e7e1ull)>>11)*0x1p-53;s=tilt?2*pow(2500,u):.5*pow(44,u);}float force=net?dealStrength(&dealer,s):0;
  Pieces r={mix64(g+0x9c57ull)},blunder={mix64(g+0x51199ull)};Board b={0};Push t={0};int works=0,floored=0,dealt=0,there=0;double ms3=0,ten3=0,due3=0;
  for(int h=100;h>=3;h--){
   static Board a[7][MAXC];int m[7],lead[7],low[7]={0};double best[7],w[7],x[7],p[7],top=0;
   oneOf=own;oneMore=plus!=0;tenDepth=solved-1; // the dealer asks the network with 9 to come, as ten-luck.js does
   for(int q=0;q<7;q++){m[q]=choices(&b,q,a[q]);best[q]=lead[q]=0;for(int j=0;j<m[q];j++){double u=h==3?exact(a[q]+j,2):value(a[q][j],h-1)/TENPAY;if(u>best[q])best[q]=u,lead[q]=j;}if(best[q]>top)top=best[q];}
   if(seeK&&top>0&&h-1>=seeLow&&h-1<=seeHigh){assert(budget&&!trained);seePieces(a,m,h-1,best,g,-1);top=0;for(int q=0;q<7;q++)top=fmax(top,best[q]);}
   if(h>4&&h<10)for(int q=0;q<7;q++){double z=0,e=0;int ok=m[q]>0;for(int j=0;j<m[q]&&ok;j++){float v,known;tenDepth=solved;if(!tenKnown(a[q]+j,h-1,&known)){ok=0;break;}tenDepth=3;v=value(a[q][j],h-1)/TENPAY;z=fmax(z,v);e=fmax(e,known);} // one Tetris to make
    if(ok&&(z>0||e>0)){z*=12.25;e*=12.25;double*t=step[h-1];t[0]++;t[1]+=z;t[2]+=e;t[3]+=(z-e)*(z-e);}}
   tenDepth=solved;if(!(top>0))break;
   if(h==3){for(int q=0;q<7;q++)works+=best[q]>0;assert(works<=4);
    if(third){assert(!pushEach);for(int q=0;q<7;q++)assert(!(best[q]>0)||fabs(best[q]-top)<1e-6*top); // whichever works, the ten is then sure, so all that work are worth the same
     float gap,spent3;dealLast(&dealer,works,force,&gap,&spent3);double y=even?evenGap(&ev,works,-log(under)):net?gap:budget?withPrice?spread>0?pGapBetween(works,sqrt(fmin(purse,fmax(0,98*fair-given+spread*fair))),sqrt(fmin(purse,fmax(0,98*fair-given-spread*fair))),price,budSign):pGap(works,sqrt(purse),price,budSign):small&&dealV.cost?(budMode=5,budLast(works,purse/2)):budLast(works,purse):table?s*lastY[works&3]:tilt?raise*log1p(s):bend?raise/(1+s):byChance?s:-s*log(under),in=y*(1-works/4.),out=-y*works/4.,a=works*exp(in-fmax(in,out)),z=(4-works)*exp(out-fmax(in,out)); // apart by y: worths ln 1 and ln UNDER, or 1 and 0, or ln(1+S) and 0
     if(dump){int head[3]={g,3,-1};float f[7];for(int q=0;q<7;q++)f[q]=best[q]>0;fwrite(head,4,3,dump);fwrite(f,4,7,dump);if(boards)for(int y=0;y<20;y++){uint16_t row=b.rows[y];fwrite(&row,2,1,boards);}}
     there=1;ms3=(works*in*in+(4-works)*out*out)/4;ten3=a/(a+z);due3=(works?ten3*log(4*ten3/works):0)+(works<4&&ten3<1?(1-ten3)*log(4*(1-ten3)/(4-works)):0);left[3][0]++;left[3][1]+=ms3;}
    break;}
   int any=0;for(int q=0;q<7;q++){low[q]=best[q]<=top*under;any|=low[q];w[q]=tilt?log1p(s*fmin(1,12.25*best[q])):bend?1/(1+s/fmin(1,fmax(1e-300,12.25*best[q]))):byChance?fmin(1,12.25*best[q]):log(low[q]?top*under:best[q]);}floored+=any;
   Deal d;d.purse=trained?budSign*purse:-1;if(net||keep||trained){struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);d.game=g;d.left=h;for(int q=0;q<7;q++){d.lnq[q]=best[q]>0?log(h==4?worksOf(a[q]+lead[q])/4.:fmin(1,12.25*best[q])):-99;if(best[q]>0)features(a[q][lead[q]],h-1,d.f[q]);else memset(d.f[q],0,sizeof d.f[q]);}
    if(net){float u[7],xs[7],ps[7],f[64];DealCache c;for(int q=0;q<7;q++){if(!(best[q]>0)){u[q]=0;continue;}if(h==4){float gap,ms;u[q]=dealLast(&dealer,lround(4*exp(d.lnq[q])),force,&gap,&ms);continue;}
      for(int j=0;j<64;j++)f[j]=((float)d.f[q][j]-dealer.mean[j])*dealer.scale[j];u[q]=dealChance(&dealer,f,d.lnq[q],h-1,s,&c);}
     dealOdds(&dealer,u,force,xs,ps);for(int q=0;q<7;q++)w[q]=xs[q];}
    clock_gettime(CLOCK_MONOTONIC,&t1);secs+=t1.tv_sec-t0.tv_sec+1e-9*(t1.tv_nsec-t0.tv_nsec);deals++;}
   if(table){double c[7];for(int q=0;q<7;q++)c[q]=fmin(1,12.25*best[q]);byTable(c,h,w);}
   if(withPrice){PCurve c[7];float xs[7],luck;for(int q=0;q<7;q++)if(!(best[q]>0))pDead(budSign,c+q);else if(h==4)pLast(lround(4*exp(d.lnq[q])),budSign,c+q);else pCurve(&dealP,d.lnq[q],h-1,10-a[q][lead[q]].tetrises,price,budSign,c+q,0);
    if(spread>0){float due=(101-h)*fair-given,m=pDealBetween(c,purse,fmaxf(0,due-spread*fair),fmaxf(0,due+spread*fair),price,budSign,xs,ps7,6,&luck);given+=m;purse=fmax(0,purse-m);}
    else purse=fmax(0,purse-pDeal(c,purse,price,budSign,xs,ps7,6,&luck));for(int q=0;q<7;q++)w[q]=xs[q];}
   else if(small){struct timespec b0,b1;clock_gettime(CLOCK_MONOTONIC,&b0);VCurve c[7];float xs[7];for(int q=0;q<7;q++)if(!(best[q]>0))vDead(c+q);else if(h==4)vLast(lround(4*exp(d.lnq[q])),budSign,dealV.cost,c+q);else vCurve(&dealV,d.lnq[q],h-1,budSign,c+q,0);
    purse=fmax(0,purse-vDeal(c,purse,budSign,dealV.cost,xs,ps7,50));for(int q=0;q<7;q++)w[q]=xs[q];clock_gettime(CLOCK_MONOTONIC,&b1);budUsed+=b1.tv_sec-b0.tv_sec+1e-9*(b1.tv_nsec-b0.tv_nsec);budN++;}
   else if(trained){struct timespec b0,b1;clock_gettime(CLOCK_MONOTONIC,&b0);PurseCurve c[7];float xs[7];for(int q=0;q<7;q++){if(!(best[q]>0)){c[q].z=-99;continue;}if(h==4)purseLast(lround(4*exp(d.lnq[q])),c+q);else{float f[64];for(int j=0;j<64;j++)f[j]=((float)d.f[q][j]-purseNet.mean[j])*purseNet.scale[j];purseChance(&purseNet,f,d.lnq[q],h-1,c+q,0);}}
    purse=fmax(0,purse-purseDeal(c,purse,xs,ps7,50));for(int q=0;q<7;q++)w[q]=xs[q];clock_gettime(CLOCK_MONOTONIC,&b1);budUsed+=b1.tv_sec-b0.tv_sec+1e-9*(b1.tv_nsec-b0.tv_nsec);budN++;}
   else if(budget){double c[7];for(int q=0;q<7;q++)c[q]=fmin(1,12.25*best[q]);struct timespec b0,b1;clock_gettime(CLOCK_MONOTONIC,&b0);purse=fmax(0,purse-budgetDeal(c,h,purse,w));clock_gettime(CLOCK_MONOTONIC,&b1);budUsed+=b1.tv_sec-b0.tv_sec+1e-9*(b1.tv_nsec-b0.tv_nsec);budN++;}
   double var=pushOdds(w,even?evenStrength(&ev,w,h,log(fmin(1,12.25*top))):net||budget?1:tilt||bend?raise:s,x,p),c=uniform(&r);int k=0;for(;k<6&&(c-=p[k])>=0;k++);
   for(int q=0;q<7;q++)peak=fmax(peak,p[q]);
   if(keep){tenDepth=solved-1;d.piece=k;d.odds=p[k];d.lnq[7]=log(fmin(1,12.25*fmax(1e-12,value(b,h)/TENPAY)));tenDepth=solved;features(b,h,d.f[7]);if(withPrice){for(int q=0;q<7;q++)d.f[q][0]=10-a[q][lead[q]].tetrises;d.f[7][0]=10-b.tetrises;}fwrite(&d,sizeof d,1,keep);}
   if(feel){int head[3]={g,h,k};float f[7];for(int q=0;q<7;q++)f[q]=p[q];fwrite(head,4,3,feel);fwrite(f,4,7,feel);}
   if(dump){int head[3]={g,h,k};float f[7];for(int q=0;q<7;q++)f[q]=fmin(1,12.25*best[q]);fwrite(head,4,3,dump);fwrite(f,4,7,dump);if(boards)for(int y=0;y<20;y++){uint16_t row=b.rows[y];fwrite(&row,2,1,boards);}}
   if(twin){double bq[7]={0},hi=0,wq[7],xq[7],pq[7];oneOf=oneMore=0;tenDepth=solved-1;for(int q=0;q<7;q++){for(int j=0;j<m[q];j++)bq[q]=fmax(bq[q],value(a[q][j],h-1)/TENPAY);hi=fmax(hi,bq[q]);}tenDepth=solved;for(int q=0;q<7;q++)wq[q]=log(fmax(hi*under,bq[q]));if(hi>0){pushOdds(wq,s,xq,pq);
     int head[3]={g,h,k};float f[14];for(int q=0;q<7;q++)f[q]=p[q],f[q+7]=pq[q];fwrite(head,4,3,twin);fwrite(f,4,14,twin);}}
   pushCount(&t,x,p,var,k,low);left[h][0]++;left[h][2]+=var;for(int q=0;q<7;q++)left[h][1]+=x[q]*x[q]/7,left[h][3]+=w[q]/7;dealt++;if(!m[k])break;
   oneOf=app?own:0;oneMore=app&&plus;struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);
   float u[MAXC];int at=0;long asks=seen1;for(int j=0;j<m[k];j++){float v;u[j]=value(a[k][j],h-1);if(app&&h-1<=20&&u[j]>0&&!tenKnown(a[k]+j,h-1,&v))u[j]=seeOne(a[k]+j,h-1);if(u[j]>u[at])at=j;}seen1=asks;
   if(careless>0&&u[at]>0){double sum=0,c;for(int j=0;j<m[k];j++)sum+=pow(u[j]/u[at],1/careless);c=uniform(&blunder)*sum;int j=0,last=at;double most=u[at];for(;j<m[k];j++){double o=pow(u[j]/most,1/careless);if(o>0){last=j;if((c-=o)<0)break;}}at=last;}
   else if(look&&u[at]>0){ // tenplay.c's search
    float high=-1,least=u[at]*expf(-margin);int pick=at,close=0;for(int j=0;j<m[k];j++)close+=u[j]>=least;
    if(close>1)for(int n=0;n<look&&n<m[k];n++){int i=0;for(int j=1;j<m[k];j++)if(u[j]>u[i])i=j;if(n&&u[i]<least)break;u[i]=-INFINITY;float v=reply(a[k]+i,h-1,replies>0);if(v>high)high=v,pick=i;}
    at=pick;}
   clock_gettime(CLOCK_MONOTONIC,&t1);spent+=t1.tv_sec-t0.tv_sec+1e-9*(t1.tv_nsec-t0.tv_nsec);moves++;
   if(slip>0&&uniform(&blunder)<slip)at=uniform(&blunder)*m[k];
   b=a[k][at];if(b.finished)break;}
  printf("%d,%d,%d,%d,%.6f,%.6f,%.6f,%.6f,%.6f,%d",g,dealt,works,t.n,t.ms,t.got,t.due,t.var,t.low,floored);if(third)printf(",%d,%.8f,%.8f,%.6f",there,ms3,ten3,due3);if(pushDeals)printf(",%.5f",peak);puts("");}
 if(twin)fclose(twin);if(dump)fclose(dump);if(boards)fclose(boards);if(feel)fclose(feel);if(keep)fclose(keep);if(deals)fprintf(stderr,"%ld deals, %.2f us each on top of the chances\n",deals,1e6*secs/deals);
 if(getenv("LEFT")){FILE*f=fopen(getenv("LEFT"),"w");for(int h=third?3:4;h<=100;h++)fprintf(f,"%d,%.0f,%.8g,%.8g,%.8g\n",h,left[h][0],left[h][1],left[h][2],left[h][3]);for(int n=4;n<=8;n++)fprintf(f,"step,%d,%.0f,%.8g,%.8g,%.8g\n",n,step[n][0],step[n][1],step[n][2],step[n][3]);fclose(f);}
 if(seenFile)fclose(seenFile);if(seenDeals)fprintf(stderr,"%ld deals searched: %.0f boards at once, %.0f searched, at most %ld\n",seenDeals,(double)seen0/seenDeals,(double)seen1/seenDeals,seenMost);
 if(budN)fprintf(stderr,"%.1f us a deal to choose the luck\n",1e6*budUsed/budN);if(budCheck)fprintf(stderr,"the short step loses %.3g of V a deal, at most %.3g\n",budLost/budN,budWorst);
 fprintf(stderr,"%lld moves, %.1f us each\n",moves,1e6*spent/moves);
}
