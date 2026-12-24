/* A few playouts during play, at the closest calls, for the player that aims to win: PLAN.md, "A few playouts during play".
   winplay known  NET OWN RULE FORECAST STARTS FIRST N     what the player knows of the candidates of winfit.c's labels (same moves, EVERY and LATE) or winroom.c's: a line each
   winplay gate   NET OWN RULE FORECAST STARTS FIRST N ARM...   today's player plays; wherever an ARM lands elsewhere, both landings are played on SCORE times by it
        ARM   p:PRICE[:SPAN[:MOST[:LEAST[:SEARCH]]]]   playouts of SPAN pieces wherever one of them is likely to gain PRICE points of win share, LEAST to MOST a landing, after a search at the price SEARCH (RULE_OF=file is the guess, tools/pickfit.py)
              s:PRICE[:MASS]          no playouts, more search: MINE_PRICE and the pruner's share
              d:PRICE[:DEEPER]        no playouts, today's kind of search where every value is what a look further says: DEEPER 1 for one piece, n > 1 for two with n replies
              P, S                    the same, and the search counts on the rival's likely landing of this piece, not the board before it
   Those with today's search go before others. Environment as for winroom. */
#define PLAYING
#include "winfit.c"
#undef main
#include <time.h>
int mineRoots(void*,float*,float*,int*,int*,float*);void mineSet(float,float);void mineDeeper(int);
static double cpu(void){struct timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static void known(const char *starts,int first,int count){
 int late=env("LATE",30),every=env("EVERY",3);double margin=env("MARGIN",.01);FILE *f=fopen(starts,"rb");Record r[2];assert(f&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));
 puts("start,turn,cand,tetrises,rival_tetrises,lines,rival_lines,pieces,chance,gap,searched,depth,own_depth,landings,height,cleared,quick,searched2,one");
 for(int d=0;d<count&&fread(r,sizeof *r,2,f)==2;d++){
  Pieces rng={r[0].game};Side x=them[0]=(Side){boardOf(r[0].rows),r[0].lines,r[0].points/Unit,0};ends=0;
  for(int t=1;t<=Longest;t++)piece[t]=nextPiece(&rng);
  while(!done(them+ends)){assert(ends<Longest);them[ends+1]=them[ends];moveRival(them+ends+1,piece[ends+1],ends+1);ends++;}
  for(int t=1;!done(&x);t++){
   assert(t<=Longest);Side from=x;moveSide(&x,piece[t],t,1,THEM(t-1));
   if(mix(r[0].game*7919u+t)%every&&from.end-from.b.linesCleared>=late)continue;
   static Board z[MAXC];float gapS[MAXC],one[MAXC],seen;int depth[MAXC],b,m=mineRoots(z,gapS,one,depth,&b,&seen);
   const Side *y=THEM(t);Side c[Cands]={x};float gap[Cands]={0},v[7],best[MAXC];Board a[MAXC];int k=1,n=choices(&from.b,piece[t],a);if(!n)continue;
   assert(m==n&&!memcmp(z[b].rows,x.b.rows,sizeof x.b.rows));
   trained=1;float own=replies(c,y,v,0,t+1);
   for(int i=0;i<n;i++){Side q=from;landed(&q,a+i,t);best[i]=!memcmp(a[i].rows,c[0].b.rows,sizeof a->rows)?-INFINITY:replies(&q,y,v,0,t+1)-own;}
   while(k<Cands-1){int i=0;for(int j=0;j<n;j++)if(best[j]>best[i])i=j;if(!(best[i]>-margin))break;c[k]=from;landed(c+k,a+i,t);gap[k++]=best[i];best[i]=-INFINITY;}
   if(k<2)continue;
   float second=-INFINITY;for(int j=0;j<m;j++)if(j!=b&&gapS[j]>second)second=gapS[j];
   Side q=from;place(&q,piece[t],t);
   for(int i=0;i<k;i++){int at=-1;for(int j=0;j<m;j++)if(!memcmp(z[j].rows,c[i].b.rows,sizeof z->rows)&&(at<0||gapS[j]>gapS[at]))at=j;assert(at>=0);
    printf("%d,%d,%d,%d,%d,%d,%d,%d,%.4f,%.5f,%.5f,%d,%d,%d,%d,%d,%d,%.5f,%.5f\n",first+d,t,i,from.count,THEM(t-1)->count,from.end-from.b.linesCleared,THEM(t-1)->end-THEM(t-1)->b.linesCleared,c[0].b.horizon,own,gap[i],gapS[at],depth[at],depth[b],n,height(&c[i].b),
     c[i].b.linesCleared-from.b.linesCleared,!memcmp(q.b.rows,c[i].b.rows,sizeof q.b.rows),second,one[at]);}
  }
 }
}
/* How far playouts are likely to move the gap between a landing and the search's own: N(mu, s^2) points of win share, and one playout's noise. */
enum {Seen=16};static struct {float mu[Seen+1],s[Seen],noise[Seen];} guess;
static void guessOpen(void){FILE *f=fopen(getenv("RULE_OF"),"r");assert(f);float *p=(float*)&guess;for(int i=0;i<3*Seen+1;i++)assert(fscanf(f,"%f",p+i)==1);fclose(f);}
static float normal(float t){return t>6?0:exp(-.5*t*t)*.39894228-t*.5*erfc(t*.70710678);} // E max(0, z - t)
typedef struct {float price,mass,search;int plays,sees,shares,deeper,least,span,most;double seconds;long used,places,changed;} Arm;
static void playedOut(const Side *from,int q,int turn,const Side *rival,Side *x,Arm *arm){ // x: where the search landed
 if(done(x))return;
 static Board z[MAXC];float gap[MAXC],one[MAXC],chance;int depth[MAXC],b,m=mineRoots(z,gap,one,depth,&b,&chance),own=height(z+b),lines=from->end-from->b.linesCleared;
 enum {Some=12,Kept=1024};static struct {int at,n;float m0,v0,noise,M,V;double sum,sq;} a[Some];static double u0[Kept];int k=0,n0=0;if(m<2||depth[b]<1)return;
 Side quickly=*from,y=*rival;place(&quickly,q,turn);place(&y,q,turn);
 chance=chance<0?0:chance>1?1:chance;
 for(int i=0;i<m&&k<Some;i++)if(i!=b&&depth[i]&&one[i]>-.01f&&gap[i]>-.03f){
  float S=100*gap[i],o=100*one[i];o=o<-5?-5:o>5?5:o;
  float f[Seen+1]={1,log(chance*(1-chance)+.001),lines/130.f,log1p(fabsf(S)),1,o,o>0?o:0,log1p(fabsf(o)),depth[b]>1,depth[b]>2,depth[i]>1,!memcmp(quickly.b.rows,z[i].rows,sizeof z->rows),!memcmp(quickly.b.rows,z[b].rows,sizeof z->rows),height(z+i)-own,z[i].linesCleared-z[b].linesCleared,lines<30,S},mu=0,s=0,w=0;
  for(int j=0;j<Seen;j++){mu+=f[j]*guess.mu[j];s+=f[j]*guess.s[j];w+=f[j]*guess.noise[j];}mu+=S*guess.mu[Seen];if(mu>-.02f)mu=-.02f; // the search's own is never worse before a playout says so
 
  a[k].at=i;a[k].n=0;a[k].m0=mu;s=.03+exp(1.4-log1p(exp(1.4-s)));a[k].v0=s*s;a[k].noise=exp(2*w);a[k].sum=a[k].sq=0;k++;
 }
 uint32_t base=mix(mix(from->b.linesCleared*31u+turn)^(from->b.rows[0]*65537u+from->b.rows[1])^mix(from->b.rows[2]*4099u+q)); // its own luck, nothing to do with the game's pieces
 int best;for(;;){
  float top=0,second=-INFINITY,most=arm->price;best=-1;int pick=-1;
  for(int i=0;i<k;i++){double n=a[i].n,mean=n?a[i].sum/n:0,noise=(8*a[i].noise+(n?a[i].sq-n*mean*mean:0))/(8+n);a[i].V=1/(1/a[i].v0+n/noise);a[i].M=a[i].V*(a[i].m0/a[i].v0+a[i].sum/noise);}
  for(int i=0;i<k;i++)if(a[i].M>top){second=top;top=a[i].M;best=i;}else if(a[i].M>second)second=a[i].M;
  if(best>=0&&second<0)second=0;
  for(int i=0;i<k;i++){
   float d=i==best?top-second:top-a[i].M,noise=a[i].V>=a[i].v0*.9999f?a[i].noise:a[i].n/(1/a[i].V-1/a[i].v0);
   for(int more=a[i].n?4:arm->least;more<=64&&a[i].n+more<=arm->most;more*=2){
    float left=sqrtf(a[i].V-1/(1/a[i].V+more/noise));int extra=a[i].n+more-n0;float rate=left*normal(d/left)/(more+(extra>0?extra:0));
    if(rate>most){most=rate;pick=i;}
   }
  }
  if(pick<0)break;
  if(!a[pick].n&&!n0)arm->places++;
  int batch=a[pick].n?4:arm->least;
  for(int j=a[pick].n;j<a[pick].n+batch;j++){
   rivalOn(&y,mix(base+j),arm->span,turn);Side c=*from;
   if(j>=n0){landed(&c,z+b,turn);u0[j]=100*playQuick(c,arm->span,turn,0,0);n0=j+1;arm->used++;c=*from;}
   landed(&c,z+a[pick].at,turn);double e=100*playQuick(c,arm->span,turn,0,0)-u0[j];a[pick].sum+=e;a[pick].sq+=e*e;arm->used++;
  }
  a[pick].n+=batch;
 }
 if(best>=0){*x=*from;landed(x,z+a[best].at,turn);}
}
static const Side *seen(const Side *rival,int q,int turn){static Side y;y=*rival;place(&y,q,turn);return &y;}
static void gateArms(const char *starts,int first,int count,int arms,char **names){
 static Arm arm[16];float price0=atof(getenv("MINE_PRICE")),mass0=.8f;double base=0;long asked=0;assert(arms<=16);
 for(int i=0;i<arms;i++){arm[i]=(Arm){.span=10,.most=128,.least=4,.search=price0,.mass=mass0,.plays=(names[i][0]|32)=='p',.sees=names[i][0]<'a'};if(arm[i].plays)sscanf(names[i]+2,"%f:%d:%d:%d:%f",&arm[i].price,&arm[i].span,&arm[i].most,&arm[i].least,&arm[i].search);else if(names[i][0]=='d'){arm[i].deeper=1;sscanf(names[i]+2,"%f:%d",&arm[i].price,&arm[i].deeper);}else sscanf(names[i]+2,"%f:%f",&arm[i].price,&arm[i].mass);if(arm[i].plays&&!guess.mu[0])guessOpen();}
 int score=env("SCORE",128),span=env("WITHIN",10),later=env("LATER",30);FILE *f=fopen(starts,"rb");Record r[2];assert(f&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));
 puts("start,moves,turn,arms,tetrises,rival_tetrises,lines,gain,gain_se,gain_later,gain_later_se"); // arms: a bit for each that lands there
 for(int d=0;d<count&&fread(r,sizeof *r,2,f)==2;d++){
  game(r);static Side other[16][Longest+1];double t0;asked+=steps;
  for(int i=0;i<arms;i++)if(!arm[i].plays){mineSet(arm[i].price,arm[i].mass);mineDeeper(arm[i].deeper);t0=cpu();for(int t=1;t<=steps;t++){other[i][t]=path_[t].x;moveSide(other[i]+t,piece[t],t,1,arm[i].sees?seen(THEM(t-1),piece[t],t):THEM(t-1));}arm[i].seconds+=cpu()-t0;}
  mineSet(price0,mass0);mineDeeper(0);
  for(int t=1;t<=steps;t++){
   Side z=path_[t].x;t0=cpu();moveSide(&z,piece[t],t,1,THEM(t-1));base+=cpu()-t0;assert(alike(&z,&path_[t].own));
   for(int i=0;i<arms;i++)if(arm[i].plays){
    int again=arm[i].sees||arm[i].search!=price0;Side a=z;t0=cpu(); // today's search is still in mind for those that share it, and they come first
    if(again){a=path_[t].x;mineSet(arm[i].search,mass0);moveSide(&a,piece[t],t,1,arm[i].sees?seen(THEM(t-1),piece[t],t):THEM(t-1));mineSet(price0,mass0);}
    playedOut(&path_[t].x,piece[t],t,THEM(t-1),&a,arm+i);other[i][t]=a;arm[i].seconds+=cpu()-t0;if(!again)arm[i].shares=1;
   }
  }
  printf("%d,%d,0,0,,,,,,,\n",first+d,steps);
  for(int t=1;t<=steps;t++)for(int i=0;i<arms;i++){
   const Side *x=&path_[t].x,*o=&path_[t].own,*n=other[i]+t,*y=THEM(t);if(!memcmp(n->b.rows,o->b.rows,sizeof n->b.rows))continue;
   int same=0;for(int j=0;j<arms;j++)if(!memcmp(other[j][t].b.rows,n->b.rows,sizeof n->b.rows))same|=1<<j;if(same&((1<<i)-1))continue;
   double e=0,ee=0,l=0,ll=0;uint32_t seed=mix(r[0].game+t*2654435761u);
   for(int j=0;j<score;j++){rivalOn(y,mix(~seed+j*2u),later,t);double z[2],u=playQuick(*n,later,t,span,z)-playQuick(*o,later,t,span,z+1);z[0]-=z[1];e+=z[0];ee+=z[0]*z[0];l+=u;ll+=u*u;}
   e/=score;l/=score;
   printf("%d,%d,%d,%d,%d,%d,%d,%.5f,%.5f,%.5f,%.5f\n",first+d,steps,t,same,x->count,THEM(t-1)->count,x->end-x->b.linesCleared,e,sqrt(fmax(0,ee/score-e*e)/score),l,sqrt(fmax(0,ll/score-l*l)/score));
  }
  fflush(stdout);
 }
 fprintf(stderr,"today,%ld,%.4f,0,0,0\n",asked,base);for(int i=0;i<arms;i++)fprintf(stderr,"%s,%ld,%.4f,%ld,%ld,0\n",names[i],asked,arm[i].seconds+(arm[i].shares?base:0),arm[i].used,arm[i].places); // moves, seconds, playouts, places
}
int main(int argc,char **argv){
 assert(argc>=9);openPoints(argv[2],argv[3]);
 rivalOpen(getenv("SEARCH_RIVAL"));rivals=searching=1;wide=-1;setenv("PRICE",getenv("MINE_PRICE"),1);mineOpen(argv[2]);mineMiss(spread,bias);mineJudge(judge);
 readRule(argv[4]);useRule(&s.target,&told.target);openTotal(argv[5]);trained=1;
 if(!strcmp(argv[1],"known"))known(argv[6],atoi(argv[7]),atoi(argv[8]));else{assert(!strcmp(argv[1],"gate"));gateArms(argv[6],atoi(argv[7]),atoi(argv[8]),argc-9,argv+9);}
}
