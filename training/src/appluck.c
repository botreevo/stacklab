/* Games by the TurboStack app's rules: 130 lines cleared, a stack over 15 rows, or a piece with nowhere to go. 40/100/300/1200 points.
   Luck deals each piece with odds in proportion to exp(pull x best points now and to come / SCALE), points by a judge that's the same for every player.
   appluck play JUDGE PLAYER SLIP PULL FIRST GAMES     a line for each game
   JUDGE, PLAYER: zen (zen.bin, 4,993 weights, up to 100 pieces ahead), roll (the same, always 100 ahead), dist5 or dist5b (its first or second value), nes (app/nes-value.weights, told the pieces left as app/README.md says), next (the same, always 100 ahead and never below 0)   env: DATA=directory with zen.bin (../models/38.bin) and dist5.weights (from the app's models)  SCALE=3700  SECOND=judge, a second opinion on the luck
   At a pull of 0 pieces are the app's own: floor(7 x the mulberry32 draw). Otherwise the same draw is cut up by the odds in the order IOJLSZT.
   game,points,tetrises,lines,pieces,end (0 lines, 1 stack, 2 no room),luck in points: each piece's worth less the even average, variance: the even odds' variance of that added up,
   least and most: the extreme odds,[second luck, second variance] */
/* gcc -std=gnu11 -O3 -march=native -ffast-math -w -Isrc src/appluck.c -lm -o appluck */
#include "board.h"
#include <assert.h>
enum{MAXLINES=130};
static int room; // 1: a match in a room, where there are always 130 lines to go
typedef struct{int zen,head;}Judge;
static float zw[4993],zt[512][32];
static void rd(const char*n,void*p,size_t k){char s[500];snprintf(s,500,"%s/%s",getenv("DATA")?getenv("DATA"):".",n);FILE*f=fopen(s,"rb");assert(f&&fread(p,1,k,f)==k);fclose(f);}
static float act(float x){return x>0?x:.05f*x;}
static void zenOpen(void){rd("zen.bin",zw,sizeof zw);for(int p=0;p<512;p++)for(int k=0;k<32;k++){float a=zw[288+k];for(int i=0;i<9;i++)if(p>>i&1)a+=zw[i*32+k];zt[p][k]=act(a);}}
static float zen(const Board*b,int n){
 float x[144]={0},h[32]={0};
 for(int y=0;y<20;y++){int a=y?2049|b->rows[y-1]<<1:2049,m=2049|b->rows[y]<<1,c=y<19?2049|b->rows[y+1]<<1:4095;float*t=x+y/5*32;
  for(int j=0;j<10;j++){const float*q=zt[(a>>j&7)|(m>>j&7)<<3|(c>>j&7)<<6];for(int k=0;k<32;k++)t[k]+=q[k];}}
 for(int i=0;i<128;i++)x[i]*=.1f;
 static float basis[101][16];static int made;if(!made){made=1;for(int q=0;q<=100;q++){for(int j=0;j<14;j++){double d=j-13*log1p(q)/log1p(100);basis[q][j]=exp(-.5*d*d);}basis[q][14]=q/100.f;basis[q][15]=1;}}
 memcpy(x+128,basis[n],64);
 for(int i=0;i<144;i++)for(int k=0;k<32;k++)h[k]+=x[i]*zw[320+i*32+k];
 float v=0;for(int k=0;k<32;k++)v+=act(h[k])*zw[4928+k];return 1000*v;}
// dist5: 4 by 3 windows to 16 numbers, whole rows of windows to 24, whole columns to 16, then 64 and 64 with a skip
static float cb[16],ck[4*3*16],rk[10*16][24],rb[24],lk[18*16][16],lb[16],d1[595][64],b1[64],d2[64][64],b2[64],ok[64][2],ob[2],ct[4096][16];
static float lr(float x){return x>0?x:.01f*x;}
static void distOpen(void){
 static unsigned char d[204850];rd("dist5.weights",d,sizeof d);struct{float*p;int n;}t[]={{ck,192},{cb,16},{rk[0],3840},{rb,24},{lk[0],4608},{lb,16},{d1[0],595*64},{b1,64},{d2[0],4096},{b2,64},{ok[0],128},{ob,2}};
 size_t at=12;for(int i=0;i<12;i++){uint32_t n,r,z=1,q;memcpy(&n,d+at,4);at+=4+n;memcpy(&r,d+at,4);at+=4;while(r--){memcpy(&q,d+at,4);at+=4;z*=q;}assert(z==(uint32_t)t[i].n);memcpy(t[i].p,d+at,4*z);at+=4*z;}assert(at==sizeof d);
 for(int p=0;p<4096;p++)for(int k=0;k<16;k++){float a=cb[k];for(int i=0;i<12;i++)if(p>>(11-i)&1)a+=ck[i*16+k];ct[p][k]=lr(a);}}
