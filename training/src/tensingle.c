/* The chance of a perfect ten from single boards for the player that searches, by playing on from each many times: tensingle MODEL PLAYOUTS LOOK < BOARDS, a line each: 20 rows from the top and the pieces to come.
   A line for each: the mean chance, the game's ending in (x 12.25), and its error. The search's settings are src/tenplay.c's: DEPTH, MARGIN, PRUNE, REPLIES, PRUNER_NET, TEN_TABLE, COUNT. To check the chance shown on single boards. */
#define TENPLAY_MAIN
#include "tenplay.c"
static double on(Board b,int n,Pieces r,int look){float v;
 while(!tenKnown(&b,n,&v)){if(n<=3)return exact(&b,n);
  Board a[MAXC];float u[MAXC];int m=choices(&b,nextPiece(&r),a),best=0;n--;for(int j=0;j<m;j++){u[j]=value(a[j],n);if(u[j]>u[best])best=j;}if(!m||u[best]<=0)return 0;if(seen){double x=counted(a,m,n,0);if(x>=0)return x;}
  float top=-1,least=u[best]*expf(-margin);int pick=best,close=0;for(int j=0;j<m;j++)close+=u[j]>=least;
  if(close>1)for(int k=0;k<look&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY||(k&&u[i]<least))break;u[i]=-INFINITY;float w=reply(a+i,n,replies>0);if(w>top){top=w;pick=i;}}
  b=a[pick];if(b.finished)return 0;}
 return n>2?v:exact(&b,n);}
int main(int argc,char**argv){
 assert(argc==4);char*f[]={0,0,argv[1]};setup(3,f);tenSetup();searchSetup();if(getenv("DEPTH"))tenDepth=atoi(getenv("DEPTH"));if(getenv("COUNT"))countUpTo(16,atoi(getenv("COUNT")));int k=atoi(argv[2]),look=atoi(argv[3]);
 for(uint64_t line=1;;line++){Board b={0};int left,cells=0;for(int y=0;y<20;y++){int r;if(scanf("%d",&r)!=1)return 0;for(int x=0;x<10;x++)if(r>>(9-x)&1)flip(&b,y,x),cells++;}assert(scanf("%d",&left)==1);b.tetrises=RACE_H/10-(cells+4*left)/40;
  double s=0,q=0;for(int i=0;i<k;i++){double x=12.25*on(b,left,(Pieces){mix64(line*1000003ull+i)},look);s+=x;q+=x*x;}s/=k;printf("%.6g %.3g\n",s,sqrt((q/k-s*s)/k));fflush(stdout);}
}
