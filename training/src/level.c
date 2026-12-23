/* The chance of each final count, 0 to 10 Tetrises, in a 100-piece game whose last piece is a known I, for a player described by one
   number t between 0 and 1: how often it slips, or its level. tools/level.py says what t means and does the rest.

   level games MODEL SEED GAMES OUT > games   GAMES of MODEL without search, with some of their boards and what followed. The last I goes
             where it clears most. Built in MODEL's shape. A line for each game: seed,game,slip,tetrises,pieces,topped
             SLIP=s slips on that share of moves, SLIP=any on a share drawn for each game, 0 to .5, SLIP=streaky on 2% or 30%, a coin toss a game
             MISTAKE=random lands anywhere, not next door (slips.h)
             KEEP=n boards a game at random places, or 0 for those with 100, 90, ... 10, 5, 3 and 2 to come, or -1 for all
   level fit MODEL SEED EPOCHS OUT BOARDS...    fits the forecast on MODEL's hidden layers. A board's `slip` is its t by then
   level judge MODEL NET BOARDS T OUT           11 floats a board, the chance of each final count at T, or at the board's own t if T < 0
   level table MODEL NET                        the same from an empty board, for t = 0, .005, ... 1
   level after MODEL NET BOARDS OUT             77 floats a board: the chance of each final count after each of the seven pieces, when the strong
                                                network plays it, slipping as often as the board's `game` / 65535 says, and NET judges the rest
   level deal MODEL SLIP T SEED GAMES WEIGHTS   GAMES of MODEL for each line of WEIGHTS after the first, dealt luck at level T. A line of WEIGHTS
             is 11 numbers, the weight of each final count; the first is each count's place, for measuring the luck dealt. Pieces are dealt in
             proportion to their average weight (or, with RULE=steady, to exp(the line's first number x the average place)) until three are left, then at even odds and the last an I. DEALER is this program as a
             library in the strong shape, DEALER_MODEL and DEALER_NET its two networks. A line for each game: line,game,tetrises,topped,
             luck,its variance at even odds summed over the deals,lowest odds,highest
   fit, judge and table are built in the shape of the strong network: SPATIAL=1. */
