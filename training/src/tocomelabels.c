/* Boards of every sort, and what a player goes on to score in the 100 pieces after each: labels for the TurboStack app's forecaster.
     tocomelabels POLICY FIRST STARTS > file     POLICY: zen38, or the weights of tocome.c's network. DATA as in appluck.c
   The player lands each piece for the most points now and to come, and never tops out while another landing is there. Its points stop when it does.
   A start is a board of one of four kinds, played on for 100 + JOIN - 1 pieces, so its first JOIN boards all get a label. Less luck: each deal's worth by Zen #38 with the pieces left, less the average of the
   seven, is taken off. It averages 0 whatever the judge, so labels are right on average, but one can fall below 0.
   Out: Label, 56 bytes. kind 0 the player's own game, 1 a game with slips, 2 a slipping game's board with a stack of 10 or more, 3 junk */
#define APPLUCK_PARTS
#include "appluck.c"
#include "tocome.h"
enum{JOIN=20,H=100};
typedef struct{uint16_t rows[20];float label,plain;uint8_t kind,step,height,out;uint32_t start;}Label;_Static_assert(sizeof(Label)==56,"no holes");
static float clock_[101][32];static To net;static int learned;
static void hidden(const Board*b,float*h){ // #38's 32 sums, without the pieces left
 float x[128]={0};for(int y=0;y<20;y++){int a=y?2049|b->rows[y-1]<<1:2049,m=2049|b->rows[y]<<1,c=y<19?2049|b->rows[y+1]<<1:4095;float*t=x+y/5*32;
  for(int j=0;j<10;j++){const float*q=zt[(a>>j&7)|(m>>j&7)<<3|(c>>j&7)<<6];for(int k=0;k<32;k++)t[k]+=q[k];}}
 memset(h,0,128);for(int i=0;i<128;i++){float v=x[i]*.1f;for(int k=0;k<32;k++)h[k]+=v*zw[320+i*32+k];}}
static float at(const float*h,int n){if(n<=0)return 0;float v=0;for(int k=0;k<32;k++)v+=act(h[k]+clock_[n][k])*zw[4928+k];return v>0?1000*v:0;}
static int tall(const Board*b){for(int y=0;y<20;y++)if(b->rows[y])return 20-y;return 0;}
static float worthOf(const Board*a,const Board*b,const float*h){return a->score-b->score+(learned?toCome(&net,a):1000*({float v=0;for(int k=0;k<32;k++)v+=act(h[k]+clock_[100][k])*zw[4928+k];v;}));}
static int pick(const Board*b,const Board*a,int m,float (*h)[32]){int k=-1;float v=-1e30;for(int i=0;i<m;i++)if(!a[i].finished){if(!learned&&!h){float g[32];hidden(a+i,g);float q=worthOf(a+i,b,g);if(q>v)v=q,k=i;}else{float q=worthOf(a+i,b,h?h[i]:0);if(q>v)v=q,k=i;}}return k<0?0:k;}
static Board fresh(Board b){b.score=b.tetrises=b.linesCleared=b.finished=0;return b;}
static int step(Board*b,Pieces*r,double slip){Board a[MAXC];int m=choices(b,(int)(uniform(r)*7),a);if(!m)return 0;Board to=a[pick(b,a,m,0)];if(slip&&uniform(r)<slip)to=a[(int)(uniform(r)*m)];if(to.finished)return 0;*b=fresh(to);return 1;}
static Board begin(int kind,Pieces*r){
 Board b={0};if(kind==3){int top=1+(int)(uniform(r)*15);double full=.45+.5*uniform(r);for(int x=0;x<10;x++){int h=top-(int)(uniform(r)*uniform(r)*(top+1));for(int y=20-h;y<20;y++)if(y==20-h||uniform(r)<full)b.rows[y]|=512>>x;}
   for(int y=0;y<20;y++)if(b.rows[y]==1023)b.rows[y]&=~(1<<(int)(uniform(r)*10));for(int i=0;i<20-15;i++)b.rows[i]=0;return b;}
 for(;;){double slip=kind?kind==2?.1+.5*uniform(r):.02+.28*uniform(r):0;b=(Board){0};int n=10+(int)(uniform(r)*(kind==2?120:200)),alive=1;
  for(int i=0;i<n&&alive;i++){Board last=b;alive=step(&b,r,slip);if(alive&&kind==2&&tall(&b)>=10&&uniform(r)<.25)return b;if(!alive&&kind==1&&uniform(r)<.3)return last;}
  if(alive&&kind<2)return b;}}
int main(int argc,char**argv){
 assert(argc==4);initTables();zenOpen();{Board e={0};zen(&e,100);}
 for(int q=1;q<=100;q++){double x[16];for(int j=0;j<14;j++){double d=j-13*log1p(q)/log1p(100);x[j]=exp(-.5*d*d);}x[14]=q/100.;x[15]=1;for(int k=0;k<32;k++){double v=0;for(int j=0;j<16;j++)v+=x[j]*zw[320+(128+j)*32+k];clock_[q][k]=v;}}
 if(strcmp(argv[1],"zen38"))toOpen(&net,argv[1]),learned=1;
 int first=atoi(argv[2]),starts=atoi(argv[3]);static Board all[7][MAXC];static float h[7][MAXC][32];
 for(int s=first;s<first+starts;s++){
  Pieces r={(uint32_t)s*2654435761u^0x5ca1ab1eu};for(int i=0;i<4;i++)uniform(&r);double u=uniform(&r);int kind=u<.35?0:u<.6?1:u<.8?2:3;Board b=begin(kind,&r);
  Label out[JOIN];int alive=1,n=0;double got[JOIN]={0},luck[JOIN]={0};
  for(int t=0;t<H+JOIN-1&&alive;t++){
   if(t<JOIN){memcpy(out[t].rows,b.rows,40);out[t]=(Label){.kind=kind,.step=t,.height=tall(&b),.start=s};memcpy(out[t].rows,b.rows,40);n++;}
   int from=t-H+1<0?0:t-H+1,to=t<JOIN-1?t:JOIN-1,count[7];float g[7][JOIN];
   for(int p=0;p<7;p++){int m=count[p]=choices(&b,p,all[p]);for(int i=0;i<m;i++)if(!all[p][i].finished)hidden(&all[p][i],h[p][i]);
    for(int k=from;k<=to;k++){float v=0;for(int i=0;i<m;i++){float q=all[p][i].score-b.score+(all[p][i].finished?0:at(h[p][i],H-1-(t-k)));if(!i||q>v)v=q;}g[p][k]=v;}}
   int p=(int)(uniform(&r)*7);for(int k=from;k<=to;k++){float mean=0;for(int i=0;i<7;i++)mean+=g[i][k]/7;luck[k]+=g[p][k]-mean;}
   if(!count[p])break;int i=pick(&b,all[p],count[p],h[p]);int pts=all[p][i].score-b.score;for(int k=from;k<=to;k++)got[k]+=pts;
   alive=!all[p][i].finished;b=fresh(all[p][i]);}
  for(int k=0;k<n;k++){out[k].plain=got[k];out[k].label=got[k]-luck[k];out[k].out=!alive;}
  fwrite(out,sizeof*out,n,stdout);}
}
