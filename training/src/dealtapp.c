// How much luck TurboStack's dealer deals to the app's ordinary player: nes-value, greedy, told the pieces left as app/README.md says. The dealer is app-luck/README.md's: odds in proportion to exp(PULL x worth / 3700).
// dealtapp PULL LINES PIECES FIRST GAMES     a game ends at LINES lines (130) or after PIECES pieces (0: no limit; with one the player is told the pieces that are left), or when a stack passes 15 rows.   env: NES=app/nes-value.weights
// A line: game,points,Tetrises,lines,pieces,end (0 the end, 1 a stack, 2 no room),then sums over its pieces: ln(7p) of the piece dealt, the deal's average of it over its own odds, worth less the even average in points,
// the even odds' variance of worth in thousands of points squared, the second again over the first 100 pieces and over the pieces where it's under .05
#define APPLUCK_PARTS
#include "appluck.c"
int main(int argc,char**argv){
 assert(argc==6);initTables();Judge J=judge("next"),P=judge("nes");double pull=atof(argv[1]);int lines=atoi(argv[2]),pieces=atoi(argv[3]),first=atoi(argv[4]),games=atoi(argv[5]);static Look l;assert(lines==MAXLINES||pieces);
 for(int g=first;g<first+games;g++){
  Pieces r={(uint32_t)mix64(g+0x9d17ull)};Board b={0};int n=0,end=0;double got=0,due=0,luck=0,var=0,early=0,calm=0;
  while(b.linesCleared<lines&&(!pieces||n<pieces)){
   look(J,&b,&l);double p[7],top=-1e30,sum=0,mean=0,d=0;for(int i=0;i<7;i++){mean+=l.best[i]/7;top=fmax(top,pull*l.best[i]);}
   for(int i=0;i<7;i++)sum+=p[i]=exp((pull*l.best[i]-top)/3700);
   double c=uniform(&r)*sum;int k=0;for(;k<6&&(c-=p[k])>=0;k++);
   for(int i=0;i<7;i++){p[i]/=sum;if(p[i]>0)d+=p[i]*log(7*p[i]);var+=(l.best[i]-mean)*(l.best[i]-mean)/7e6;}
   got+=log(7*p[k]);due+=d;if(n<100)early+=d;if(d<.05)calm+=d;luck+=l.best[k]-mean;n++;if(!l.count[k]){end=2;break;}
   int at=0;float best=-1e30;for(int i=0;i<l.count[k];i++){Board*a=&l.a[k][i];float v=pieces?a->score+(a->finished||n==pieces?0:1000*nes(a,pieces-n)):worth(P,a);if(v>best)best=v,at=i;}
   b=l.a[k][at];if(b.finished){end=1;break;}}
  printf("%d,%d,%d,%d,%d,%d,%.5f,%.5f,%.1f,%.4f,%.5f,%.5f\n",g,b.score,b.tetrises,b.linesCleared,n,end,got,due,luck,var,early,calm);}
}
