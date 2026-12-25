/* The 130-line game of src/pushapp.c, dealt by a trained dealer (dealer.h). nes-value plays greedily and isn't told.
     dealer play DEALER S FIRST GAMES            a line a game, as pushapp's: game,points,Tetrises,lines,pieces,end,deals,sums of the mean square of x,ln(7p) of the piece dealt,what that could be expected to be,0
     dealer games DEALER FIRST GAMES > records   for tools/dealertrain.py: each game at a strength of its own, asinh(s / .3) even from -SPAN to SPAN (4.4). DEALER - : today's rule, by points in the next 100 pieces, at MIMIC (6) times s
   env: NES=app/nes-value.weights, RULE, SLIP. Build: gcc -std=gnu11 -O3 -march=native -ffast-math -w -Isrc src/dealer.c -lm */
#define APPLUCK_PARTS
#include "appluck.c"
#include "push.h"
#include "dealer.h"
typedef struct{float s;int32_t game;int16_t turn;uint8_t dealt,last;uint8_t lines[8];int8_t gain[8];float p[7];_Float16 f[8][HIDDENS];}Deal; // lines[0], f[0]: the board; the others after each piece. Lines 0: the game is over
static void hidden(const Board*b,float*x){ // the 64 and 64 behind nes()'s answer
 int c=0;for(int i=0;i<20;i++)c+=__builtin_popcount(b->rows[i]);int n=(10*(MAXLINES-b->linesCleared)+84-c)/4;n=n<1?1:n>340?340:n;
 float h[64],g[64];int w[21];uint32_t q[12]={0xfffff};q[11]=0xfffff;for(int i=0;i<20;i++){w[i]=2049|b->rows[i]<<1;for(int r=b->rows[i];r;r&=r-1)q[10-__builtin_ctz(r)]|=1u<<i;}w[20]=4095;
 memcpy(h,nb1,256);for(int i=0;i<18;i++){const float*a=nesRow(i,w);for(int k=0;k<64;k++)h[k]+=a[k];}for(int j=0;j<10;j++){const float*a=nesCol(j,w,q+j);for(int k=0;k<64;k++)h[k]+=a[k];}
 for(int i=0;i<15;i++)for(int k=0;k<64;k++)h[k]+=nbasis[n][i]*nd1[592+i][k];
 for(int k=0;k<64;k++)h[k]=nl(h[k]);memcpy(g,nb2,256);for(int i=0;i<64;i++)for(int k=0;k<64;k++)g[k]+=h[i]*nd2[i][k];for(int k=0;k<64;k++){x[k]=h[k];x[64+k]=nl(g[k]);}}
int main(int argc,char**argv){
 int keep=!strcmp(argv[1],"games");assert(argc==(keep?5:6));initTables();pushSetup();Judge J=judge("next"),P=judge("nes");dealerOpen(argv[2]);int mimic=!strcmp(argv[2],"-"),first=atoi(argv[argc-2]),games=atoi(argv[argc-1]);
 double much=getenv("MIMIC")?atof(getenv("MIMIC")):6,span=getenv("SPAN")?atof(getenv("SPAN")):4.4,slip=getenv("SLIP")?atof(getenv("SLIP")):0;static Look l;static float x1[8][HIDDENS];
 for(int g=first;g<first+games;g++){
  Pieces r={(uint32_t)mix64(g+0x9d17ull)},z={(uint32_t)g*2654435761u^0x51a95e11u};Board b={0};int n=0,end=0;Push t={0};
  double s=keep?.3*sinh(span*(2*uniform(&z)-1)):atof(argv[3]);hidden(&b,x1[0]);
  while(b.linesCleared<MAXLINES){
   look(mimic?J:P,&b,&l);double w[7],x[7],p[7];Board a[7];Deal d={.s=s,.game=g,.turn=n};d.lines[0]=MAXLINES-b.linesCleared;
   if(mimic)for(int i=0;i<7;i++)w[i]=much*(l.best[i]-b.score)/3700;
   for(int i=0;i<7;i++){int at=l.at[i];if(mimic&&l.count[i]){float v=-1e30;for(int k=0;k<l.count[i];k++){float q=worth(P,&l.a[i][k]);if(q>v)v=q,at=k;}}
    int over=!l.count[i];if(!over){a[i]=l.a[i][at];over=a[i].finished||a[i].linesCleared>=MAXLINES;}
    d.gain[i+1]=l.count[i]?a[i].tetrises-b.tetrises:0;d.lines[i+1]=over?0:MAXLINES-a[i].linesCleared;memset(x1[i+1],0,sizeof x1[0]);if(!over)hidden(a+i,x1[i+1]);
    if(!mimic)w[i]=d.gain[i+1]+(over?0:dealerSays(x1[i+1],d.lines[i+1],s));}
   double ms=dealerOdds(w,s,x,p),c=uniform(&r);int k=0;for(;k<6&&(c-=p[k])>=0;k++);
   t.n++;t.ms+=ms;t.got+=log(7*p[k]);for(int i=0;i<7;i++)if(p[i]>0)t.due+=p[i]*log(7*p[i]);if(pushDeals){float f=ms;fwrite(&f,4,1,pushDeals);}
   Board next=b;if(l.count[k]){next=a[k];if(slip>0&&uniform(&z)<slip){Board near[MAXC];int f=nearLandings(&b,k,&next,near);if(f)next=near[(int)(uniform(&z)*f)];}}
   int stop=!l.count[k]?2:next.finished?1:0;
   if(keep){d.dealt=k;d.last=stop||next.linesCleared>=MAXLINES;for(int i=0;i<7;i++)d.p[i]=p[i];for(int i=0;i<8;i++)for(int j=0;j<HIDDENS;j++)d.f[i][j]=x1[i][j];fwrite(&d,sizeof d,1,stdout);}
   n++;if(stop){end=stop;b=next;break;}b=next;if(slip>0)hidden(&b,x1[0]);else memcpy(x1[0],x1[k+1],sizeof x1[0]);}
  if(!keep)printf("%d,%d,%d,%d,%d,%d,%d,%.6f,%.6f,%.6f,0\n",g,b.score,b.tetrises,b.linesCleared,n,end,t.n,t.ms,t.got,t.due);}
}
