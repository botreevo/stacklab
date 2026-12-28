/* Races to any number of Tetrises, in the fewest pieces, by one network. A top-out starts the race over. Grown from totens.c, which has ten only.

   races play PLAYER SPAN FIRST GAMES    games FIRST on from an empty board, a race to SPAN. A line each: game,finished,pieces,Tetrises made,lines cleared otherwise,cells left.
                                         A game is one try: it ends at the last Tetris or a top-out (tools/totens.py)
   races level PLAYER SPAN - -           what an empty board is said to take with 1, 2, 5, 10, 20, 50 and 100 to go, and with all of them
   races train PLAYER SEED UPDATES OUT   self-play from PLAYER: OUT.bin and OUT.rule, the running average of the last updates
   races start OLD.bin OLD.rule OUT -    totens.c's network with the new inputs at 0, and the first guess at every level. BEND=T in the environment, see bend
   PLAYER is NET.bin:FILE.rule, a network of this kind. OLD=1 in the environment, with play: NET.bin:FILE.rule is one of totens.c's: over ten to go it's told ten, and
                                         a Tetris is worth what the tenth is. OLD=2: the same, but told what a top-out costs in this race. NET.bin:n: a network that counts Tetrises,
                                         told n pieces are left until ten Tetrises are, and 10 a Tetris + 40 from there
   In the environment, as in totens.c: LOOK=n, BOTH=1, SAFE=1, FROM=FILE, ODD=1. With FROM the file's to go is played, in a race to SPAN.
   DUMP=FILE keeps one board in 8 (EVERY=n) after a landing: int32 game, pieces so far, to go, span; then the last hidden sums and the output
   ENDLESS=n, with play: a game is n pieces with 100 to go for ever, starting over after a top-out: game,pieces,top-outs,Tetrises,other lines

   The network is told the Tetrises to go, as totens.c's was up to 20 and up to its longest clock at 100 or more, and the length of the race, its span.
   If U is what it says of a board, the pieces still expected are q x (level(to go, span) - U), and over 100 to go a fixed number more for each.
   A top-out costs the race from its start and as much again, at least 150 pieces.
   Build: -DCAP=2700 -DCLOCK=340 -DINPUTS=32 -DTETRIS_ONLY=1 -DSURVIVAL=0 -DWIDTH=16 -DSPATIAL=1 -DDELTA=2 -DCACHES=2 -DFAST=1 -DSWIFT=1 -DDECAY=0 -DBANDROWS=5 -DROLL=0 -DSLIDING=0 */
