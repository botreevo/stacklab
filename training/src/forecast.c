/* A player's forecast of its own Tetrises to come (forecast.h), from its own races at even odds. No search.

   LAPSE in the environment is the chance of a slip to a near landing: slips.h.
   forecast gather MODEL SEED GAMES KEEP OUT > games     plays GAMES races and writes KEEP boards of each to OUT, with what
             followed. 45% are 340 pieces, 15% 100, the rest anywhere from 20 to 339. A line for each: length,tetrises,topped
             With FORECAST and LUCK_TABLE set, luck between -2.5 and 2.5 is dealt up to a piece picked at random and the boards are
             from there on, where the odds are even: lucky and unlucky boards, with an honest account of what follows them
   forecast fit MODEL SEED EPOCHS OUT BOARDS...          fits it by the chance it gives what happened. The last twentieth of each
             file's boards is held out, and the fit is judged on it, file by file */
#define main unusedMain
#include "zen.c"
#undef main
#include "forecast.h"
typedef struct {uint16_t rows[20];int16_t left;uint8_t come,topped;} Kept;
static Board fromKept(const Kept *k){Board b={0};for(int i=0;i<20;i++){b.rows[i]=k->rows[i];for(int j=0;j<10;j++)if(k->rows[i]>>j&1)b.cols[9-j]|=1u<<(19-i);}return b;}
static uint32_t scatter(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^x>>16;}
static void gatherGames(uint32_t seed,int games,int keep,const char *out){
 FILE *f=fopen(out,"wb");assert(f);const char *table=getenv("LUCK_TABLE");double lapse=getenv("LAPSE")?atof(getenv("LAPSE")):0;static Forecast fore;
 if(table){FILE *h=fopen(getenv("FORECAST"),"rb");assert(h&&fread(&fore,sizeof fore,1,h)==1);fclose(h);}
 for(int g=0;g<games;g++){
  Pieces rng={scatter(seed*1000003u+g)},dice={scatter(seed*1000003u+g)^0x9e3779b9u};double u=uniform(&dice);int length=u<.45?340:u<.6?100:20+(int)(uniform(&dice)*320);
  static Kept r[341];int n=0,made=0;Board b={0};
  int even=0;double w[Most+1];if(table){even=1+(int)(uniform(&dice)*(length-1));luckWeights(table,length,5*uniform(&dice)-2.5,w);}
  while(n<length&&!b.finished){
   Kept *k=r+n;memcpy(k->rows,b.rows,sizeof k->rows);k->left=length-n;k->come=made;n++;
   int q=nextPiece(&rng);
   if(n<=even){double x[7],all=0;for(int i=0;i<7;i++)all+=x[i]=luckWorth(&fore,b,i,length-n,made,w,lapse);double at=uniform(&dice)*all;for(q=0;q<6&&(at-=x[q])>=0;)q++;}
   Board a=move(b,q,length-n);if(lapse&&!a.finished&&uniform(&dice)<lapse){Board near[MAXC];int m=nearLandings(&b,q,&a,near);if(m)a=near[(int)(uniform(&dice)*m)];}
   b=a;if(!b.finished&&b.linesCleared==4)made++;b.score=b.linesCleared=b.tetrises=0;
  }
  printf("%d,%d,%d\n",length,made,b.finished);
  if(even){if(n<=even)continue;n-=even-1;memmove(r,r+even-1,n*sizeof *r);} // r[1] is the first board at even odds
  for(int i=1;i<=keep&&i<n;i++){int k=i+(int)(uniform(&dice)*(n-i));Kept t=r[k];r[k]=r[i];r[i]=t;t.come=made-t.come;t.topped=b.finished;assert(fwrite(&t,sizeof t,1,f)==1);} // never the empty board: it's the same every time
 }
 fclose(f);
}
static Forecast net,mom,var;
static void adam(Forecast *g,float rate){float *x=(float*)net.in,*d=(float*)g->in,*m=(float*)mom.in,*v=(float*)var.in;size_t n=(sizeof net.in+sizeof net.out)/4;for(size_t i=0;i<n;i++){m[i]=.9f*m[i]+.1f*d[i];v[i]=.999f*v[i]+.001f*d[i]*d[i];x[i]-=rate*m[i]/(sqrtf(v[i])+1e-6f);}}
int main(int argc,char **argv){
 assert(argc>=7);initTables();initBasis();readNet(argv[2],&s.target);build(&s.target,&slow);uint32_t seed=strtoul(argv[3],0,10);
 if(!strcmp(argv[1],"gather")){assert(argc==7);gatherGames(seed,atoi(argv[4]),atoi(argv[5]),argv[6]);return 0;}
 int epochs=atoi(argv[4]);long n=0,test=0;Kept *all=0,*held=0;long ends[256];assert(argc<256);
 for(int a=6;a<argc;a++){
  FILE *f=fopen(argv[a],"rb");assert(f&&!fseek(f,0,SEEK_END));long m=ftell(f)/sizeof(Kept),h=m/20;rewind(f);
  all=realloc(all,(n+m)*sizeof(Kept));assert(all&&fread(all+n,sizeof(Kept),m,f)==(size_t)m);fclose(f);
  held=realloc(held,(test+h)*sizeof(Kept));memcpy(held+test,all+n+m-h,h*sizeof(Kept));test+=h;n+=m-h;ends[a-6]=h;
 }
 fprintf(stderr,"%ld boards to fit, %ld held out\n",n,test);Pieces dice={scatter(seed)};
 {double sum[FIn]={0},square[FIn]={0};for(int i=0;i<20000;i++){Kept *k=all+(long)(uniform(&dice)*n);float x[FIn];forecastInputs(fromKept(k),k->left,x);for(int j=0;j<FIn;j++){sum[j]+=x[j];square[j]+=x[j]*x[j];}}
  for(int j=0;j<FIn;j++){double m=sum[j]/20000,v=square[j]/20000-m*m;net.mean[j]=m;net.scale[j]=v>1e-8?1/sqrt(v):0;}}
 for(int i=0;i<=FIn;i++)for(int j=0;j<FHid;j++)net.in[i][j]=i<FIn?.15*(uniform(&dice)-.5):0;
 for(int i=0;i<=FHid;i++)for(int j=0;j<=Most;j++)net.out[i][j]=i<FHid?.05*(uniform(&dice)-.5):0;
 static Forecast slowNet;enum {Batch=256};long steps=epochs*n/Batch;double loss=0;
 for(long t=0;t<steps;t++){
  static Forecast g;memset(&g,0,sizeof g);double at=(double)t/steps;float rate=.001f*(at<.6?1:.02+.98*(1-at)/.4);
  for(int i=0;i<Batch;i++){
   Kept *k=all+(long)(uniform(&dice)*n);ForecastCache c;Board b=fromKept(k);forecastBoard(&net,&b,k->left,&c);loss-=log(c.p[k->come]+1e-30);
   float d[Most+1],q[FHid]={0};for(int o=0;o<=Most;o++)d[o]=(c.p[o]-(o==k->come))/Batch;
   for(int j=0;j<FHid;j++){float e=0;for(int o=0;o<=Most;o++){e+=d[o]*net.out[j][o];g.out[j][o]+=c.h[j]*d[o];}q[j]=e*(c.h[j]>0?1:.05f);}
   for(int o=0;o<=Most;o++)g.out[FHid][o]+=d[o];
   for(int a=0;a<FIn;a++)for(int j=0;j<FHid;j++)g.in[a][j]+=c.x[a]*q[j];
   for(int j=0;j<FHid;j++)g.in[FIn][j]+=q[j];
  }
  adam(&g,rate);
  if(!t)slowNet=net;else{float *x=(float*)slowNet.in,*y=(float*)net.in;for(size_t i=0;i<(sizeof net.in+sizeof net.out)/4;i++)x[i]+=.002f*(y[i]-x[i]);}
  if((t+1)%2000==0){fprintf(stderr,"%ld of %ld: %.4f\n",t+1,steps,loss/2000/Batch);loss=0;}
 }
 memcpy(net.in,slowNet.in,sizeof net.in+sizeof net.out);FILE *f=fopen(argv[5],"wb");assert(f&&fwrite(&net,sizeof net,1,f)==1&&!fclose(f));
 long from=0;for(int a=6;a<argc;a++){long to=from+ends[a-6];double fit=0,mean=0,found=0;for(long i=from;i<to;i++){Kept *k=held+i;ForecastCache c;Board b=fromKept(k);forecastBoard(&net,&b,k->left,&c);fit-=log(c.p[k->come]+1e-30);for(int o=0;o<=Most;o++)mean+=o*c.p[o];found+=k->come;}
 fprintf(stderr,"held out of %s: log loss %.4f, Tetrises to come forecast %.4f, found %.4f\n",argv[a],fit/(to-from),mean/(to-from),found/(to-from));from=to;}
}
