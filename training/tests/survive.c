// The survival yardstick's features on boards small enough to count by hand, and by plain loops on many.
#define TEST
#include "../src/survive.c"
static void slow(const Board *b,double *f){
 for(int i=0;i<Features;i++)f[i]=0;
 #define full(i,j) ((j)<0||(j)>9||(i)>19?1:(i)<0?0:getCell(b,i,j))
 for(int i=0;i<20;i++){int any=0;
  for(int j=-1;j<10;j++)f[RowTurns]+=full(i,j)!=full(i,j+1);
  for(int j=0;j<10;j++){
   int over=0,on=0;for(int k=0;k<i;k++)over|=full(k,j);
   for(int k=i-1;k>=0&&full(k,j);k--)on++;
   if(!full(i,j)&&over){f[Holes]++;f[Depth]+=on;any=1;}
   for(int k=i;k>=0&&!full(k,j)&&full(k,j-1)&&full(k,j+1);k--)f[Wells]++;
  }
  f[HoleRows]+=any;
 }
 for(int j=0;j<10;j++)for(int i=0;i<=20;i++)f[ColTurns]+=full(i-1,j)!=full(i,j);
}
int main(void){
 initTables();Pieces rng={9};int seen=0;
 for(int t=0;t<2000;t++){
  Board b={0};int h=uniform(&rng)*15;double p=uniform(&rng);
  for(int i=20-h;i<20;i++)for(int j=0;j<10;j++)if(uniform(&rng)<p)flip(&b,i,j);
  double x[Features]={0},y[Features];features(&b,x);slow(&b,y);
  for(int i=RowTurns;i<Features;i++)assert(x[i]==y[i]);seen+=x[Holes]>0;
 }
 // A flat I on the floor finishing two rows' worth of nothing, then an upright I finishing four rows.
 Board b={0};for(int i=16;i<20;i++)for(int j=0;j<9;j++)flip(&b,i,j);
 int g[MAXC],r[MAXC],c[MAXC],height[10],n=placements(&b,0,g,r,c,height),four=0;
 const double landing[Features]={1},eroded[Features]={0,1};
 for(int k=0;k<n;k++){Board a=after(&b,g[k],r[k],c[k]);
  if(a.linesCleared==4){four++;assert(judge(&b,&a,g[k],r[k],eroded)==16&&judge(&b,&a,g[k],r[k],landing)==1.5);}}
 assert(four==1);printf("features match plain loops on 2,000 boards (%d with holes)\n",seen);
}