#include "zen.c"
#include <stddef.h>
enum {Spans=27,Most=100,Knots=9};
static const int spans[Spans]={1,2,3,4,5,6,7,8,9,10,12,15,20,25,30,40,50,60,80,100,130,200,300,400,500,700,1000},knots[Knots]={1,2,3,5,10,20,35,60,100};
_Static_assert(CAP==Spans*Most&&INPUTS==32,"see the build line");
static float q=12.9f,guess[Spans][Most+1],more[Spans],lost[Spans],add[Spans][Knots]; // guess: the first. add: what's been learned on top
// BEND=T: what a board is behind an empty one by, up to T, is the network's word, x. Behind by more it's T e^(x/T - 1), so a word of 25 can say 270 with T = 5. In a race to
// 1,000 a top-out costs 2,000 of these units, and weights that must tell 12 from 13 pieces can't also say that. Errors count in proportion out there. 0: the plain word
static float mid[Spans][Most+1],bent; // mid: an empty board's word at the start
static float bend(float x){return !bent||x>-bent?x:-bent*expf(fminf(-x/bent-1,12));}
static float slope_(float x){return !bent||x>-bent?1:expf(fminf(-x/bent-1,12));}
static float life; // NET.bin:dP: a dial network of the 10,000-piece kind (both.c), a life priced at P Tetrises
static void dialAt(double tetrises,float *x){double u=2*log(tetrises/3)/log(2e4)-1;memset(x,0,16*sizeof *x);x[0]=u;for(int j=0;j<9;j++){double d=(u-(j-4)/4.)*4;x[1+j]=exp(-.5*d*d);}x[15]=1;}
static int old,counts,ahead,both,safe,every=8,odd,careless;static float tenth;
static int toldPieces(int k){return k<=20?10*k+40:(int)(240+100*log(k/20.)/log(5)+.5);}
static int place_(int span){int i=0;while(i<Spans&&spans[i]!=span)i++;assert(i<Spans);return i;}
static int spotOf(int k,int i){return i*Most+(k<Most?k:Most);}
static void inputs(void){
 for(int i=0;i<Spans;i++)for(int k=1;k<=Most;k++){
  float *x=basis[spotOf(k,i)];memset(x,0,sizeof basis[0]);clockAt(toldPieces(k),340,x);if(old||counts)continue;
  double u=2*log(spans[i])/log(1000)-1;x[16]=u;for(int j=0;j<14;j++){double d=(u-(j-6.5)/6.5)*6.5;x[17+j]=exp(-.5*d*d);}x[31]=1;
 }
}
static float levelAt(int k,int i){ // k to 100
 int n=0;while(n<Knots-2&&k>knots[n+1])n++;float t=(k-knots[n])/(float)(knots[n+1]-knots[n]);return guess[i][k]+(1-t)*add[i][n]+t*add[i][n+1];
}
static float table[Spans][Most+1];
static void levels(void){for(int i=0;i<Spans;i++){for(int k=1;k<=Most;k++)table[i][k]=levelAt(k,i);more[i]=0;}}
static float says(Board b,int spot){Cache c;b.horizon=spot;return cached(&b,&s.target,&c);}
static float heard(const Board *b,int spot){float y=says(*b,spot);return both?fmaxf(y,says(flipped(*b),spot)):y;}
static float dialled(Board b){Cache c;b.horizon=1;float y=cached(&b,&s.target,&c);return y-1.2f*life*expf(logit(&s.target,&c));} // in thousands of points
static float empty;
static float worthNow(const Board *b,int k,int i){ // -pieces to come / q
 if(!k)return 0;
 if(old)return heard(b,spotOf(k<10?k:10,0))-table[0][k<10?k:10]-(k>10?(k-10)*tenth:0);
 int c=k<Most?k:Most;return bend(heard(b,spotOf(k,i))-mid[i][c])+mid[i][c]-table[i][c]-(k>Most?(k-Most)*more[i]:0);
}
static void prices(void){ // what a top-out is worth
 levels();Board b={0};
 for(int i=0;i<Spans;i++){
  if(spans[i]>Most){float a=worthNow(&b,60,i),z=worthNow(&b,Most,i);more[i]=(a-z)/(Most-60);}
  float all=-q*worthNow(&b,old==1?10:spans[i],i);lost[i]=-(all+fmaxf(150,all))/q;
 }
}
static void readNet_(const char *name,Net *n){
 FILE *f=fopen(name,"rb");assert(f);fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);long head=offsetof(Net,dense)+sizeof n->dense[0]*(Spatial+16);
 if(size==sizeof *n)assert(fread(n,size,1,f)==1);
 else{assert(size==(long)(sizeof *n-16*sizeof n->dense[0]));memset(n,0,sizeof *n);assert(fread(n,head,1,f)==1&&fread((char*)n+head+16*sizeof n->dense[0],size-head,1,f)==1);}fclose(f);
}
static void oldRule(const char *name,float *base){FILE *f=fopen(name,"r");int t;assert(f&&fscanf(f,"%f",&q)==1);for(int k=1;k<=10;k++)assert(fscanf(f,"%d %f",&t,base+k)==2&&t==10*k+40);fclose(f);}
static void player(const char *text){
 char t[900];snprintf(t,sizeof t,"%s",text);char *c=strchr(t,':');assert(c);*c++=0;readNet_(t,&s.target);if(*c=='d'){life=atof(c+1);dialAt(life,basis[1]);build(&s.target,&slow);Board b={0};empty=cached(&b,&s.target,&(Cache){});return;}counts=strspn(c,"0123456789")==strlen(c)?atoi(c):0;
 if(counts){old=0;for(int n=1;n<=340;n++){memset(basis[n],0,sizeof basis[0]);clockAt(n,340,basis[n]);}}else inputs();
 build(&s.target,&slow);
 if(old){oldRule(c,guess[0]);tenth=guess[0][10]-guess[0][9];Board b={0};tenth-=says(b,spotOf(10,0))-says(b,spotOf(9,0));}
 else if(!counts){FILE *f=fopen(c,"rb");assert(f&&fread(&q,4,1,f)==1&&fread(guess,sizeof guess,1,f)==1&&fread(add,sizeof add,1,f)==1&&fread(mid,sizeof mid,1,f)==1&&fread(&bent,4,1,f)==1);fclose(f);}
 if(!counts)prices();
}
static void ruleOut(const char *name,const float (*a)[Knots]){FILE *f=fopen(name,"wb");assert(f&&fwrite(&q,4,1,f)==1&&fwrite(guess,sizeof guess,1,f)==1&&fwrite(a,sizeof add,1,f)==1&&fwrite(mid,sizeof mid,1,f)==1&&fwrite(&bent,4,1,f)==1&&!fclose(f));}
static int left; // pieces the counting network is told: the same for every board looked at in one move, but one less a piece on
static float gone(int k,int i){if(life)return empty-1.2f*life;return counts?0:lost[i]-(old==1&&k>10?(k-10)*tenth:0);} // a top-out with k to go. OLD=1 prices it as a race to ten does with ten to go
static float landing(const Board *a,int k,int i){ // k: to make before it
 if(counts)return .001f*a->score+(a->finished?0:heard(a,left));
 if(life)return .001f*a->score+(a->finished?gone(k,i):both?fmaxf(dialled(*a),dialled(flipped(*a))):dialled(*a));
 return a->finished?gone(k,i):worthNow(a,k-(a->tetrises>0),i);
}
static int landings(const Board *b,int piece,int k,int i,Board *a,float *u){
 Board x=*b;x.score=x.linesCleared=x.tetrises=x.finished=0;x.horizon=100;int n=choices(&x,piece,a);for(int j=0;j<n;j++)u[j]=landing(a+j,k,i);return n;
}
static float best(const Board *b,int piece,int go,int span,Board *to){
 if(to)left=go>10?counts:10*go+39;
 Board a[MAXC];float u[MAXC];int n=landings(b,piece,go,span,a,u),k=0;if(!n){if(to){*to=*b;to->finished=1;to->tetrises=to->score=0;}return gone(go,span);}
 if(to&&safe){int live=0;for(int i=0;i<n;i++)live|=!a[i].finished;if(live)for(int i=0;i<n;i++)if(a[i].finished)u[i]=-INFINITY;}
 for(int i=1;i<n;i++)if(u[i]>u[k])k=i;
 if(go==1)for(int i=0;i<n;i++)if(a[i].tetrises)k=i; // done
 if(to&&ahead>1&&!(go==1&&a[k].tetrises)){
  float top=-INFINITY;int pick=k;
  left--;for(int c=0;c<ahead&&c<n;c++){int i=0;for(int j=1;j<n;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY)break;u[i]=-INFINITY;
   float v=0;int then=go-(a[i].tetrises>0);
   if(a[i].finished)v=gone(go,span);else{for(int p=0;p<7;p++)v+=best(a+i,p,then,span,0)/7;v=life?.997f*v+.001f*a[i].score:v+(counts?.001f*a[i].score:-1/q);}
   if(v>top){top=v;pick=i;}}
  k=pick;}
 if(to)*to=a[k];return u[k];
}
static FILE *dump;static int starts;static struct {int go;Board b;} *from;
static Board board60(const char *r){Board b={0};for(int y=0;y<20;y++){int v;assert(sscanf(r+3*y,"%3x",&v)==1);for(int x=0;x<10;x++)if(v>>(9-x)&1)flip(&b,y,x);}return b;}
static void settings(void){
 old=getenv("OLD")?atoi(getenv("OLD")):0;ahead=getenv("LOOK")?atoi(getenv("LOOK")):0;odd=getenv("ODD")!=0;both=getenv("BOTH")!=0;safe=getenv("SAFE")!=0;if(getenv("EVERY"))every=atoi(getenv("EVERY"));
 if(getenv("DUMP"))assert(dump=fopen(getenv("DUMP"),"wb"));
 if(getenv("FROM")){FILE *f=fopen(getenv("FROM"),"r");assert(f);char r[80];int k;from=malloc(sizeof *from*1000000);while(fscanf(f,"%d %60s",&k,r)==2){from[starts].go=k;from[starts++].b=board60(r);}fclose(f);assert(starts);}
}
static void keep(const Board *b,int g,int t,int k,int i){
 int spot=spotOf(k,i);Cache c;Board x=*b;if(both&&says(flipped(x),spot)>says(x,spot))x=flipped(x);x.horizon=spot;float y=forward(&x,&s.target,&slow,&c);int h[4]={g,t,k,spans[i]};fwrite(h,4,4,dump);fwrite(c.sum,4,D,dump);fwrite(&y,4,1,dump);
}
static void play1(int span,long first,int games){
 int i=old||counts||life?0:place_(span),endless=getenv("ENDLESS")?atoi(getenv("ENDLESS")):0;
 if(old==2){Board b={0};float all=-q*worthNow(&b,span,0);lost[0]=-(all+fmaxf(150,all))/q;}
 for(int g=0;g<games;g++){
  Pieces p={(unsigned)(first+g)*2654435761u+1};Board b={0};int k=span,t=0,other=0,cells=0,dead=0;careless=0;
  if(endless){int outs=0,made=0;for(;t<endless;t++){Board a;best(&b,nextPiece(&p),Most,i,&a);if(a.finished){outs++;b=(Board){0};continue;}if(a.tetrises)made++;else other+=a.linesCleared;b=a;}printf("%ld,%d,%d,%d,%d\n",first+g,t,outs,made,other);continue;}
  if(from){b=from[(first+g)%starts].b;k=from[(first+g)%starts].go;}int began=k,high=maxHeight(&b);
  while(k&&!dead&&t<200000){Board a;int piece=nextPiece(&p);best(&b,piece,k,i,&a);t++;dead=a.finished;
   if(odd&&dead){Board z[MAXC];float u[MAXC];int n=landings(&b,piece,k,i,z,u);for(int j=0;j<n;j++)if(!z[j].finished){careless++;break;}}
   if(a.tetrises)k--;else other+=a.linesCleared;b=a;if(dump&&k&&!dead&&(first+g+t)%every==0)keep(&b,first+g,t,k,i);}
  for(int y=0;y<20;y++)cells+=__builtin_popcount(b.rows[y]);
  printf("%ld,%d,%d,%d,%d,%d",first+g,!k,t,began-k,other,cells);if(odd)printf(",%d,%d",high,careless);puts("");
 }
}
typedef struct {Board b;float y,v;short k,i;} Seen;
static Pieces own;
static void deal(int j,Board *b,int *k,int *i){ // slots by eights: four play 1 to 10, three 12 to 200, one 300 to 1,000
 int r=j&7,messy=starts&&j>>3&1;double u=uniform(&own);
 if(r<4)*i=u<.4?9:u<.5?2:(int)(uniform(&own)*10);else *i=r<7?10+(int)(u*12):22+(int)(u*5);
 int n=spans[*i];*k=!messy&&r<4?n:1+(int)(uniform(&own)*n);*b=messy?from[(int)(uniform(&own)*starts)].b:(Board){0};
}
static void trainer(char **v){
 unsigned seed=atoi(v[3]);int updates=atoi(v[4]);assert(!old&&!counts);s.net=s.target;build(&s.net,&online);ahead=0;
 enum {Long=300};static Board on[Streams];static int go[Streams],span[Streams],age[Streams],then[N];static Seen got[N];static Net mean;static float meanAdd[Spans][Knots];double kept=0;
 own.state=seed^0x1b2f77u;for(int j=0;j<Streams;j++)deal(j,on+j,go+j,span+j);
 float peak=getenv("TRAIN_RATE")?atof(getenv("TRAIN_RATE")):.0002f;double t0=now(),miss=0;long outs[3]={0},made[3]={0},pieces[3]={0};int at=0;prices();
 for(int up=1;up<=updates;up++){
  int last[Streams];memset(last,-1,sizeof last);
  for(int n=0;n<N;n++){
   int j=at;at=(at+1)%Streams;Board b=on[j],seven[7];float sum=0;int k=go[j],i=span[j],c=(j&7)<4?0:(j&7)<7?1:2;
   for(int p=0;p<7;p++){float u=best(&b,p,k,i,seven+p);sum+=(k==1&&seven[p].tetrises?0:u)/7;}
   got[n]=(Seen){b,sum-1/q,worthNow(&b,k,i),k<Most?k:Most,i};if(k>Most)got[n].y+=(k-Most)*more[i],got[n].v+=(k-Most)*more[i]; // as if 100 were left
   then[n]=-1;if(last[j]>=0)then[last[j]]=n;
   Board a=seven[nextPiece(&stream[j])];last[j]=n;age[j]++;
   if(!(j>>3&1))pieces[c]++,made[c]+=a.tetrises>0,outs[c]+=a.finished;
   if(a.tetrises)k--;
   if(a.finished||!k||(c&&age[j]>=Long)){last[j]=-1;age[j]=0;deal(j,&a,&k,&i);}
   a.score=a.linesCleared=a.tetrises=a.finished=0;on[j]=a;go[j]=k;span[j]=i;
  }
  static float off[Spans][Knots],count[Spans][Knots];memset(off,0,sizeof off);memset(count,0,sizeof count);
  for(int n=N-1;n>=0;n--)if(then[n]>=0)got[n].y+=TRACE*(got[then[n]].y-got[then[n]].v); // the luck of the pieces is out already
  for(int n=0;n<N;n++){int k=got[n].k,i=got[n].i,m=0;while(m<Knots-2&&k>knots[m+1])m++;float t=(k-knots[m])/(float)(knots[m+1]-knots[m]),d=got[n].y-got[n].v;d=d>1?1:d<-1?-1:d;
   off[i][m]+=(1-t)*d;count[i][m]+=1-t;off[i][m+1]+=t*d;count[i][m+1]+=t;}
  float fall=up<updates*3/4?1:.02f+.98f*(updates-up)/(updates/4.f);learningRate=peak*fall;
  for(int e=0;e<EPOCHS;e++){
   for(int i=0;i<N;i++){int k=i+(int)(uniform(&shuffle)*(N-i));Seen x=got[i];got[i]=got[k];got[k]=x;}
   for(int i=0;i<N;i+=MINI){
    static Table dt;static Net g;memset(&dt,0,sizeof dt);memset(&g,0,sizeof g);
    for(int j=i;j<i+MINI;j++){Cache c;Board b=got[j].b;b.horizon=spotOf(got[j].k,got[j].i);int k=got[j].k,i=got[j].i;float x=forward(&b,&s.net,&online,&c)-mid[i][k],d=(bend(x)+mid[i][k]-table[i][k]-got[j].y)/slope_(x);miss+=d*d;d=d>1?1:d<-1?-1:d;back(&c,d,0,&g,&dt,&b);}
    kernelGradient(&g,&dt);update(&g);
   }}
  ema();for(int i=0;i<Spans;i++)for(int m=0;m<Knots;m++)add[i][m]-=.1f*fall*off[i][m]/(count[i][m]+10); // a level too high says too many pieces
  prices();
  {double w=kept?1-.001:0;if(up>updates/4||!kept){kept=1;for(size_t i=0;i<sizeof(Net)/4;i++)((float*)&mean)[i]=w*((float*)&mean)[i]+(1-w)*((float*)&s.net)[i];for(int i=0;i<Spans;i++)for(int m=0;m<Knots;m++)meanAdd[i][m]=w*meanAdd[i][m]+(1-w)*add[i][m];}} // over about 1,000 updates
  if(up%50==0){Board b={0};printf("%d,%.0f,%.4f",up,now()-t0,sqrt(miss/(50.*N*EPOCHS)));for(int c=0;c<3;c++)printf(",%.3f,%.0f",(double)pieces[c]/made[c],outs[c]?made[c]/(double)outs[c]:0);
   for(int i=0;i<Spans;i++)if(spans[i]==3||spans[i]==10||spans[i]==30||spans[i]==100||spans[i]==1000)printf(",%.1f",-q*worthNow(&b,spans[i],i));puts("");fflush(stdout);miss=0;memset(outs,0,sizeof outs);memset(made,0,sizeof made);memset(pieces,0,sizeof pieces);}
  if(up==updates||up%1000==0){char n[900];snprintf(n,sizeof n,"%s.bin",v[5]);FILE *f=fopen(n,"wb");assert(f&&fwrite(&mean,sizeof mean,1,f)==1&&!fclose(f));snprintf(n,sizeof n,"%s.rule",v[5]);ruleOut(n,meanAdd);}
 }
}
static void startFrom(char **v){
 float base[11];old=0;bent=getenv("BEND")?atof(getenv("BEND")):0;inputs();readNet_(v[2],&s.target);oldRule(v[3],base);build(&s.target,&slow);Board b={0};
 // up to ten, the old levels, which hold in a race to ten. From there what an empty board says plus 13.6 pieces a Tetris, and a top-out in 1,250 Tetrises (0.8% of races to ten)
 for(int i=0;i<Spans;i++)for(int k=1;k<=Most;k++)mid[i][k]=says(b,spotOf(k,i)),guess[i][k]=k<=10?base[k]:says(b,spotOf(k,i))+(q*(base[10]-says(b,spotOf(10,i)))+13.6f*(k-10))/q;
 char n[900];snprintf(n,sizeof n,"%s.bin",v[4]);FILE *f=fopen(n,"wb");assert(f&&fwrite(&s.target,sizeof(Net),1,f)==1&&!fclose(f));snprintf(n,sizeof n,"%s.rule",v[4]);ruleOut(n,add);
}
int main(int c,char **v){
 settings();assert(c==6);init(strcmp(v[1],"train")?1:atoi(v[3]));if(!strcmp(v[1],"start")){startFrom(v);return 0;}
 player(v[2]);
 if(!strcmp(v[1],"play"))play1(atoi(v[3]),atol(v[4]),atoi(v[5]));else if(!strcmp(v[1],"train"))trainer(v);
 else{int span=atoi(v[3]),i=old?0:place_(span);Board b={0};static const int at[]={1,2,5,10,20,50,100};for(int j=0;j<7;j++)if(at[j]<=span)printf("%d to go: %.1f\n",at[j],-q*worthNow(&b,at[j],i));printf("all %d: %.1f, a top-out %.1f\n",span,-q*worthNow(&b,span,i),-q*lost[i]);}
}
