/* Which length of playout finds what the search has wrong? (PLAN.md, "What lessons would teach what a deep search doesn't already see?", step 2)
     tenfar BANK LIST MODEL     built as src/tentime.c. LIST: board,landing a line. PART=i,n takes the lines of every n-th board, so many as differ.
   Each landing is played on GROUPS (8) x EACH (8) times by the network alone, the same pieces for a board's landings, until the end can be counted (as src/tenlost.c), and what a playout of 6, 12, 18 and 24 pieces would have said is noted on the way: those are its beginnings.
   The luck taken out is that of a held-back value: a board after the next piece counts for at most BOUND times the held-back value before it, so that a board the network calls a certain ten by mistake can't run away with it.
   Any function of the seven boards has no luck on average, so the bound takes nothing from being right. A playout that stops short ends in the held-back value too. BOUND=0: no bound.
   A line a landing and length (99: to the end): board,to_come,landing,length,seconds a playout, then each group's mean chance. */
#define main tentimeMain
#include "tentime.c"
#undef main
enum{Lengths=5};static const int stops[Lengths]={6,12,18,24,99};static float bound;static const double drop=.01,least=1e-6;
static double seconds(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static void playOn(Board b,int n,Pieces r,double*x,double*spent){
 int count=1,done=0,at=0;float known;Pieces toss={mix64(r.state+77)};double times=1,all=value(b,n)/TENPAY,held_=all,luck=0,end=0,from=seconds();
 for(;;n--,at++){
  if(done<Lengths&&at==stops[done]){x[done]+=times*held_-luck;spent[done++]+=seconds()-from;}
  if(b.finished||n<0)break;if(tenKnown(&b,n,&known)){end=times*known;break;}if(n<2)break;if(n<=8&&n>4&&10-b.tetrises<=3){countAfresh();double v=tally(&b,n);if(!over){end=times*v;break;}}
  int p=nextPiece(&r);static Board a[MAXC];Board go=b;float top=0;int m=0;double had=value(b,n)/TENPAY;if(had<drop*all/times){if(uniform(&toss)>=.1)break;times*=10;}if(had<least)count=0;
  double most=bound?bound*held_:INFINITY,mean=0,mine=0;
  if(count){for(int q=0;q<7;q++){int c=choices(&b,q,a),i=0;float u=0;for(int j=0;j<c;j++){float v=value(a[j],n-1);if(v>u)u=v,i=j;}double f=fmin(u/TENPAY,most);mean+=f/7;if(q==p){top=u;mine=f;m=c;if(c)go=a[i];}}luck+=times*(mine-mean);}
  else{m=choices(&b,p,a);int i=0;for(int j=0;j<m;j++){float v=value(a[j],n-1);if(v>top)top=v,i=j;}if(m)go=a[i];mine=fmin(top/TENPAY,most);}
  if(!m||top<=0)break;b=go;held_=mine;}
 double t=seconds()-from;for(;done<Lengths;done++){x[done]+=end-luck;spent[done]+=t;}}
int main(int argc,char**argv){
 assert(argc==4);bound=getenv("BOUND")?atof(getenv("BOUND")):0;char*mine[3]={0,0,argv[3]};setup(3,mine);tenSetup();searchSetup();tenDepth=10;countUpTo(17,20000);if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));
 int G=getenv("GROUPS")?atoi(getenv("GROUPS")):8,E=getenv("EACH")?atoi(getenv("EACH")):8,part=0,parts=1,was=-1,row=-1,k,j;if(getenv("PART"))sscanf(getenv("PART"),"%d,%d",&part,&parts);
 FILE*f=fopen(argv[1],"rb"),*g=fopen(argv[2],"r");assert(f&&g);Taken t;
 while(fscanf(g,"%d,%d",&k,&j)==2){if(k!=was)was=k,row++;if(row%parts!=part)continue;assert(!fseek(f,k*(long)sizeof t,SEEK_SET)&&fread(&t,sizeof t,1,f)==1);Board a[MAXC];int m=choices(&t.b,t.p,a);assert(j<m);
  double x[64][Lengths]={{0}},s[Lengths]={0};for(int u=0;u<G;u++)for(int r=0;r<E;r++)playOn(a[j],t.h-1,(Pieces){mix64(mix64(k+0xfa2ull)+u*1000+r)},x[u],s);
  for(int l=0;l<Lengths;l++){printf("%d,%d,%d,%d,%.4g",k,t.h,j,stops[l],s[l]/G/E);for(int u=0;u<G;u++)printf(",%.6g",x[u][l]/E);puts("");}fflush(stdout);}
 return 0;}
