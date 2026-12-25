/* The 130-line game dealt by pointpurse.h: the same push for each game.
     pointpurse play NET LEVEL FIRST GAMES        a line a game, as src/pushapp.c's, then the most push in one deal
     pointpurse games NET FIRST GAMES > records   for src/pointpursetrain.c: the player lands where nes-value told 100 pieces would, each game at a level of its own from -22 to 22, more of them near 0, or evenly with FLAT=1
   The purse starts with 100 deals' worth of P^2, P = .0425 x level, and is paid P^2 after each deal while over 100 are to come, of 340 planned. It looks as far as is to come, 100 at most.
   env: NES, SLIP, DEALS. Build: gcc -std=gnu11 -O3 -march=native -ffast-math -fopenmp-simd -w -Isrc src/pointpurse.c -lm */
#define APPLUCK_PARTS
#include "appluck.c"
#include "push.h"
#include "dealer.h"
#include "pointpurse.h"
int main(int argc,char**argv){
 int keep=!strcmp(argv[1],"games");assert(argc==(keep?5:6));initTables();pushSetup();Judge P=judge("nes"),J=judge("next");static Purse net;assert(purseRead(&net,argv[2]));int first=atoi(argv[argc-2]),games=atoi(argv[argc-1]);
 double slip=getenv("SLIP")?atof(getenv("SLIP")):0;static Look l;static float f[8][64];
 for(int g=first;g<first+games;g++){
  Pieces r={(uint32_t)mix64(g+0x9d17ull)},z={(uint32_t)g*2654435761u^0x51a95e11u};Board b={0};int n=0,end=0;Push t={0};double u=2*uniform(&z)-1,level=keep?22*u*(getenv("FLAT")?1:sqrt(fabs(u))):atof(argv[3]),P2=.0425*level*.0425*level,most=0;float left=100*P2;dealerBefore(&b,f[0]);
  while(b.linesCleared<MAXLINES){
   look(J,&b,&l);PurseCurve c[7];float x[7],p[7];double X[7],Q[7];Board a[7];PurseDeal d={.s=level,.game=g};int to=340-n,ahead=to<1?1:to>100?100:to;
   for(int i=0;i<7;i++){int over=!l.count[i];c[i].on=0;c[i].now=0;if(!over){a[i]=l.a[i][l.at[i]];over=a[i].finished;d.gain[i]=a[i].score-b.score;c[i].now=d.gain[i]/1000.f;}d.over[i+1]=over;memset(f[i+1],0,256);if(!over){dealerBefore(a+i,f[i+1]);if(ahead>1)purseWorth(&net,f[i+1],cellsOf(a+i),ahead-1,c+i,0);}}
   float m=purseDeal(c,(level<0?-1:1)*sqrtf(left),x,p,30);left=fmaxf(0,left-m)+(to>100?P2:0);if(m>most)most=m;
   double q=uniform(&r);int k=0;for(;k<6&&(q-=p[k])>=0;k++);for(int i=0;i<7;i++)X[i]=x[i],Q[i]=p[i];pushCount(&t,X,Q,0,k,0);
   Board next=b;if(l.count[k]){next=a[k];if(!keep){float v=-1e30;for(int i=0;i<l.count[k];i++){float w=worth(P,&l.a[k][i]);if(w>v)v=w,next=l.a[k][i];}}if(slip>0&&uniform(&z)<slip){Board near[MAXC];int e=nearLandings(&b,k,&next,near);if(e)next=near[(int)(uniform(&z)*e)];}}
   int stop=!l.count[k]?2:next.finished?1:0;
   if(keep){d.dealt=k;d.last=stop||next.linesCleared>=MAXLINES;for(int i=0;i<7;i++)d.p[i]=p[i];for(int i=0;i<8;i++)for(int j=0;j<64;j++)d.f[i][j]=f[i][j];fwrite(&d,sizeof d,1,stdout);}
   n++;b=next;if(stop){end=stop;break;}if(slip>0||!keep)dealerBefore(&b,f[0]);else memcpy(f[0],f[k+1],256);}
  if(!keep)printf("%d,%d,%d,%d,%d,%d,%d,%.6f,%.6f,%.6f,%.6f\n",g,b.score,b.tetrises,b.linesCleared,n,end,t.n,t.ms,t.got,t.due,sqrt(most));}
}
