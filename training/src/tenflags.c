/* What landings are really worth late in the game for a perfect ten, to check warnings and the chance shown on single boards.
     tenflags FIRST A_STAGE PLAYOUTS MODEL       a JSON line a position: board, left (the piece in hand included), tetrises, its chance, and piece with its landings: rows, tetrises, chance, se
   Positions from 7 to 20 left, A_STAGE of each, one a game, from games with some luck (odds by chance to the power .285) by a player that one move in seven takes any landing with 30% or more of the
   best one's value. Chances have the game's ending in (x 12.25). With one Tetris to make and 10 to come or fewer they are the table's; else means over playouts by the player itself, all landings on the same pieces,
   each counted with the table's chance once it has one. So those are what this player makes of the landing, not perfect play.
   STAGES=7,12: those pieces left only. LEAST=p keeps only positions where 200 other playouts give p or more. */
#define main exactMain
#include "tenexact.c"
#undef main
static double playout(Board b,int n,Pieces r){float v;while(!tenKnown(&b,n,&v)){Board a[MAXC];int m=choices(&b,nextPiece(&r),a),best=0;n--;float top=-1;for(int j=0;j<m;j++){float u=value(a[j],n);if(u>top){top=u;best=j;}}if(!m||top<=0)return 0;b=a[best];}return n>2?v:exact(&b,n);}
static int exactly; // EXACT=n: with n to come or fewer every way is counted, so those are perfect play's
static double truth(const Board*b,int n,int k,uint64_t seed,double*se){float v;*se=0;if(tenKnown(b,n,&v))return 12.25*v;if(n<=exactly){if(used>seenMask/2)memset(seen,0,(seenMask+1)*sizeof*seen),used=0;return 12.25*chanceOf(b,n);}double s=0,q=0;for(int i=0;i<k;i++){double x=12.25*playout(*b,n,(Pieces){mix64(seed+i)});s+=x;q+=x*x;}s/=k;*se=sqrt((q/k-s*s)/k);return s;}
static void show(const Board*b){printf("[");for(int y=0;y<20;y++)printf("%d%s",b->rows[y],y<19?",":"]");}
int main(int argc,char**argv){
 assert(argc==5);int first=atoi(argv[1]),many=atoi(argv[2]),k=atoi(argv[3]);setup(3,argv+2);tenSetup();double least=getenv("LEAST")?atof(getenv("LEAST")):0;int want[21]={0},left=0;if(getenv("EXACT")){exactly=atoi(getenv("EXACT"));seenMask=(1ull<<24)-1;seen=calloc(seenMask+1,sizeof*seen);}int from=getenv("STAGES")?atoi(getenv("STAGES")):7,to=getenv("STAGES")?atoi(strchr(getenv("STAGES"),',')+1):20;for(int i=from;i<=to;i++)want[i]=many,left+=many;
 for(int g=first;left;g++){
  Pieces r={mix64(g+0x7e4ull)};Board b={0};int stop=7+(int)(14*uniform(&r));if(!want[stop])continue;
  for(int h=RACE_H;h>0;h--){
   static Board a[7][MAXC];float u[7][MAXC];int m[7],best[7];float high=0,top[7];
   for(int q=0;q<7;q++){m[q]=choices(&b,q,a[q]);best[q]=-1;top[q]=0;for(int j=0;j<m[q];j++){u[q][j]=value(a[q][j],h-1);if(u[q][j]>top[q])top[q]=u[q][best[q]=j];}if(top[q]>high)high=top[q];}
   if(high<=0)break;
   double o[7],s=0;for(int q=0;q<7;q++)s+=o[q]=best[q]<0?0:pow(top[q]/high,.285);double z=uniform(&r)*s;int p=-1;for(int q=0;q<7;q++)if(p<0&&o[q]>0&&(z-=o[q])<0)p=q;if(p<0)break;
   if(h==stop){
    double se,t=least>0?truth(&b,h,200,g*100003ull+50001,&se):1;if(t<least)break;t=truth(&b,h,2*k,g*100003ull,&se);if(t<=0)break;
    printf("{\"board\":");show(&b);printf(",\"left\":%d,\"tetrises\":%d,\"chance\":%.5g,\"se\":%.2g,\"piece\":%d,\"landings\":[",h,b.tetrises,t,se,p);
    int c=0;for(int n=0;n<10;n++){int i=-1;for(int j=0;j<m[p];j++)if(u[p][j]>0&&(i<0||u[p][j]>u[p][i]))i=j;if(i<0)break;if(n>5&&u[p][i]<.02*top[p])break;Board x=a[p][i];u[p][i]=-1;t=truth(&x,h-1,k,g*100003ull+7,&se);printf("%s{\"rows\":",c++?",":"");show(&x);printf(",\"tetrises\":%d,\"chance\":%.5g,\"se\":%.2g}",x.tetrises,t,se);}
    puts("]}");fflush(stdout);want[stop]--;left--;break;}
   int go=best[p];if(uniform(&r)<1/7.){int seen=0;for(int j=0;j<m[p];j++)if(u[p][j]>=.3f*top[p]&&uniform(&r)*++seen<1)go=j;}
   b=a[p][go];if(b.finished)break;
  }
 }
}
