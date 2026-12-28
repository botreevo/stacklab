/* Which lesson is nearest the truth on the boards of the training games? PLAN.md, "Would a deeper lesson teach the perfect-ten network more?"
     tenlessons lessons MODEL FIRST GAMES > OUT     games by the training search (src/tensearch.h); from about one board in 12 a line: game, pieces to come, its 20 rows, then the chance each lesson gives it: no search, two pieces on (today's), three on,
       two on with .9 of the pruner's odds, two on with the 3 best replies looked at; each with a trace of .5, .8 and .95 along the game, cut as the training's updates cut it; then seconds a board for the five. ORDINARY=1 adds what ordinary training teaches, whose trace carries the network's own surprises, with the three traces
     tenlessons truth MODEL K < OUT     the first two fields, then for K games played on from there by MODEL and the same search, with fresh pieces: the network's value after 12 more pieces and the end of the game, both with the luck of the pieces out
   Built as tests/tensearch.sh builds, with -DTENLESSON=1. */
#define TENSEARCH 1
#include "zen.c"
enum{Kinds=5,Traces=3,Edge=N/Streams};
static const float traces[Traces]={.5f,.8f,.95f};
static double chanceOn(const Board*b,int n,float*of){double mean=0;for(int q=0;q<7;q++){Board a=move(*b,q,n-1);float v=a.finished?0:forecast(a,n-1,NULL)/TENPAY;if(of)of[q]=v;mean+=v/7.;}return mean;}
int main(int argc,char**argv){
 assert(argc>3);init(5);FILE*f=fopen(argv[2],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1);s.target=s.net;build(&s.net,&online);build(&s.target,&slow);tenSetup();seekSetup();seekAge=1;
 if(!strcmp(argv[1],"truth")){int K=atoi(argv[3]);static char line[4096];while(fgets(line,sizeof line,stdin)){int g,n,at,c;assert(sscanf(line,"%d,%d%n",&g,&n,&at)==2);Board b={0};int cells=0;
   for(int y=0;y<20;y++){int w;assert(sscanf(line+at,",%d%n",&w,&c)==1);at+=c;for(int t=0;t<10;t++)if(w>>t&1)flip(&b,y,9-t),cells++;}printf("%d,%d",g,n);
   for(int k=0;k<K;k++){Pieces r={mix64(mix64(g*1009ull+n)+k*77ull+0xabcdef)};Board x=b;double luck=0,mid=-1,v=-1;int h=n;
    for(;;h--){float known;x.horizon=h;if(x.finished){v=0;break;}if(tenKnown(&x,h,&known)){v=known;break;}if(h==n-12&&mid<0)mid=chanceOn(&x,h,0)-luck;float of[7];double mean=chanceOn(&x,h,of);int p=nextPiece(&r);luck+=of[p]-mean;x=seekMove(&x,p);x.score=x.linesCleared=x.tetrises=0;}
    v-=luck;if(mid==-1)mid=v;printf(",%.5g,%.5g",mid,v);}
   putchar('\n');}
  return 0;}
 SeekShape three=seekShape[0],wide=seekShape[0],more=seekShape[0];seekShapeOf(&three,".5,1,.5,1,1,.5,1",2);three.id=2;seekShapeOf(&wide,".9,1,.9,1",1);wide.id=3;seekShapeOf(&more,".5,3,.5,1",1);more.id=4;
 const SeekShape*on[Kinds]={0,seekShape,&three,&wide,&more};int deep[Kinds]={0,1,2,1,1};double secs[Kinds]={0};long boards=0;
 for(int g=atoi(argv[3]),e=g+atoi(argv[4]);g<e;g++){
  static double V[128],own[128],d[Kinds][128];static Board B[128];int len=0,first=CAP;Pieces r={mix64(g+0x7e4ull)};Board b={0};float known;
  for(int h=CAP;h>0&&!b.finished&&!tenKnown(&b,h,&known);h--,len++){b.horizon=h;B[len]=b;double t=now(),y=chanceOn(&b,h,0);secs[0]+=now()-t;V[len]=y;own[len]=fmax(1e-12,forecast(b,h,NULL)/TENPAY);boards++;
   float u=y>0?seekOn(&b,h,0,seekShape):0;for(int k=1;k<Kinds;k++){t=now();d[k][len]=0;if(u>seekLeast*TENPAY){float base=k==3?seekOn(&b,h,0,&wide):u,v=seekOn(&b,h,deep[k],on[k]);if(v>0&&base>0)d[k][len]=fmaxf(-1,fminf(1,logf(v/base)));}secs[k]+=now()-t;}
   if(y<=0){len++;break;}b=seekMove(&b,nextPiece(&r));b.score=b.linesCleared=b.tetrises=0;}
  Pieces pick={mix64(g*31ull+5)};
  for(int i=0;i<len;i++){int take=uniform(&pick)*12<1,reach=uniform(&pick)*Edge;if(!take||first-i<14||V[i]<1e-5)continue;
   printf("%d,%d",g,first-i);for(int y=0;y<20;y++){printf(",%d",B[i].rows[y]);}
   for(int k=0;k<Kinds;k++)for(int l=0;l<Traces;l++){int to=i+reach<len-1?i+reach:len-1;double carry=0;for(int j=to;j>=i;j--){double add=(k?d[k][j]:0)+(j<to&&V[j+1]>0&&V[j]>0?traces[l]*V[j+1]/V[j]*carry:0);carry=V[j]>0?add:0;}printf(",%.6g",V[i]*exp(carry));}
   if(getenv("ORDINARY"))for(int l=0;l<Traces;l++){int to=i+reach<len-1?i+reach:len-1;double add=0;for(int j=to;j>=i;j--)add=V[j]>0?(j<to&&V[j+1]>0?traces[l]*own[j+1]/V[j]*(log(V[j+1]/own[j+1])+add):0):0;printf(",%.6g",V[i]*exp(add));}
   putchar('\n');}
 }
 fprintf(stderr,"%ld boards; ms a board:",boards);for(int k=0;k<Kinds;k++)fprintf(stderr," %.3f",1e3*secs[k]/boards);fprintf(stderr,"; moves %.3f of them searched\n",(double)seekLooked/seekMoves);
}
