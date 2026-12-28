/* Races to any number of Tetrises by one network that is told two things: the Tetrises to go, and what a top-out costs. It begins as the 10,000-piece dial (both.c),
   which is told only the second. (races.c was the first try, which said it all in one number and got worse as it learned.)

   anyrace play PLAYER SPAN FIRST GAMES    races to SPAN from an empty board, a line a game as totens.c's: game,finished,pieces,Tetrises made,lines cleared otherwise,cells left
   anyrace train PLAYER SEED UPDATES OUT   self-play: OUT.bin, the running average of the last updates
   PLAYER is a network file. One of both.c's shape is taken with the new inputs at 0.
   In the environment, as in totens.c: LOOK=n, BOTH=1, SAFE=1, FROM=FILE, ODD=1; DUMP=FILE, EVERY=n: int32 game, pieces so far, to go, span; the hidden sums, the output and the log risk.
   FLAT=x: a top-out costs x Tetrises whatever the race and the count, for games that end with one. The play is then the same for any length, and MARKS=1 adds the pieces it took to
   the 10th, 25th and 50th Tetris to the line, 0 if it topped out first.
   SCALE=x: the network is told x times the price.
   PRICED=x: a top-out costs x more races than the one it starts over (1), at least x x 150 pieces. ENDLESS=n: see races.c. STOP=k ends games with k to go, and HAND=FILE
   writes the boards they end on, as FROM reads them, so that another player can go on

   A board is worth points - 1.2 x price x e^(log risk), points in thousands and price in Tetrises. The points are the Tetrises to come at 1.2 each, those further off for less (.997 a piece).
   The end of the race is worth what goes on for ever at Pace pieces a Tetris, so a piece saved is worth as much there as anywhere. The price is the pieces a top-out costs from here, by
   Pace: this race again and PRICED more, less what's left of it anyway. Above Near to go the network is told only the price, so it's the endless dial there, and any race is long enough.
   Build: -DCAP=1984 -DINPUTS=32 -DTETRIS_ONLY=1 -DSURVIVAL=0 -DWIDTH=16 -DSPATIAL=1 -DDELTA=2 -DCACHES=2 -DFAST=1 -DSWIFT=1 -DDECAY=0 -DBANDROWS=5 -DROLL=0 -DSLIDING=0 */
