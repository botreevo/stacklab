/* The kinder ending of the 100-piece game multiplies the chance of ten by 12.25 from every board with three or more pieces to come that can still make it,
   by 7 with two, and by 1 with one. Checked here on every board with one Tetris to make in the last three pieces (TEN_TABLE) and on every one with two or
   three. With more pieces to come the chance is a mean of best landings, so the factor carries back unchanged. Built as src/goals.c with KNOWNI=1. */
#define main goals_main
#include "../src/goals.c"
#undef main
// The chance by the rule in dealPruned: of the seven types, 3 that can't work go before the third-last piece is dealt, and all that can't before the second-last.
static double kinder(const Board *b,int n,int m,int *most){
 if(!m)return n==0;
 double sum=0;int works=0;
 for(int q=0;q<7;q++){if(n==1&&q)break;Board a[MAXC];int c=choices(b,q,a);double top=0;for(int j=0;j<c;j++){int d=a[j].linesCleared-b->linesCleared;if(d&&d!=4)continue;int t[4]={0};double v=n==1?d==4&&m==1:kinder(a+j,n-1,m-(d==4),t);if(v>top)top=v;}works+=top>0;sum+=top;}
 if(works>most[n])most[n]=works;
 if(n==1)return sum;
 if(n==2)return works?sum/works:0;
 assert(works<=4);return sum/4;
}
static long boards[4],wrong[4];static int most[4];
static void check(const Board *b,int n,int m,double plain){
 double k=kinder(b,n,m,most),f=n==3?12.25:n==2?7:1;boards[n]++;if(fabs(k-f*plain)>1e-5*f*plain+1e-12)wrong[n]++;
}
static Board make(const uint16_t *rows){Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(rows[y]>>(9-x)&1)flip(&b,y,x);return b;}
int main(void){
 initTables();tableSetup();long all=0;
 for(uint64_t i=0;i<=tenMask;i++)if(tenKeys[i]){int n=tenKeys[i]>>40;if(n>3)continue;uint16_t r[20]={0};for(int y=0;y<4;y++)r[19-y]=tenKeys[i]>>(10*y)&1023;Board b=make(r);check(&b,n,1,tenValues[i]);all++;}
 printf("one to make: %ld boards with 1 to 3 to come, wrong %ld %ld %ld; types that work, at most %d with 2 to come, %d with 3\n",all,wrong[1],wrong[2],wrong[3],most[2],most[3]);
 // two or three to make: every stack of wells for n I pieces, then for two wells every board one piece before it
 long two=0,before=0;
 for(int m=2;m<=3;m++){int wells=m==2?100:1000;for(int w=0;w<wells;w++){
  uint16_t r[20]={0};for(int g=0,v=w;g<m;g++,v/=10)for(int y=0;y<4;y++)r[19-4*g-y]=1023^(1<<(v%10));
  Board b=make(r);double p=toTen(&b,m,m);if(p>0){check(&b,m,m,p);two++;}
  if(m==2)for(int c0=0;c0<80;c0++)for(int c1=c0+1;c1<80;c1++)for(int c2=c1+1;c2<80;c2++)if(c2-c0<=40)for(int c3=c2+1;c3<80&&c3-c0<=40;c3++){ // any four cells that could be one piece
   int c[4]={c0,c1,c2,c3},ok=1,x0=9,x1=0,near=0;for(int i=0;i<4&&ok;i++){int y=12+c[i]/10,x=c[i]%10;ok=r[y]>>(9-x)&1;if(x<x0)x0=x;if(x>x1)x1=x;}
   if(!ok||x1-x0>3)continue;for(int i=0;i<4;i++)for(int j=i+1;j<4;j++)near+=(abs(c[i]/10-c[j]/10)+abs(c[i]%10-c[j]%10))==1;if(near<3)continue;
   uint16_t s[20];memcpy(s,r,sizeof s);for(int i=0;i<4;i++)s[12+c[i]/10]^=1<<(9-c[i]%10);
   Board e=make(s);double q=toTen(&e,3,2);if(q>0){check(&e,3,2,q);before++;}
  }}}
 printf("two or three to make: %ld boards of wells, %ld a piece before (some twice); wrong in all %ld %ld %ld; types that work, at most %d with 2 to come, %d with 3\n",two,before,wrong[1],wrong[2],wrong[3],most[2],most[3]);
 assert(!wrong[1]&&!wrong[2]&&!wrong[3]&&most[2]==1&&most[3]<=4);puts("ok");
}