#define main unusedMain
#include "zen.c"
#undef main
#include "slips.h"
enum {Pieces100=100,Counts=11};
static int anyCount; // KINDS=1: the 11 outputs are kinds of player instead, and a board's `final` is its kind: tools/levelvary.py
typedef struct {uint16_t rows[20];uint8_t left,made,final,topped;float slip;uint32_t game;} Seen;
static uint32_t scatter(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^x>>16;}
static Board boardOf(const Seen *k){Board b={0};for(int i=0;i<20;i++){b.rows[i]=k->rows[i];for(int j=0;j<10;j++)if(k->rows[i]>>j&1)b.cols[9-j]|=1u<<(19-i);}return b;}
static Board lastI(Board b){Board a[MAXC];int n=choices(&b,0,a),best=0;if(!n){b.finished=1;return b;}for(int i=1;i<n;i++)if(a[i].linesCleared>a[best].linesCleared||(a[i].linesCleared==a[best].linesCleared&&a[best].finished&&!a[i].finished))best=i;return a[best];}
static void games(uint32_t seed,int count,const char *out){
 FILE *f=fopen(out,"wb");assert(f);const char *how=getenv("SLIP")?getenv("SLIP"):"0";int any=!strcmp(how,"any"),streaky=!strcmp(how,"streaky"),keep=getenv("KEEP")?atoi(getenv("KEEP")):0,far=getenv("MISTAKE")&&!strcmp(getenv("MISTAKE"),"random");
 for(int g=0;g<count;g++){
  Pieces rng={scatter(seed*1000003u+g)|1u},dice={scatter(seed*1000003u+g+0x5bd1e995u)|1u};double u=uniform(&dice),slip=any?(u<.1?0:.5*(u-.1)/.9*(u-.1)/.9):streaky?(u<.5?.02:.3):atof(how);
  static Seen r[Pieces100+1];int n=0,made=0;Board b={0};
  while(n<Pieces100&&!b.finished){
   Seen *k=r+n;memset(k,0,sizeof *k);memcpy(k->rows,b.rows,sizeof k->rows);k->left=Pieces100-n;k->made=made;k->slip=slip;k->game=g;n++;
   int left=Pieces100-n,q=left?nextPiece(&rng):0;Board a=left?move(b,q,left):lastI(b);
   if(slip&&!a.finished&&uniform(&dice)<slip){Board near[MAXC];int m=far?choices(&b,q,near):nearLandings(&b,q,&a,near);if(m)a=near[(int)(uniform(&dice)*m)];}
   b=a;if(!b.finished&&b.linesCleared==4)made++;b.score=b.linesCleared=b.tetrises=0;
  }
  printf("%u,%d,%.5f,%d,%d,%d\n",seed,g,slip,made,n,b.finished);
  for(int i=0;i<n;i++){r[i].final=made;r[i].topped=b.finished;}
  if(keep>0){for(int i=0;i<keep&&i<n;i++){int k=i+(int)(uniform(&dice)*(n-i));Seen t=r[k];r[k]=r[i];r[i]=t;assert(fwrite(&t,sizeof t,1,f)==1);}}
  else for(int i=0;i<n;i++){int l=r[i].left;if(keep<0||l%10==0||l==5||l==3||l==2)assert(fwrite(r+i,sizeof *r,1,f)==1);}
 }
 assert(!fclose(f));
}
#if SPATIAL
enum {Own=2*D+INPUTS+1,Bumps=8,In=Own+Bumps,Hidden=128};
typedef struct {float mean[Own],scale[Own],in[In+1][Hidden],out[Hidden+1][Counts];} Level;
static Level net,mom,var,grad;
static void ownInputs(Board b,int left,float *x){b.horizon=left;b.finished=0;Cache c;x[Own-1]=cached(&b,&s.target,&c);memcpy(x,c.h,sizeof c.h);memcpy(x+D,c.sum,sizeof c.sum);memcpy(x+2*D,basis[left],INPUTS*sizeof(float));}
static void bumps(float t,float *x){for(int i=0;i<Bumps;i++){float d=t*(Bumps-1)-i;x[i]=exp(-.5*d*d);}}
static int mostToCome(const Seen *k){if(anyCount)return Counts-1;int cells=0;for(int i=0;i<20;i++)cells+=__builtin_popcount(k->rows[i]);int m=(cells+4*k->left)/40;return m<Counts-1?m:Counts-1;}
static void run(const Level *f,const float *x,int most,float *h,float *p){ // x scaled; p over the Tetrises to come
 memcpy(h,f->in[In],Hidden*sizeof(float));mul(In,Hidden,1,x,(const float*)f->in,h);for(int j=0;j<Hidden;j++)h[j]=h[j]>0?h[j]:.05f*h[j];
 memcpy(p,f->out[Hidden],Counts*sizeof(float));mul(Hidden,Counts,1,h,(const float*)f->out,p);
 float top=-INFINITY,sum=0;for(int k=0;k<=most;k++)top=fmaxf(top,p[k]);for(int k=0;k<Counts;k++)sum+=p[k]=k<=most?expf(p[k]-top):0;for(int k=0;k<Counts;k++)p[k]/=sum;
}
static void adam(float rate){float *x=(float*)net.in,*d=(float*)grad.in,*m=(float*)mom.in,*v=(float*)var.in;size_t n=(sizeof net.in+sizeof net.out)/4;for(size_t i=0;i<n;i++){m[i]=.9f*m[i]+.1f*d[i];v[i]=.999f*v[i]+.001f*d[i]*d[i];x[i]-=rate*m[i]/(sqrtf(v[i])+1e-6f);}}
static long load(const char *path,Seen **all,long n){FILE *f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));long m=ftell(f)/sizeof(Seen);rewind(f);*all=realloc(*all,(n+m)*sizeof(Seen));assert(*all&&fread(*all+n,sizeof(Seen),m,f)==(size_t)m);fclose(f);return n+m;}
static void readLevel(const char *path){FILE *f=fopen(path,"rb");assert(f&&fread(&net,sizeof net,1,f)==1&&fgetc(f)==EOF);fclose(f);}
static void chances(const Seen *k,float t,float *final){ // of each final count
 float x[In],h[Hidden],p[Counts];ownInputs(boardOf(k),k->left,x);for(int i=0;i<Own;i++)x[i]=(x[i]-net.mean[i])*net.scale[i];bumps(t,x+Own);run(&net,x,mostToCome(k),h,p);
 memset(final,0,Counts*sizeof(float));for(int c=0;c<Counts;c++)final[c+k->made<Counts?c+k->made:Counts-1]+=p[c];
}
static void fit(uint32_t seed,double epochs,const char *out,int files,char **path){
 Seen *all=0;long n=0;for(int i=0;i<files;i++)n=load(path[i],&all,n);long test=n/20;Pieces dice={scatter(seed)|1u};
 for(long i=n-1;i>0;i--){long j=(long)(uniform(&dice)*(i+1));Seen t=all[i];all[i]=all[j];all[j]=t;} // boards of a game can be on both sides: tools/level.py scores other games
 float *x=malloc(n*Own*sizeof(float));assert(x);for(long i=0;i<n;i++)ownInputs(boardOf(all+i),all[i].left,x+i*Own);
 for(int j=0;j<Own;j++){double a=0,b=0;for(long i=0;i<n;i+=1+n/100000){a+=x[i*Own+j];b+=x[i*Own+j]*x[i*Own+j];}long m=(n+n/100000)/(1+n/100000);a/=m;b=b/m-a*a;net.mean[j]=a;net.scale[j]=b>1e-8?1/sqrt(b):0;}
 for(long i=0;i<n;i++)for(int j=0;j<Own;j++)x[i*Own+j]=(x[i*Own+j]-net.mean[j])*net.scale[j];
 for(int i=0;i<=In;i++)for(int j=0;j<Hidden;j++)net.in[i][j]=i<In?.15*(uniform(&dice)-.5):0;
 for(int i=0;i<=Hidden;i++)for(int j=0;j<Counts;j++)net.out[i][j]=i<Hidden?.05*(uniform(&dice)-.5):0;
 static Level slowNet;enum {Batch=256};long train=n-test,steps=epochs*train/Batch;double loss=0;
 for(long t=0;t<steps;t++){
  memset(&grad,0,sizeof grad);double at=(double)t/steps;float rate=.001f*(at<.5?1:.02+.98*(1-at)/.5);
  for(int i=0;i<Batch;i++){
   long k=(long)(uniform(&dice)*train);float y[In],h[Hidden],p[Counts],d[Counts],q[Hidden];memcpy(y,x+k*Own,Own*sizeof(float));bumps(all[k].slip,y+Own);
   int come=all[k].final-all[k].made,most=mostToCome(all+k);assert(come<=most);run(&net,y,most,h,p);loss-=log(p[come]+1e-30);
   for(int o=0;o<Counts;o++)d[o]=(p[o]-(o==come))/Batch;
   for(int j=0;j<Hidden;j++){float e=0;for(int o=0;o<Counts;o++){e+=d[o]*net.out[j][o];grad.out[j][o]+=h[j]*d[o];}q[j]=e*(h[j]>0?1:.05f);}
   for(int o=0;o<Counts;o++)grad.out[Hidden][o]+=d[o];
   for(int a=0;a<In;a++)for(int j=0;j<Hidden;j++)grad.in[a][j]+=y[a]*q[j];
   for(int j=0;j<Hidden;j++)grad.in[In][j]+=q[j];
  }
  adam(rate);
  if(!t)slowNet=net;else{float *a=(float*)slowNet.in,*b=(float*)net.in;for(size_t i=0;i<(sizeof net.in+sizeof net.out)/4;i++)a[i]+=.002f*(b[i]-a[i]);}
  if((t+1)%5000==0){fprintf(stderr,"%ld of %ld: %.4f\n",t+1,steps,loss/5000/Batch);loss=0;}
 }
 net=slowNet; 
 double held=0;for(long k=train;k<n;k++){float y[In],h[Hidden],p[Counts];memcpy(y,x+k*Own,Own*sizeof(float));bumps(all[k].slip,y+Own);run(&net,y,mostToCome(all+k),h,p);held-=log(p[all[k].final-all[k].made]+1e-30);}
 fprintf(stderr,"%ld boards, held-out log loss %.4f\n",n,held/test);FILE *f=fopen(out,"wb");assert(f&&fwrite(&net,sizeof net,1,f)==1&&!fclose(f));
}
enum {Outs=7*Counts};
static void landed(Board a,int left,int made,float t,float part,float *final){ // adds part x the chances from a board just landed on
 made+=!a.finished&&a.linesCleared==4;if(a.finished||!left){final[made]+=part;return;}
 Seen k={.left=left,.made=made};memcpy(k.rows,a.rows,sizeof k.rows);float p[Counts];chances(&k,t,p);for(int c=0;c<Counts;c++)final[c]+=part*p[c];
}
static void afterEach(const Seen *k,float *out){
 Board b=boardOf(k);double slip=k->game/65535.;memset(out,0,Outs*sizeof(float));
 for(int q=0;q<7;q++){
  float *f=out+q*Counts;Board a=k->left>1?move(b,q,k->left-1):q?b:lastI(b),near[MAXC];if(k->left==1&&q){f[k->made]=1;continue;} // the last is an I: the rest are never dealt
  int n=slip>.002&&!a.finished?nearLandings(&b,q,&a,near):0;landed(a,k->left-1,k->made,k->slip,n?1-slip:1,f);for(int i=0;i<n;i++)landed(near[i],k->left-1,k->made,k->slip,slip/n,f);
 }
}
#endif
// Dealing luck to MODEL, whatever its shape, needs the strong network beside it: `deal` is a library in the strong shape and a player here.
#include <dlfcn.h>
#if SPATIAL
__attribute__((visibility("default"))) void dealerOpen(const char *model,const char *path){initTables();initBasis();readNet(model,&s.target);build(&s.target,&slow);readLevel(path);}
__attribute__((visibility("default"))) void dealerAsk(const Seen *k,float *final){afterEach(k,final);}
#endif
static void dealGames(double slip,float t,uint32_t seed,int count,const char *places,int far){
 void *lib=dlopen(getenv("DEALER"),RTLD_NOW|RTLD_LOCAL);if(!lib){fprintf(stderr,"%s\n",dlerror());exit(1);}
 ((void(*)(const char*,const char*))dlsym(lib,"dealerOpen"))(getenv("DEALER_MODEL"),getenv("DEALER_NET"));void (*ask)(const Seen*,float*)=(void(*)(const Seen*,float*))dlsym(lib,"dealerAsk");
 int steady=getenv("RULE")&&!strcmp(getenv("RULE"),"steady");double w[Counts],u[Counts];FILE *f=fopen(places,"r");assert(f);for(int c=0;c<Counts;c++)assert(fscanf(f,"%lf",u+c)==1); // the first line: each count's place, for measuring luck
 for(int line=0;;line++){
  int got=0;for(int c=0;c<Counts;c++)got+=fscanf(f,"%lf",w+c)==1;if(got<Counts)break;
  for(int g=0;g<count;g++){
   Pieces rng={scatter(seed*1000003u+g+line*7919u)|1u},dice={scatter(seed*1000003u+g+line*7919u+0x5bd1e995u)|1u};Board b={0};int n=0,made=0;double luck=0,spread=0,low=1,high=0;
   while(n<Pieces100&&!b.finished){
    Seen k={0};memcpy(k.rows,b.rows,sizeof k.rows);k.left=Pieces100-n;k.made=made;k.slip=t;double odds[7],v[7],all=0,mean=0;for(int i=0;i<7;i++)odds[i]=1;
    if(k.left>3){float p[Counts*7];ask(&k,p);for(int i=0;i<7;i++){odds[i]=v[i]=0;for(int c=0;c<Counts;c++){odds[i]+=p[i*Counts+c]*w[c];v[i]+=p[i*Counts+c]*u[c];}mean+=v[i]/7;}if(steady)for(int i=0;i<7;i++)odds[i]=exp(w[0]*(v[i]-mean));}
    for(int i=0;i<7;i++)all+=odds[i];double at=uniform(&rng)*all;int q=0;while(q<6&&(at-=odds[q])>=0)q++;
    if(k.left>3){luck+=v[q]-mean;for(int i=0;i<7;i++){spread+=(v[i]-mean)*(v[i]-mean)/7;low=fmin(low,odds[i]/all);high=fmax(high,odds[i]/all);}}
    n++;int left=Pieces100-n;if(!left)q=0;Board a=left?move(b,q,left):lastI(b);
    if(slip&&!a.finished&&uniform(&dice)<slip){Board near[MAXC];int m=far?choices(&b,q,near):nearLandings(&b,q,&a,near);if(m)a=near[(int)(uniform(&dice)*m)];}
    b=a;if(!b.finished&&b.linesCleared==4)made++;b.score=b.linesCleared=b.tetrises=0;
   }
   printf("%d,%d,%d,%d,%.5f,%.5f,%.5f,%.5f\n",line,g,made,b.finished,luck,spread,low,high);
  }
 }
 fclose(f);
}
int main(int argc,char **argv){
 assert(argc>=4);anyCount=getenv("KINDS")!=0;initTables();initBasis();readNet(argv[2],&s.target);build(&s.target,&slow);
 if(!strcmp(argv[1],"games")){assert(argc==6);games(strtoul(argv[3],0,10),atoi(argv[4]),argv[5]);return 0;}
 if(!strcmp(argv[1],"deal")){assert(argc==8);dealGames(atof(argv[3]),atof(argv[4]),strtoul(argv[5],0,10),atoi(argv[6]),argv[7],getenv("MISTAKE")&&!strcmp(getenv("MISTAKE"),"random"));return 0;}
#if SPATIAL
 if(!strcmp(argv[1],"fit")){assert(argc>=7);fit(strtoul(argv[3],0,10),atof(argv[4]),argv[5],argc-6,argv+6);return 0;}
 if(!strcmp(argv[1],"after")){assert(argc==6);readLevel(argv[3]);Seen *all=0;long n=load(argv[4],&all,0);FILE *f=fopen(argv[5],"wb");float v[Outs];assert(f);for(long i=0;i<n;i++){afterEach(all+i,v);assert(fwrite(v,sizeof v,1,f)==1);}assert(!fclose(f));return 0;}
 readLevel(argv[3]);float p[Counts];
 if(!strcmp(argv[1],"table")){Seen k={.left=Pieces100};for(int i=0;i<=200;i++){chances(&k,i/200.f,p);for(int c=0;c<Counts;c++)printf("%.6g%c",p[c],c<Counts-1?',':'\n');}return 0;}
 assert(!strcmp(argv[1],"judge")&&argc==7);Seen *all=0;long n=load(argv[4],&all,0);float t=atof(argv[5]);FILE *f=fopen(argv[6],"wb");assert(f);
 for(long i=0;i<n;i++){chances(all+i,t<0?all[i].slip:t,p);assert(fwrite(p,sizeof p,1,f)==1);}assert(!fclose(f));
#endif
 return 0;
}