#include "zen.c"
#include <stddef.h>
enum {Near=30,Steps=64};
_Static_assert(CAP==(Near+1)*Steps&&INPUTS==32,"see the build line");
#ifndef RACE_LOW // the dial's ends in Tetrises a life and what a later piece counts: the 10,000-piece dial's, unless the network was trained with others
#define RACE_LOW 3
#define RACE_HIGH 6e4
#define RACE_KEEP .997f
#endif
static const float Low=RACE_LOW,High=RACE_HIGH,Keep=RACE_KEEP;static float Pace=14.f;
static float scale=1,flat,over=1,wonAt,empty[CAP+1],life[CAP+1]; // life: the price in Tetrises at each spot
static int ahead,both,safe,every=8,odd,careless;
static int spotOf(int k,int span){ // k: 1 or more
 static int kept[256][3];int *m=kept[(k*31+span)&255];if(m[0]==k&&m[1]==span)return m[2];
 float all=span+.6f,here=k+.6f,extra=over*fmaxf(150/Pace,all),p=scale*(flat?flat:all-here+extra);p=p<Low?Low:p>High?High:p;
 m[0]=k;m[1]=span;return m[2]=(k<=Near?k-1:Near)*Steps+1+(int)(log(p/Low)/log(High/Low)*(Steps-1)+.5);
}
static void inputs(void){
 wonAt=1.2f/Pace*Keep/(1-Keep);
 for(int k=0;k<=Near;k++)for(int j=0;j<Steps;j++){
  int n=k*Steps+1+j;float *x=basis[n];memset(x,0,sizeof basis[0]);life[n]=Low*pow(High/Low,j/(Steps-1.));
  double u=2.*j/(Steps-1)-1;x[0]=u;for(int m=0;m<9;m++){double d=(u-(m-4)/4.)*4;x[1+m]=exp(-.5*d*d);}x[15]=1; // both.c's dial
  if(k<Near){float in=k<20?1:(Near-k)/(float)(Near-19);for(int m=0;m<14;m++){double d=m-13*log1p(k)/log1p(Near);x[16+m]=in*exp(-.5*d*d);}x[30]=in/(k+1.f);x[31]=in;}
 }
}
typedef struct {float q,l;} Pair; // points and log risk
static Pair says(Board b,int spot){Cache c;b.horizon=spot;float y=cached(&b,&s.target,&c),l=logit(&s.target,&c);return (Pair){y,l<0?l:0};}
static float worth(Pair p,int spot){return p.q-1.2f*life[spot]*expf(p.l);}
static Pair heard(const Board *b,int spot){Pair p=says(*b,spot);if(both){Pair r=says(flipped(*b),spot);if(worth(r,spot)>worth(p,spot))p=r;}return p;}
static void refresh(void){Board b={0};for(int n=1;n<=CAP;n++)empty[n]=says(b,Near*Steps+1+(n-1)%Steps).q;}
static void player(const char *name){
 inputs();Net *n=&s.target;FILE *f=fopen(name,"rb");assert(f);fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);long head=offsetof(Net,dense)+sizeof n->dense[0]*(Spatial+16);
 if(size==sizeof *n)assert(fread(n,size,1,f)==1);
 else{assert(size==(long)(sizeof *n-16*sizeof n->dense[0]));memset(n,0,sizeof *n);assert(fread(n,head,1,f)==1&&fread((char*)n+head+16*sizeof n->dense[0],size-head,1,f)==1);}fclose(f);
 build(n,&slow);refresh();
}
// The landing's points with the Tetris it makes, and the log risk after it. k to make before it.
static Pair landed(const Board *a,int k,int span){
 float r=a->tetrises>0?1.2f:0;int then=k-(a->tetrises>0),spot=spotOf(k,span);
 if(a->finished)return (Pair){empty[spot],0};
 if(!then)return (Pair){r+wonAt,-14};
 Pair p=heard(a,spotOf(then,span));p.q+=r;return p;
}
static int landings(const Board *b,int piece,int k,int span,Board *a,Pair *p,float *u){
 Board x=*b;x.score=x.linesCleared=x.tetrises=x.finished=0;x.horizon=1;int n=choices(&x,piece,a),spot=spotOf(k,span);
 for(int j=0;j<n;j++){p[j]=landed(a+j,k,span);u[j]=worth(p[j],spot);}return n; // one price for all a move's landings
}
static Pair best(const Board *b,int piece,int go,int span,Board *to){
 Board a[MAXC];Pair p[MAXC];float u[MAXC];int spot=spotOf(go,span),n=landings(b,piece,go,span,a,p,u),k=0;if(!n){if(to){*to=*b;to->finished=1;to->tetrises=to->score=0;}return (Pair){empty[spot],0};}
 if(to&&safe){int live=0;for(int i=0;i<n;i++)live|=!a[i].finished;if(live)for(int i=0;i<n;i++)if(a[i].finished)u[i]=-INFINITY;}
 for(int i=1;i<n;i++)if(u[i]>u[k])k=i;
 if(go==1)for(int i=0;i<n;i++)if(a[i].tetrises)k=i; // done
 if(to&&ahead>1&&!(go==1&&a[k].tetrises)){
  float top=-INFINITY;int pick=k;
  for(int c=0;c<ahead&&c<n;c++){int i=0;for(int j=1;j<n;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY)break;u[i]=-INFINITY;
   float v=0;int then=go-(a[i].tetrises>0);
   if(a[i].finished)v=worth(p[i],spot);else{for(int q=0;q<7;q++)v+=worth(best(a+i,q,then,span,0),spot)/7;v=Keep*v+(a[i].tetrises>0?1.2f:0);}
   if(v>top){top=v;pick=i;}}
  k=pick;}
 if(to)*to=a[k];return p[k];
}
// PARTNER=x: every other piece is a weaker partner's, which lands it at random among the landings within x thousand points of the best by this network alone, always told a top-out costs 22 Tetrises (300 pieces, a race to ten and 150),
// so that it's the same partner whatever the player is told. The player searches as if it had the next piece too.
static float partner;
static int partners(const Board *b,int piece,unsigned r,Board *to){
 int spot=Near*Steps+1+(int)(log(22/Low)/log(High/Low)*(Steps-1)+.5),n,m=0;Board a[MAXC],x=*b;float u[MAXC],top=-INFINITY;x.score=x.linesCleared=x.tetrises=x.finished=0;x.horizon=1;n=choices(&x,piece,a);
 if(!n){*to=*b;to->finished=1;to->tetrises=0;return 0;}
 for(int j=0;j<n;j++){u[j]=a[j].finished?empty[spot]-1.2f*life[spot]:worth(heard(a+j,spot),spot)+(a[j].tetrises>0?1.2f:0);if(u[j]>top)top=u[j];}
 for(int j=0;j<n;j++)m+=u[j]>=top-partner;r%=m;for(int j=0;j<n;j++)if(u[j]>=top-partner&&!r--){*to=a[j];break;}return n;
}
static FILE *dump;static int starts;static struct {int go;Board b;} *from;
static Board board60(const char *r){Board b={0};for(int y=0;y<20;y++){int v;assert(sscanf(r+3*y,"%3x",&v)==1);for(int x=0;x<10;x++)if(v>>(9-x)&1)flip(&b,y,x);}return b;}
static void settings(void){
 if(getenv("PRICED"))over=atof(getenv("PRICED"));if(getenv("PARTNER"))partner=atof(getenv("PARTNER"));if(getenv("FLAT"))flat=atof(getenv("FLAT"));if(getenv("SCALE"))scale=atof(getenv("SCALE"));ahead=getenv("LOOK")?atoi(getenv("LOOK")):0;odd=getenv("ODD")!=0;both=getenv("BOTH")!=0;safe=getenv("SAFE")!=0;if(getenv("EVERY"))every=atoi(getenv("EVERY"));
 if(getenv("DUMP"))assert(dump=fopen(getenv("DUMP"),"wb"));
 if(getenv("FROM")){FILE *f=fopen(getenv("FROM"),"r");assert(f);char r[80];int k;from=malloc(sizeof *from*1000000);while(fscanf(f,"%d %60s",&k,r)==2){from[starts].go=k;from[starts++].b=board60(r);}fclose(f);assert(starts);}
}
static void keep(const Board *b,int g,int t,int k,int span){
 int spot=spotOf(k,span);Cache c;Board x=*b;if(both&&worth(says(flipped(x),spot),spot)>worth(says(x,spot),spot))x=flipped(x);x.horizon=spot;float y=forward(&x,&s.target,&slow,&c),l=logit(&s.target,&c);int h[4]={g,t,k,span};fwrite(h,4,4,dump);fwrite(c.sum,4,D,dump);fwrite(&y,4,1,dump);fwrite(&l,4,1,dump);
}
static void play1(int span,long first,int games){
 int marks=getenv("MARKS")!=0,stop=getenv("STOP")?atoi(getenv("STOP")):0;FILE *handed=getenv("HAND")?fopen(getenv("HAND"),"w"):0;int endless=getenv("ENDLESS")?atoi(getenv("ENDLESS")):0,most=getenv("PIECES")?atoi(getenv("PIECES")):2000000; // PIECES=n: a game of n pieces at most
 for(int g=0;g<games;g++){
  Pieces p={(unsigned)(first+g)*2654435761u+1};Board b={0};int k=span,t=0,other=0,cells=0,dead=0;careless=0;
  if(endless){int outs=0,made=0;for(;t<endless;t++){Board a;best(&b,nextPiece(&p),span,span,&a);if(a.finished){outs++;b=(Board){0};continue;}if(a.tetrises)made++;else other+=a.linesCleared;b=a;}printf("%ld,%d,%d,%d,%d\n",first+g,t,outs,made,other);continue;}
  if(from){b=from[(first+g)%starts].b;k=from[(first+g)%starts].go;}int began=k,high=maxHeight(&b),mark[3]={0};
  while(k>stop&&!dead&&t<most){Board a;int piece=nextPiece(&p);if(partner&&((first+g+t)&1)){unsigned r=(p.state^(p.state>>15))*2246822519u;partners(&b,piece,(r^(r>>13))>>4,&a);}else best(&b,piece,k,span,&a);t++;dead=a.finished;
   if(odd&&dead){Board z[MAXC];Pair w[MAXC];float u[MAXC];int n=landings(&b,piece,k,span,z,w,u);for(int j=0;j<n;j++)if(!z[j].finished){careless++;break;}}
   if(a.tetrises){k--;for(int j=0;j<3;j++)if(began-k==(int[]){10,25,50}[j])mark[j]=t;}else other+=a.linesCleared;b=a;if(dump&&k&&!dead&&(first+g+t)%every==0)keep(&b,first+g,t,k,span);}
  for(int y=0;y<20;y++)cells+=__builtin_popcount(b.rows[y]);
  if(handed&&!dead){fprintf(handed,"%d ",k);for(int y=0;y<20;y++)fprintf(handed,"%03x",b.rows[y]);fputs("\n",handed);}
  printf("%ld,%d,%d,%d,%d,%d",first+g,!dead,t,began-k,other,cells);if(odd)printf(",%d,%d",high,careless);if(marks)printf(",%d,%d,%d",mark[0],mark[1],mark[2]);puts("");
 }
}
typedef struct {Board b;Pair y,v;int spot;} Seen;
static Pieces own;static int ends; // ENDS=1: only the inputs for the Tetrises to go are trained, on boards with 1 to 30 to go, so with more than that it plays to the last bit as it did
static void deal(int j,Board *b,int *k,int *span){ // slots by eights: four play 1 to 10, three 11 to 200, one 200 to 20,000
 int r=j&7,messy=starts&&j>>3&1;double u=uniform(&own);
 if(r<4)*span=u<.4?10:u<.5?3:1+(int)(uniform(&own)*10);else *span=r<7?(int)(11*pow(200/11.,u)):(int)(200*pow(100,u));
 *k=!messy&&r<4?*span:1+(int)(uniform(&own)**span);if(r>=4&&uniform(&own)<.2)*k=1+(int)(uniform(&own)*(*span<Near?*span:Near)); // and enough of the last stretch of long races
 if(ends&&*k>Near)*k=1+(int)(uniform(&own)*Near);
 *b=messy?from[(int)(uniform(&own)*starts)].b:(Board){0};
}
static void trainer(char **v){
 ends=getenv("ENDS")!=0;
 unsigned seed=atoi(v[3]);int updates=atoi(v[4]);s.net=s.target;build(&s.net,&online);ahead=0;
 enum {Long=300};static Board on[Streams];static int go[Streams],span[Streams],age[Streams],then[N];static Seen got[N];static Net mean;double kept=0;
 own.state=seed^0x1b2f77u;for(int j=0;j<Streams;j++)deal(j,on+j,go+j,span+j);
 float peak=getenv("TRAIN_RATE")?atof(getenv("TRAIN_RATE")):.0002f;double t0=now(),miss[2]={0};long outs[3]={0},made[3]={0},pieces[3]={0};int at=0;
 for(int up=1;up<=updates;up++){
  int last[Streams];memset(last,-1,sizeof last);
  for(int n=0;n<N;n++){
   int j=at;at=(at+1)%Streams;Board b=on[j],seven[7];double sum=0,risk=0;int k=go[j],i=span[j],c=(j&7)<4?0:(j&7)<7?1:2,spot=spotOf(k,i);
   for(int p=0;p<7;p++){Pair u=best(&b,p,k,i,seven+p);sum+=u.q/7;risk+=exp(u.l)/7;}
   got[n]=(Seen){b,{Keep*sum,log(Keep*risk)},says(b,spot),spot};then[n]=-1;if(last[j]>=0)then[last[j]]=n;
   Board a=seven[nextPiece(&stream[j])];last[j]=n;age[j]++;
   if(!(j>>3&1))pieces[c]++,made[c]+=a.tetrises>0,outs[c]+=a.finished;
   if(a.tetrises)k--;
   if(a.finished||!k||(c&&age[j]>=Long)){last[j]=-1;age[j]=0;deal(j,&a,&k,&i);}
   a.score=a.linesCleared=a.tetrises=a.finished=0;on[j]=a;go[j]=k;span[j]=i;
  }
  for(int n=N-1;n>=0;n--)if(then[n]>=0){got[n].y.q+=TRACE*(got[then[n]].y.q-got[then[n]].v.q);got[n].y.l+=TRACE*(got[then[n]].y.l-got[then[n]].v.l);if(got[n].y.l>0)got[n].y.l=0;}
  learningRate=peak*(up<updates*3/4?1:.02f+.98f*(updates-up)/(updates/4.f));
  for(int e=0;e<EPOCHS;e++){
   for(int i=0;i<N;i++){int k=i+(int)(uniform(&shuffle)*(N-i));Seen x=got[i];got[i]=got[k];got[k]=x;}
   for(int i=0;i<N;i+=MINI){
    static Table dt;static Net g;memset(&dt,0,sizeof dt);memset(&g,0,sizeof g);
    for(int j=i;j<i+MINI;j++){Cache c;Board b=got[j].b;b.horizon=got[j].spot;float d=forward(&b,&s.net,&online,&c)-got[j].y.q,l=logit(&s.net,&c)-got[j].y.l;miss[0]+=d*d;miss[1]+=l*l;backBoth(&c,d,l,&g,&dt,&b);}
    kernelGradient(&g,&dt);if(ends){static Net all;all=g;memset(&g,0,sizeof g);memcpy(g.dense[Spatial+16],all.dense[Spatial+16],16*sizeof g.dense[0]);}update(&g);
   }}
  ema();refresh();
  {double w=kept?1-.001:0;if(up>updates/4||!kept){kept=1;for(size_t i=0;i<sizeof(Net)/4;i++)((float*)&mean)[i]=w*((float*)&mean)[i]+(1-w)*((float*)&s.net)[i];}} // over about 1,000 updates
  if(up%50==0){printf("%d,%.0f,%.4f,%.4f",up,now()-t0,sqrt(miss[0]/(50.*N*EPOCHS)),sqrt(miss[1]/(50.*N*EPOCHS)));for(int c=0;c<3;c++)printf(",%.3f,%.0f",(double)pieces[c]/made[c],outs[c]?made[c]/(double)outs[c]:0);puts("");fflush(stdout);memset(miss,0,sizeof miss);memset(outs,0,sizeof outs);memset(made,0,sizeof made);memset(pieces,0,sizeof pieces);}
  if(up==updates||up%1000==0){char n[900];snprintf(n,sizeof n,"%s.bin",v[5]);FILE *f=fopen(n,"wb");assert(f&&fwrite(&mean,sizeof mean,1,f)==1&&!fclose(f));}
 }
}
int main(int c,char **v){
 settings();assert(c==6);init(strcmp(v[1],"train")?1:atoi(v[3]));player(v[2]);
 if(!strcmp(v[1],"play"))play1(atoi(v[3]),atol(v[4]),atoi(v[5]));else{assert(!strcmp(v[1],"train"));trainer(v);}
}
