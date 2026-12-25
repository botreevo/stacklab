// Luck as push in the TurboStack app's game: 130 lines, nes-value playing greedily, told the pieces left as app/README.md says.
// pushapp PULL SLIP FIRST GAMES     x = PULL x (worth less the average) / 3700, as app-luck/luck.js deals. SLIP: the share of landings that go one column or turn wrong (slips.h).   env: NES=app/nes-value.weights, EACH, DEALS, RULE, ALLOW (push.h; for 340 deals, PULL then gives the side and the usual strength). WORTH=tetrises: worth is Tetrises made and to come to the end of the game by app/record-value.weights (TETRIS), not points in the next 100 pieces, and x = PULL x (worth less the average)
// A line: game,points,Tetrises,lines,pieces,end (0 the end, 1 a stack, 2 no room),deals,then sums over them: mean square of x,ln(7p) of the piece dealt,what that could be expected to be,mean square of worth/3700 less its average
#define APPLUCK_PARTS
#include "appluck.c"
#include "push.h"
#include "tetrisvalue.h"
int main(int argc,char**argv){
 assert(argc==5);initTables();pushSetup();Judge J=judge("next"),P=judge("nes");double pull=atof(argv[1]);int whole=getenv("WORTH")&&!strcmp(getenv("WORTH"),"tetrises");if(whole)tetrisOpen(getenv("TETRIS")?getenv("TETRIS"):"app/record-value.weights");double slip=atof(argv[2]);int first=atoi(argv[3]),games=atoi(argv[4]);static Look l;
 for(int g=first;g<first+games;g++){
  Pieces r={(uint32_t)mix64(g+0x9d17ull)},s={(uint32_t)g*2654435761u^0x51a95e11u};Board b={0};int n=0,end=0;Push t={0};double hold=getenv("ALLOW")?atof(getenv("ALLOW")):0;Allowance purse;if(hold)purse=allowance(hold,pull,340);
  while(b.linesCleared<MAXLINES){
   look(J,&b,&l);double w[7],x[7],p[7];for(int i=0;i<7;i++)w[i]=(l.best[i]-b.score)/3700;
   if(whole)for(int i=0;i<7;i++){float t=b.tetrises;for(int j=0;j<l.count[i];j++){float v=tetrisesBy(&l.a[i][j],MAXLINES);if(!j||v>t)t=v;}w[i]=t;}
   double var=pushOdds(w,hold?copysign(allowed(&purse,w),pull):pull,x,p);
   double c=uniform(&r);int k=0;for(;k<6&&(c-=p[k])>=0;k++);
   pushCount(&t,x,p,var,k,0);n++;if(!l.count[k]){end=2;break;}
   int at=0;float best=-1e30;for(int i=0;i<l.count[k];i++){float v=worth(P,&l.a[k][i]);if(v>best)best=v,at=i;}
   Board a=l.a[k][at];if(slip>0&&uniform(&s)<slip){Board near[MAXC];int f=nearLandings(&b,k,&a,near);if(f)a=near[(int)(uniform(&s)*f)];}
   b=a;if(b.finished){end=1;break;}}
  printf("%d,%d,%d,%d,%d,%d,%d,%.6f,%.6f,%.6f,%.6f\n",g,b.score,b.tetrises,b.linesCleared,n,end,t.n,t.ms,t.got,t.due,t.var);}
}
