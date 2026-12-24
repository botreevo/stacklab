// The TurboStack app's whole game (130 lines, a stack over 15 rows ends it) played by the record network with its search, while the app's luck deals: how much luck is dealt?
// dealtbest PULL FIRST GAMES     env: tools/recordplayer.env. NES=app/nes-value.weights. Build as race.c, with the record's shape.
// Odds as in app-luck/README.md: in proportion to exp(PULL x worth / 3700), worth being the best landing's points now plus nes-value's forecast, told 100 pieces, kept above 0.
// A line: game,points,Tetrises,lines,pieces,end (0 lines, 1 stack, 2 no room),the sum of ln(7 x the odds of the piece dealt),what that could be expected to be (each deal's average over its own odds),luck in points: worths less their even average,and the sum of the deals' mean square of x (push.h; DEALS=file has each one)
#define main race_main
#include "race.c"
#undef main
#include "nesvalue.h"
#include "push.h"
static float curve(float x){return 500*(x+sqrtf(x*x+.01f));}
int main(int argc,char **argv){
 assert(argc==4);loadNetwork(getenv("RECORD_NET"));pruneSetup();adaptiveSetup();nesOpen(getenv("NES"));pushSetup();double pull=atof(argv[1]);int first=atoi(argv[2]),games=atoi(argv[3]);
 for(int g=first;g<first+games;g++){
  Pieces r={(uint32_t)mix64(g+0xd3a17ull)};Board b={0};int n=0,end=0;double got=0,due=0,luck=0,square=0;
  while(b.linesCleared<130){
   static Board a[7][MAXC];int m[7];double w[7],p[7],top=-1e30,sum=0,mean=0;
   for(int q=0;q<7;q++){m[q]=choices(&b,q,a[q]);w[q]=m[q]?-1e30:0;for(int j=0;j<m[q];j++){double u=a[q][j].score-b.score+(a[q][j].finished?0:curve(nes(a[q]+j,100)));if(u>w[q])w[q]=u;}mean+=w[q]/7;if(pull*w[q]>top)top=pull*w[q];}
   for(int q=0;q<7;q++)sum+=p[q]=exp((pull*w[q]-top)/3700);
   double c=uniform(&r)*sum;int k=0;for(;k<6&&(c-=p[k])>=0;k++);
   for(int q=0;q<7;q++){p[q]/=sum;if(p[q]>0)due+=p[q]*log(7*p[q]);}
   float ms=0;for(int q=0;q<7;q++)ms+=pull*pull*(w[q]-mean)*(w[q]-mean)/7/3700/3700;square+=ms;if(pushDeals)fwrite(&ms,4,1,pushDeals);
   got+=log(7*p[k]);luck+=w[k]-mean;n++;if(!m[k]){end=2;break;}
   int cells=0;for(int i=0;i<20;i++)cells+=__builtin_popcount(b.rows[i]);int left=(10*(130-b.linesCleared)+84-cells)/4;left=left<2?2:left>340?340:left; // the pieces that the lines to go take, as appluck.c counts them
   showGame(&b,left);b=adaptive(b,k,left);if(b.finished){end=1;break;}}
  printf("%d,%d,%d,%d,%d,%d,%.4f,%.4f,%.1f,%.6f\n",g,b.score,b.tetrises,b.linesCleared,n,end,got,due,luck,square);fflush(stdout);}
}