static float dist(const Board*b,int head){
 float R[18][24],C[10][16],h[64],g[64];for(int i=0;i<18;i++)memcpy(R[i],rb,96);for(int j=0;j<10;j++)memcpy(C[j],lb,64);
 int w[21];for(int i=0;i<20;i++)w[i]=2049|b->rows[i]<<1;w[20]=4095; // the leftmost column of windows is the highest bits
 for(int i=0;i<18;i++)for(int j=0;j<10;j++){int s=9-j;const float*a=ct[(w[i]>>s&7)<<9|(w[i+1]>>s&7)<<6|(w[i+2]>>s&7)<<3|(w[i+3]>>s&7)];
  for(int k=0;k<16;k++){float v=a[k];const float*q=rk[j*16+k],*u=lk[i*16+k];for(int m=0;m<24;m++)R[i][m]+=v*q[m];for(int m=0;m<16;m++)C[j][m]+=v*u[m];}}
 memcpy(h,b1,256);int at=0;
 for(int i=0;i<18;i++)for(int m=0;m<24;m++,at++){float v=lr(R[i][m]);for(int k=0;k<64;k++)h[k]+=v*d1[at][k];}
 for(int j=0;j<10;j++)for(int m=0;m<16;m++,at++){float v=lr(C[j][m]);for(int k=0;k<64;k++)h[k]+=v*d1[at][k];}
 int l=room?MAXLINES:MAXLINES-b->linesCleared;float e[3]={l/130.f,(l<10?l:10)/10.f,l<=4};for(int i=0;i<3;i++,at++)for(int k=0;k<64;k++)h[k]+=e[i]*d1[at][k];
 for(int k=0;k<64;k++)h[k]=lr(h[k]);memcpy(g,b2,256);for(int i=0;i<64;i++)for(int k=0;k<64;k++)g[k]+=h[i]*d2[i][k];
 float v=ob[head];for(int k=0;k<64;k++)v+=(lr(g[k])+h[k])*ok[k][head];return 1000*v;}
#include "nesvalue.h"
static float curve(float x){return 500*(x+sqrtf(x*x+.01f));} // thousands to points, never below 0
static int over(const Board*b){return b->finished||(!room&&b->linesCleared>=MAXLINES);}
static float worth(Judge j,const Board*b){ // points so far and to come
 if(j.zen==2)return b->finished?b->score:b->score+zen(b,100); // the app's own function as it is: the end of the game isn't seen
 if(j.zen==3)return b->finished?b->score:b->score+curve(nes(b,100));
 if(over(b))return b->score;
 if(!j.zen)return b->score+dist(b,j.head);
 int c=0;for(int i=0;i<20;i++)c+=__builtin_popcount(b->rows[i]);int n=(10*(MAXLINES-b->linesCleared)+84-c)/4;if(j.zen==4){n=room?340:n+0;n=n<1?1:n>340?340:n;return b->score+1000*nes(b,n);}return b->score+zen(b,n<1?1:n>100?100:n);}
