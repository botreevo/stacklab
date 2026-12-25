/* The 130-line game of src/pushapp.c, dealt by dealer.h. nes-value plays greedily, isn't told, and never changes.
     dealer play DEALER S FIRST GAMES            a line a game, as pushapp's. DEALER - : today's worth
     dealer games DEALER FIRST GAMES > records   for tools/dealertrain.py: the player lands where the dealer thinks (nes-value told 100 pieces), each game at a strength of its own, asinh(s / 2) even from LOW (-2.7) to HIGH (4.5)
   env: NES=app/nes-value.weights, SLIP. Build: gcc -std=gnu11 -O3 -march=native -ffast-math -w -Isrc src/dealer.c -lm */
#define APPLUCK_PARTS
#include "appluck.c"
#include "push.h"
#include "dealer.h"
typedef struct{float s;int32_t game;uint8_t dealt,last,over[8];int16_t gain[7];float p[7];_Float16 f[8][64];}Deal; // f[0]: the board; the others after each piece. over: topped out, nothing more to come. last: the game's last deal
int main(int argc,char**argv){
 int keep=!strcmp(argv[1],"games");assert(argc==(keep?5:6));initTables();pushSetup();Judge P=judge("nes"),J=judge("next");dealerOpen(argv[2]);int first=atoi(argv[argc-2]),games=atoi(argv[argc-1]);
 double low=getenv("LOW")?atof(getenv("LOW")):-2.7,high=getenv("HIGH")?atof(getenv("HIGH")):4.5,slip=getenv("SLIP")?atof(getenv("SLIP")):0;static Look l;static float f[8][64];
 for(int g=first;g<first+games;g++){
  Pieces r={(uint32_t)mix64(g+0x9d17ull)},z={(uint32_t)g*2654435761u^0x51a95e11u};Board b={0};int n=0,end=0;Push t={0};
  double s=keep?2*sinh(low+(high-low)*uniform(&z)):atof(argv[3]);dealerBefore(&b,f[0]);
  while(b.linesCleared<MAXLINES){
   look(J,&b,&l);double w[7],x[7],p[7];Board a[7];Deal d={.s=s,.game=g};
   for(int i=0;i<7;i++){ // a piece's worth is of its best landing 100 pieces ahead without luck, as today
    int over=!l.count[i];w[i]=0;if(!over){a[i]=l.a[i][l.at[i]];over=a[i].finished;w[i]=a[i].score-b.score;}d.gain[i]=w[i];d.over[i+1]=over;memset(f[i+1],0,256);
    if(!over){dealerBefore(a+i,f[i+1]);w[i]+=dealerWorth(f[i+1],s);}w[i]/=3700;}
   double var=pushOdds(w,s,x,p),c=uniform(&r);int k=0;for(;k<6&&(c-=p[k])>=0;k++);pushCount(&t,x,p,var,k,0);
   Board next=b;if(l.count[k]){next=a[k];if(!keep){float v=-1e30;for(int i=0;i<l.count[k];i++){float q=worth(P,&l.a[k][i]);if(q>v)v=q,next=l.a[k][i];}}if(slip>0&&uniform(&z)<slip){Board near[MAXC];int m=nearLandings(&b,k,&next,near);if(m)next=near[(int)(uniform(&z)*m)];}}
   int stop=!l.count[k]?2:next.finished?1:0;
   if(keep){d.dealt=k;d.last=stop||next.linesCleared>=MAXLINES;for(int i=0;i<7;i++)d.p[i]=p[i];for(int i=0;i<8;i++)for(int j=0;j<64;j++)d.f[i][j]=f[i][j];fwrite(&d,sizeof d,1,stdout);}
   n++;b=next;if(stop){end=stop;break;}if(slip>0||!keep)dealerBefore(&b,f[0]);else memcpy(f[0],f[k+1],256);}
  if(!keep)printf("%d,%d,%d,%d,%d,%d,%d,%.6f,%.6f,%.6f,%.6f\n",g,b.score,b.tetrises,b.linesCleared,n,end,t.n,t.ms,t.got,t.due,t.var);}
}
