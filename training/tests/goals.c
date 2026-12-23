// What goals.c takes as known without a network, against every line of play from boards near the end, and its targets.
#define main goals_main
#include "../src/goals.c"
#undef main
static void brute(const Board *b,int n,double *p){ // best chance of k more, k = 1 to K, each for its own play
 memset(p,0,K*sizeof *p);if(b->finished||!n)return;
 int pieces=KNOWNI&&n==1?1:7;
 for(int q=0;q<pieces;q++){
  Board a[MAXC];int m=choices(b,q,a);double top[K]={0};
  for(int j=0;j<m;j++){double r[K];brute(a+j,n-1,r);int t=a[j].tetrises-b->tetrises;for(int k=0;k<K;k++){double v=k<t?1:r[k-t];if(v>top[k])top[k]=v;}}
  for(int k=0;k<K;k++)p[k]+=top[k]/pieces;
 }
}
int main(void){
 initTables();initBasis();tableSetup();Pieces r={77};long whole=0,part=0,alive=0,tight=0,needed=0;
 for(int g=0;g<6000;g++){
  // Stacks of nearly full rows with a well, so that Tetrises are near, some with exactly the cells that are needed.
  Board b={0};int n=g%400==2||g%400==5?3:1+g%2*(g%3>0)+(g%4==0),rows=3+(int)(uniform(&r)*9),well=(int)(uniform(&r)*10);
  if(g%2){int m=1+(int)(uniform(&r)*(n<3?n:3)),cells=40*m-4*n;rows=4*m;for(int y=0;y<rows;y++)for(int x=0;x<10;x++)flip(&b,19-y,x);for(int c=0;c<rows*10-cells;){int x=n>1&&uniform(&r)<.35?(well+1+(int)(uniform(&r)*2))%10:well,y=(int)(uniform(&r)*rows);if(getCell(&b,19-y,x)){flip(&b,19-y,x);c++;}}}
  else for(int y=0;y<rows;y++)for(int x=0;x<10;x++)if(x!=well&&(y<rows-2||uniform(&r)<.8))flip(&b,19-y,x);
  int full=0;for(int y=0;y<20;y++)full|=b.rows[y]==1023;if(full)continue;
  float p[K];double e[K];int most=known(&b,n,p);brute(&b,n,e);
  for(int k=most;k<K;k++){assert(fabs(p[k]-e[k])<1e-6);part++;alive+=e[k]>0;}
  whole+=!most;
  int cells=0;for(int y=0;y<20;y++)cells+=__builtin_popcount(b.rows[y]);
  if((cells+4*n)%40==0){int m=(cells+4*n)/40;tight++;if(m<=K&&KNOWNI){float v=toTen(&b,n,m);assert(fabs(v-e[m-1])<1e-6);needed+=v>0;}}
 }
 printf("%ld outputs known without the network agree with every line of play, %ld of them above 0; %ld boards wholly known; %ld needed every cell, %ld of those alive\n",part,alive,whole,tight,needed);
 assert(alive>100&&(!KNOWNI||needed>50));
}
