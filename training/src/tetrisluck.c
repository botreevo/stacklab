/* Luck, forecasts and endless lives when only Tetrises count, by the TurboStack app's rules (a stack over 15 rows ends the game) and with the app's search:
   the LOOK best landings are judged again one piece ahead (3; 0 is no search). Networks are SPATIAL=1 WIDTH=16 CAP=340. The player is always told 340 pieces are left.
   tetrisluck live PLAYER JUDGE PULL SLIP PIECES SEED      plays PIECES pieces, a new game after each death; a line a finished life: pieces,tetrises,points; then the
                                                           unfinished one after "open", then what was dealt
   tetrisluck game PLAYER JUDGE PULL SLIP LENGTH FIRST GAMES     games of LENGTH pieces: seed,tetrises,points,pieces,topped,luck (each piece's worth less the even average)
   tetrisluck cast PLAYER JUDGE,JUDGE.. WEAK TEMPERATURE GOOD FIRST GAMES      WEAK careless pieces, then GOOD by the player, then what each judge says is to come in
                                                           25, 50, 100, 200 and 340 pieces, and what came in Tetrises and points: seed,height,(said for each judge),(tetrises),(points)
   tetrisluck deal PLAYER JUDGE JUDGE2 PIECES SEED         every tenth board: the worth of each of the seven pieces to both judges
   A judge is told 100 pieces are left and kept above zero as in app/README.md. Judges and players count Tetrises only, 1,200 each, but points for a name with "five".
   Pieces are dealt with odds exp(PULL x worth / SCALE), SCALE from the environment (3700). SLIP is the share of moves that go one column or turn astray. */
