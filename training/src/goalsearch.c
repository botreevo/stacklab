/* The player for n or more Tetrises (src/goals.c) with a deeper search.
   goalsearch MODEL GOAL FIRST GAMES DEPTH GAP WIDTH INNER    built as goals.c with KNOWNI=1.
   A landing's value is the chance of the goal after it. One piece further, it's the mean over the next piece of the best reply's, and so on to DEPTH
   pieces. Landings are looked at again only if they're close: the logarithm of their odds is within GAP of the best one's, and at most WIDTH of them.
   The root goes a piece deeper at a time, and drops what has fallen behind. Inside, INNER is the most replies looked into. DEPTH=0: no search.
   A game ends once its goal is made or can't be. A line a game: game,made,won,chance before the first piece,moves,network evaluations. */
#define main goals_main
#include "goals.c"
#undef main
static double gap;static int inner;static long asked;
static float lodds(float p){return p<=1e-12f?-28:p>=1-1e-7f?16:logf(p/(1-p));}
static int landings(const Board *b,int q,int n,int k,Board *a,float *u){
 int m=choices(b,q,a);for(int j=0;j<m;j++){float v[K];afterLanding(b,a+j,n,v);u[j]=v[k-1];}asked+=m;return m;
}
static float ahead(const Board *b,int n,int k,int depth){ // the chance of k more with n pieces to come, that many pieces further
 float p[K];if(b->finished)return 0;if(known(b,n,p)<k)return p[k-1];
 float sum=0;
 for(int q=0;q<7;q++){
  Board a[MAXC];float u[MAXC],top=0;int m=landings(b,q,n,k,a,u);for(int j=0;j<m;j++)if(u[j]>top)top=u[j];
  if(depth>1&&top>0&&top<1){
   float line=lodds(top)-gap,best=0;
   for(int c=0;c<inner&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]<=0||lodds(u[i])<line)break;
    int left=k-(a[i].tetrises>b->tetrises);float v=left?ahead(a+i,n-1,left,depth-1):1;u[i]=-1;if(v>best)best=v;}
   top=best;
  }
  sum+=top;
 }
 return sum/7;
}
int main(int argc,char **argv){
 assert(argc==9);int want=atoi(argv[2]),first=atoi(argv[3]),count=atoi(argv[4]),depth=atoi(argv[5]),width=atoi(argv[7]);gap=atof(argv[6]);inner=atoi(argv[8]);
 initTables();initBasis();tableSetup();model(argv[1]);build(&s.target,&slow);puts("game,made,won,says,moves,asked");
 for(int g=first;g<first+count;g++){
  Pieces r={mix64(g+0x7e4ull)};Board b={0};float p[K];chances(&b,CAP,p);float says=p[want-1];int moves=0;asked=0;
  for(int h=CAP;h>0&&!b.finished&&b.tetrises<want;h--){
   int k=want-b.tetrises;if(known(&b,h,p)<k&&!p[k-1])break;
   int q=nextPiece(&r);if(h==1)q=0;Board a[MAXC];float u[MAXC];int m=landings(&b,q,h,k,a,u),best=0,in[MAXC],n=0;moves++;if(!m){b.finished=1;break;}
   for(int j=0;j<m;j++)if(u[j]>u[best])best=j;
   if(u[best]>0&&u[best]<1){
    float line=lodds(u[best])-gap;char used[MAXC]={0};
    while(n<width){int i=-1;for(int j=0;j<m;j++)if(!used[j]&&(i<0||u[j]>u[i]))i=j;if(i<0||u[i]<=0||lodds(u[i])<line)break;used[i]=1;in[n++]=i;}
    for(int d=1;d<=depth&&d<h&&n>1;d++){
     for(int c=0;c<n;c++){int i=in[c],left=k-(a[i].tetrises>b.tetrises);u[i]=left?ahead(a+i,h-1,left,d):1;}
     best=in[0];for(int c=1;c<n;c++)if(u[in[c]]>u[best])best=in[c];
     line=lodds(u[best])-gap/(d+1);int kept=0;for(int c=0;c<n;c++)if(lodds(u[in[c]])>=line)in[kept++]=in[c];n=kept;
    }
   }
   b=a[best];
  }
  printf("%d,%d,%d,%.5g,%d,%ld\n",g,b.tetrises,b.tetrises>=want,says,moves,asked);
 }
}