typedef struct{int n;Board a[7][256];float best[7];int at[7];int count[7];}Look;
static void look(Judge j,const Board*b,Look*l){for(int p=0;p<7;p++){int n=l->count[p]=choices(b,p,l->a[p]);assert(n<=256);l->best[p]=b->score;for(int i=0;i<n;i++){float v=worth(j,&l->a[p][i]);if(!i||v>l->best[p])l->best[p]=v,l->at[p]=i;}}}
#include "slips.h"
static Judge judge(const char*s){Judge j={0};if(s[0]=='n'){static int open;if(!open)nesOpen(getenv("NES")?getenv("NES"):"app/nes-value.weights");open=1;}if(!strcmp(s,"zen"))j.zen=1;else if(!strcmp(s,"roll"))j.zen=2;else if(!strcmp(s,"next"))j.zen=3;else if(!strcmp(s,"nes"))j.zen=4;else if(!strcmp(s,"dist5b"))j.head=1;else assert(!strcmp(s,"dist5"));return j;}
#ifndef APPLUCK_PARTS
int main(int argc,char**argv){
 initTables();zenOpen();distOpen();
 if(argc==3&&!strcmp(argv[1],"values")){Board b={0};printf("empty: zen100 %.2f dist5 %.2f %.2f\n",zen(&b,100),dist(&b,0),dist(&b,1));return 0;}
 // boards PLAYER SLIP PULL FIRST GAMES EVERY: every so many pieces, lines left, rows, and each piece's worth by zen always 100 ahead, zen that sees the end, dist5
 if(argc==8&&!strcmp(argv[1],"boards")){Judge P=judge(argv[2]),R={2},Z={1},G={0};double slip=atof(argv[3]),pull=atof(argv[4]);int every=atoi(argv[7]);static Look l;
  for(int g=atoi(argv[5]),e=g+atoi(argv[6]);g<e;g++){Pieces r={(uint32_t)g},s={(uint32_t)g*2654435761u^0x51a95e11u};Board b={0};int n=0;
   while(!over(&b)){look(R,&b,&l);double p[7],sum=0,top=-1e30;for(int i=0;i<7;i++)if(l.best[i]>top)top=l.best[i];for(int i=0;i<7;i++)sum+=p[i]=exp(pull*(l.best[i]-top)/3700);
    if(every>0?(n+g)%every==0:MAXLINES-b.linesCleared<=-every){printf("%d %d %d ",g,n,MAXLINES-b.linesCleared);for(int i=0;i<20;i++)printf("%03x",b.rows[i]);for(int i=0;i<7;i++)printf(" %.3f",l.best[i]-b.score);
     Judge q[2]={Z,G};static Look m;for(int k=0;k<2;k++){look(q[k],&b,&m);for(int i=0;i<7;i++)printf(" %.3f",m.best[i]-b.score);}printf(" %d\n",b.score);}
    double c=uniform(&r)*sum;int k;for(k=0;k<6&&(c-=p[k])>=0;k++);n++;if(!l.count[k])break;int at=0;float v=-1e30;for(int i=0;i<l.count[k];i++){float q=worth(P,&l.a[k][i]);if(q>v)v=q,at=i;}Board a=l.a[k][at];
    if(slip>0&&uniform(&s)<slip){Board near[MAXC];int f=nearLandings(&b,k,&a,near);if(f)a=near[(int)(uniform(&s)*f)];}b=a;}}
  return 0;}
 assert(argc==8&&!strcmp(argv[1],"play"));Judge J=judge(argv[2]),P=judge(argv[3]),S={0};double slip=atof(argv[4]),pull=atof(argv[5]),scale=getenv("SCALE")?atof(getenv("SCALE")):3000;int first=atoi(argv[6]),games=atoi(argv[7]),two=!!getenv("SECOND");if(two)S=judge(getenv("SECOND"));
 int same=J.zen==P.zen&&J.head==P.head;static Look l,m;
 for(int g=first;g<first+games;g++){
  Pieces r={(uint32_t)g},s={(uint32_t)g*2654435761u^0x51a95e11u};Board b={0};double luck=0,var=0,luck2=0,var2=0,lo=1,hi=0;int n=0,end;
  for(;;){
   if(over(&b)){end=b.linesCleared<MAXLINES;break;}
   look(J,&b,&l);double p[7],sum=0,mean=0,top=-1e30;for(int i=0;i<7;i++){mean+=l.best[i]/7;if(l.best[i]>top)top=l.best[i];}
   for(int i=0;i<7;i++)sum+=p[i]=exp(pull*(l.best[i]-top)/scale);
   double u=uniform(&r);int k;if(pull==0)k=(int)floor(u*7);else{double c=u*sum;for(k=0;k<6&&(c-=p[k])>=0;k++);}
   for(int i=0;i<7;i++){double q=p[i]/sum;if(q<lo)lo=q;if(q>hi)hi=q;var+=(l.best[i]-mean)*(l.best[i]-mean)/7;}
   luck+=l.best[k]-mean;
   if(two){look(S,&b,&m);double a=0;for(int i=0;i<7;i++)a+=m.best[i]/7;for(int i=0;i<7;i++)var2+=(m.best[i]-a)*(m.best[i]-a)/7;luck2+=m.best[k]-a;}
   n++;if(!l.count[k]){end=2;break;}
   Board a;if(same)a=l.a[k][l.at[k]];else{int at=0;float v=-1e30;for(int i=0;i<l.count[k];i++){float q=worth(P,&l.a[k][i]);if(q>v)v=q,at=i;}a=l.a[k][at];}
   if(slip>0&&uniform(&s)<slip){Board near[MAXC];int f=nearLandings(&b,k,&a,near);if(f)a=near[(int)(uniform(&s)*f)];}
   b=a;}
  printf("%d,%d,%d,%d,%d,%d,%.1f,%.0f,%.5f,%.5f",g,b.score,b.tetrises,b.linesCleared,n,end,luck,var,lo,hi);if(two)printf(",%.1f,%.0f",luck2,var2);puts("");fflush(stdout);}
}
#endif
