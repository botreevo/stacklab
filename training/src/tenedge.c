/* What exact endings would add (PLAN.md, "how much further can exact endings go?").
   edge exact FILE N SHARE MOST BITS PART,PARTS MODEL    positions with N to come after the landing, from EDGE of tentime (src/tentime.c): each taken with chance claim / SHARE (at most 1), every landing's exact chance counted out in up to MOST boards.
     A line: number, game, n, Tetrises to make, how likely it was taken, landing played, landings, boards tried, finished, seconds, then the chances
   edge look FILE EXACT MODEL TOP WITHIN MASS KEEP FULL ...   the same positions by a search to the table's edge: the network's best TOP landings within WITHIN in the log, replies by the pruner alone (MASS of the odds, at most KEEP), full width from FULL to come.
     A line: number, best chance, played one's, this one's, boards, ms */
#define TENPLAY_MAIN
#include "tenplay.c"
typedef struct{int32_t game,n,piece,pick;float claim,luck;Board b;}Spot;
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static int toMake(const Board*b,int n){int c=4*n;for(int i=0;i<20;i++)c+=__builtin_popcount(b->rows[i]);return c/40;}
static int full;static long nodes;enum{MemoBits=20};static struct{uint64_t a,b;float v;}memo[1<<MemoBits];
static double edgeOn(const Board*b,int n){
 float v;if(tenKnown(b,n,&v))return v;int m=toMake(b,n);uint16_t r[12];for(int y=0;y<12;y++)r[y]=b->rows[19-y];if(m>3)return 0;
 if(n<=full)return low(r,n,m);
 {int e[12],by[12],at[12];for(int y=0;y<4*m;y++)e[y]=~r[y]&1023,by[y]=1<<y|(y?1<<(y-1):0)|(y<4*m-1?1<<(y+1):0),at[y]=y;if(!wells(e,by,at,m,4*m))return 0;}
 uint64_t a=(uint64_t)n<<60,c=0;for(int i=0;i<6;i++)a|=(uint64_t)r[i]<<10*i,c|=(uint64_t)r[i+6]<<10*i;
 uint64_t at=tenHash(a^tenHash(c+1))>>(64-MemoBits);if(memo[at].a==a&&memo[at].b==c)return memo[at].v;
 nodes++;Favour f;favours(b,n,&f);double s=0;for(int q=0;q<7;q++){Board l[MAXC];int k=candidates(b,q,&f,l);double top=0;for(int j=0;j<k;j++){double u=edgeOn(l+j,n-1);if(u>top)top=u;}s+=top;}
 memo[at].a=a;memo[at].b=c;memo[at].v=s/7;return s/7;}
int main(int argc,char**argv){
 int exactly=!strcmp(argv[1],"exact");char*mine_[3]={0,0,argv[exactly?8:4]};setup(3,mine_);tenSetup();searchSetup();tenDepth=10;FILE*g=fopen(argv[2],"rb");assert(g);Spot x;
 if(exactly){int n=atoi(argv[3]),part,parts;double per=atof(argv[4]);assert(sscanf(argv[7],"%d,%d",&part,&parts)==2);countUpTo(atoi(argv[6]),atol(argv[5]));
  for(int k=0,mine=0;fread(&x,sizeof x,1,g)==1;k++){if(x.n!=n)continue;double p=fmin(1,x.claim/per);if((mix64(k*31ull+0xed6e)>>11)*0x1p-53>=p||mine++%parts!=part)continue;
   static Board a[MAXC];int m=choices(&x.b,x.piece,a);double v[MAXC],t0=now(),unused=0;countAfresh();for(int j=0;j<m&&!over;j++)v[j]=a[j].finished||toMake(a+j,n)>3?-1*(!a[j].finished):tally(a+j,n);(void)unused;
   printf("%d,%d,%d,%d,%.6g,%d,%d,%lu,%d,%.3f",k,x.game,n,toMake(a+x.pick,n),p,x.pick,m,used,!over,now()-t0);if(!over)for(int j=0;j<m;j++)printf(",%.6g",v[j]);puts("");fflush(stdout);}
  return 0;}
 int top=atoi(argv[5]),keep=atoi(argv[8]);float within=atof(argv[6]),mass=atof(argv[7]);full=atoi(argv[9]);countUpTo(22,3000000);massReplies=mass;pruneReplies=keep;
 FILE*e=fopen(argv[3],"r");assert(e);static char line[20000];while(fgets(line,sizeof line,e)){char*s=strtok(line,",");static double w[4096];int c=0;for(;s;s=strtok(0,","))w[c++]=atof(s);if(!w[8])continue;int k=w[0],m=w[6];
  assert(!fseek(g,k*(long)sizeof x,SEEK_SET)&&fread(&x,sizeof x,1,g)==1);static Board a[MAXC];assert(choices(&x.b,x.piece,a)==m);
  double t0=now();float u[MAXC];int best=0;for(int j=0;j<m;j++){u[j]=value(a[j],x.n);if(u[j]>u[best])best=j;}float first=u[best];int pick=best;double high=-1;nodes=0;countAfresh();memset(memo,0,sizeof memo);double t1=now();
  for(int i=0;i<top&&i<m;i++){int j=0;for(int l=1;l<m;l++)if(u[l]>u[j])j=l;if(u[j]<=0||(i&&u[j]<first*expf(-within)))break;u[j]=-1;double v=edgeOn(a+j,x.n);if(v>high)high=v,pick=j;}
  double t2=now(),b=0;for(int j=0;j<m;j++)b=fmax(b,w[10+j]);printf("%d,%.6g,%.6g,%.6g,%.6g,%ld,%lu,%.3f,%.3f\n",k,b,w[10+x.pick],w[10+pick],high,nodes,used,1e3*(t2-t1),w[4]);}
}
