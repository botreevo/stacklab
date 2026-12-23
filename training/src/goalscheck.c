// goalscheck MODEL FIRST GAMES GOAL : where do the chances of src/goals.c come from, and where do they go wrong? Build as goals.c.
// Plays games for GOAL and, on every board, sets the network's chance for each goal against the mean over the seven pieces of the chance after the
// landing it would make for that goal. Along a game played for that goal, its first claim less what happens is the sum of those gaps, on average.
// A line for each goal asked about and each ten pieces to come: played for,asked,from,boards,claim,next,gap; then for GOAL itself: games,first claim,won
#define main goals_main
#include "goals.c"
#undef main
int main(int argc,char **argv){
 assert(argc==5);int first=atoi(argv[2]),count=atoi(argv[3]),want=atoi(argv[4]);initTables();initBasis();tableSetup();model(argv[1]);build(&s.target,&slow);
 static double sum[K+1][11][3];double said=0,won=0;
 for(int g=first;g<first+count;g++){
  Pieces r={mix64(g+0x7e4ull)};Board b={0};
  for(int h=CAP;h>0&&!b.finished&&b.tetrises<want;h--){
   int k=want-b.tetrises,piece=nextPiece(&r);if(KNOWNI&&h==1)piece=0;float p[K],y[K]={0};int most=chances(&b,h,p);if(h==CAP)said+=p[k-1];if(p[k-1]==0)break;
   Board go=b;go.finished=1;
   for(int q=0;q<7;q++){
    if(most==0&&q!=piece)continue;
    Board a[MAXC];float top[K]={0};int m=choices(&b,q,a),of=0;for(int c=0;c<m;c++){float u[K];afterLanding(&b,a+c,h,u);for(int j=0;j<K;j++)if(u[j]>top[j]){top[j]=u[j];if(j==k-1)of=c;}}
    for(int j=0;j<K;j++)y[j]+=top[j]/7;if(q==piece&&m)go=a[of];
   }
   for(int j=0;j<most;j++){int goal=b.tetrises+j+1;if(goal<=K){double *z=sum[goal][(h-1)/10];z[0]++;z[1]+=p[j];z[2]+=y[j];}}
   b=go;
  }
  won+=b.tetrises>=want;
 }
 for(int goal=1;goal<=K;goal++)for(int t=9;t>=0;t--)if(sum[goal][t][0])printf("%d,%d,%d,%.0f,%.5f,%.5f,%.6f\n",want,goal,t*10+10,sum[goal][t][0],sum[goal][t][1]/sum[goal][t][0],sum[goal][t][2]/sum[goal][t][0],(sum[goal][t][1]-sum[goal][t][2])/sum[goal][t][0]);
 printf("%d,all,%d,%.5f,%.5f\n",want,count,said/count,won/count);
}
