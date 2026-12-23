// skillplay MODEL WORTH SKILL GOAL FIRST GAMES : src/goals.c's network with each landing's odds in proportion to exp(SKILL x worth), to compare what worth
// could be: WORTH=0 the chance of the goal, 1 its logarithm, 2 the logarithm of its odds. The chances still assume best play afterwards. Build as goals.c.
// Prints worth,skill,goal,games,share that made it,mean Tetrises, then how often the best landing was played with 91-100, 81-90, ... 1-10 to come,
// then the games with at least 2, 3, ... 9 Tetrises. A game stops when its goal is made or can't be.
// With a seventh argument, on, it's played to the end: one more each time once the goal is made or can't be.
#define main goals_main
#include "goals.c"
#undef main
int main(int argc,char **argv){
 int form=atoi(argv[2]);double S=atof(argv[3]);int want=atoi(argv[4]),first=atoi(argv[5]),count=atoi(argv[6]),on=argc>7;initTables();initBasis();tableSetup();model(argv[1]);build(&s.target,&slow);
 int won=0,atleast[K+1]={0};double made=0;static double best[10],num[10];
 for(int g=first;g<first+count;g++){
  Pieces r={mix64(g+0x7e4ull)},u={mix64(g+0x9911ull)};Board b={0};
  for(int h=CAP;h>0&&!b.finished&&(on||b.tetrises<want);h--){
   int k=want>b.tetrises?want-b.tetrises:1,q=nextPiece(&r);if(h==1)q=0;Board a[MAXC];double z[MAXC],top=-1,sum=0;int m=choices(&b,q,a),pick=0,bi=0;if(!m)break;again:
   for(int j=0;j<m;j++){float v[K];afterLanding(&b,a+j,h,v);z[j]=v[k-1];if(z[j]>top)top=z[j],bi=j;}
   if(top<=0){if(!on)break;if(k>1){k=1;goto again;}b=a[(int)(uniform(&u)*m)];continue;}
   double w[MAXC];for(int j=0;j<m;j++)sum+=w[j]=form==2?(z[j]<=0?0:top>=1?z[j]>=1:pow(z[j]/top*(1-top)/(1-z[j]),S)):form?(z[j]>0?pow(z[j]/top,S):0):exp(S*(z[j]-top));
   double x=uniform(&u)*sum;for(pick=0;pick<m-1&&(x-=w[pick])>0;pick++);
   best[(h-1)/10]+=w[bi]/sum;num[(h-1)/10]++;b=a[pick];
  }
  for(int k=1;k<=b.tetrises;k++)atleast[k]++;won+=b.tetrises>=want;made+=b.tetrises;
 }
 printf("%d,%g,%d,%d,%.4f,%.3f",form,S,want,count,(double)won/count,made/count);for(int i=9;i>=0;i--)printf(",%.2f",num[i]?best[i]/num[i]:0);printf(" | at least 2..9:");for(int k=2;k<=9;k++)printf(" %d",atleast[k]);puts("");
}