#define main eval_main
#include "eval.c"
#undef main
#include "slips.h"
static int payTetris[8],wide=3;static const int Far[5]={25,50,100,200,340};
static float gotten(int j,const Board *b){return payTetris[j]?1200*b->tetrises:b->score;}
static float raw(int j,Board b,int n){Cache c;b.horizon=n;return network(&b,j,&c);}
static float safe(int j,const Board *b,int n){if(b->finished)return 0;double x=raw(j,*b,n);return 500*(x+sqrt(x*x+.01));}
static float held(const Board *b){return gotten(0,b)+(b->finished?0:1000*raw(0,*b,340));}
static int pick(Board *a,int n){
 float v[MAXC],top=-INFINITY;int best=0;for(int i=0;i<n;i++){v[i]=held(a+i);if(v[i]>v[best])best=i;}
 if(!wide)return best;
 for(int k=0;k<wide&&k<n;k++){
  int j=0;for(int i=1;i<n;i++)if(v[i]>v[j])j=i;
  v[j]=-INFINITY;double sum=0;if(a[j].finished)sum=7*gotten(0,a+j);
  else for(int q=0;q<7;q++){Board c[MAXC];int m=choices(a+j,q,c);float u=m?-INFINITY:gotten(0,a+j);for(int i=0;i<m;i++){float w=held(c+i);if(w>u)u=w;}sum+=u;}
  if(sum/7>top){top=sum/7;best=j;}
 }
 return best;
}
static void worths(int j,const Board *b,double *w){for(int q=0;q<7;q++){Board c[MAXC];int m=choices(b,q,c);w[q]=0;for(int i=0;i<m;i++){double u=gotten(j,c+i)-gotten(j,b)+safe(j,c+i,100);if(!i||u>w[q])w[q]=u;}}}
static double scale=3700;
static int deal(Pieces *p,double pull,const double *w){
 if(pull==0)return nextPiece(p);
 double top=w[0],o[7],sum=0;for(int q=1;q<7;q++)if(pull>0?w[q]>top:w[q]<top)top=w[q];
 for(int q=0;q<7;q++)sum+=o[q]=exp(pull*(w[q]-top)/scale);
 double u=uniform(p)*sum;int q=0;while(q<6&&(u-=o[q])>=0)q++;return q;
}
static int careless(Board *a,int n,double temperature,Pieces *s){ // a landing with chance e^(-short of the best/temperature)
 float v[MAXC],top=-INFINITY;double o[MAXC],sum=0;for(int i=0;i<n;i++){v[i]=held(a+i);if(v[i]>top)top=v[i];}
 for(int i=0;i<n;i++)sum+=o[i]=exp((v[i]-(double)top)/temperature);
 double u=uniform(s)*sum;int k=0;while(k<n-1&&(u-=o[k])>=0)k++;return k;
}
static int drop(Board *b,int piece,double slip,Pieces *s){ // 0 if there is nowhere to go
 Board a[MAXC];int n=choices(b,piece,a);if(!n){b->finished=1;return 0;}
 int k=pick(a,n);Board to=a[k];if(slip>0&&uniform(s)<slip){Board near[MAXC];int f=nearLandings(b,piece,&to,near);if(f)to=near[(int)(uniform(s)*f)];}
 *b=to;return 1;
}
int main(int argc,char **argv){
 assert(argc>=7);char *names[10]={"","0",argv[2]};int count=3;
 for(char *s=strtok(strdup(argv[3]),",");s;s=strtok(0,","))names[count++]=s;
 int dealing=!strcmp(argv[1],"deal");if(dealing)names[count++]=argv[4];
 setup(count,names);for(int i=2;i<count;i++)payTetris[i-2]=!strstr(names[i],"five");
 if(getenv("LOOK"))wide=atoi(getenv("LOOK"));if(getenv("SCALE"))scale=atof(getenv("SCALE"));
 if(!strcmp(argv[1],"live")){
  double pull=atof(argv[4]),slip=atof(argv[5]);long most=atol(argv[6]);uint32_t seed=atoi(argv[7]);Pieces p={seed},s={seed^0x51a95e11u};Board b={0};long n=0;
  long of[7]={0},again=0,windows=0,sinceI=0,run=0,maxWait=0,maxRun=0,w0=0,r0=0;double waits=0,runs=0;int last=-1;
  for(long i=0;i<most;i++){double w[7];if(pull!=0)worths(1,&b,w);int q=deal(&p,pull,w);drop(&b,q,slip,&s);n++;
   of[q]++;again+=q==last;run=q==last?run+1:1;last=q;sinceI=q==0?0:sinceI+1;
   if(run>maxRun)maxRun=run;if(sinceI>maxWait)maxWait=sinceI;if(run>r0)r0=run;if(sinceI>w0)w0=sinceI;
   if(i%200==199){windows++;waits+=w0;runs+=r0;w0=r0=0;}if(b.finished){printf("%ld,%d,%d\n",n,b.tetrises,b.score);fflush(stdout);b=(Board){0};n=0;}}
  printf("open,%ld,%d,%d\n",n,b.tetrises,b.score);
  printf("dealt");for(int q=0;q<7;q++)printf(",%.4f",of[q]/(double)most);
  printf("\nrepeats,%.4f\nin 200 pieces: longest wait for a long bar %.1f, longest run of one piece %.2f\never: wait %ld, run %ld\n",again/(double)most,waits/(windows?windows:1),runs/(windows?windows:1),maxWait,maxRun);
 }else if(!strcmp(argv[1],"game")){
  double pull=atof(argv[4]),slip=atof(argv[5]);int length=atoi(argv[6]),first=atoi(argv[7]);
  for(int g=first;g<first+atoi(argv[8]);g++){Pieces p={(uint32_t)g},s={(uint32_t)g^0x51a95e11u};Board b={0};int n=0;double lucky=0;
   while(n<length&&!b.finished){double w[7],mean=0;worths(1,&b,w);for(int q=0;q<7;q++)mean+=w[q]/7;int q=deal(&p,pull,w);lucky+=w[q]-mean;drop(&b,q,slip,&s);n++;}
   printf("%d,%d,%d,%d,%d,%.1f\n",g,b.tetrises,b.score,n,b.finished,lucky);fflush(stdout);}
 }else if(!strcmp(argv[1],"cast")){
  int weak=atoi(argv[4]),good=atoi(argv[6]),first=atoi(argv[7]);double temperature=atof(argv[5]);
  for(int g=first;g<first+atoi(argv[8]);g++){Pieces p={(uint32_t)g},s={(uint32_t)g^0x51a95e11u};Board b={0};
   for(int i=0;i<weak&&!b.finished;i++){Board a[MAXC];int n=choices(&b,nextPiece(&p),a);if(!n)b.finished=1;else b=a[careless(a,n,temperature,&s)];}
   for(int i=0;i<good&&!b.finished;i++)drop(&b,nextPiece(&p),0,&s);
   if(b.finished)continue;
   int high=0;for(int y=19;y>=0;y--)if(b.rows[y])high=20-y;
   printf("%d,%d",g,high);for(int j=1;j<count-2;j++)for(int f=0;f<5;f++)printf(",%.1f",1000*raw(j,b,Far[f]));
   int t[5],q[5],t0=b.tetrises,q0=b.score;for(int i=1,f=0;f<5;i++){if(!b.finished)drop(&b,nextPiece(&p),0,&s);if(i==Far[f]){t[f]=b.tetrises-t0;q[f++]=b.score-q0;}}
   for(int f=0;f<5;f++)printf(",%d",t[f]);for(int f=0;f<5;f++)printf(",%d",q[f]);puts("");fflush(stdout);}
 }else if(dealing){
  long most=atol(argv[5]);Pieces p={(uint32_t)atoi(argv[6])},s={1};Board b={0};double slip=getenv("SLIP")?atof(getenv("SLIP")):0;
  for(long i=1;i<=most;i++){drop(&b,nextPiece(&p),slip,&s);if(b.finished)b=(Board){0};
   if(i%10==0){for(int j=1;j<3;j++){double w[7];worths(j,&b,w);for(int q=0;q<7;q++)printf(j==1&&!q?"%.1f":",%.1f",w[q]);}puts("");}}
 }else assert(0);
 return 0;
}
