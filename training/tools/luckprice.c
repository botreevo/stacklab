/* The table for src/luckprice.h, from the worths met in play.
     luckprice DISCOUNT LEVEL=FILE,PIECES[,FROM,TO]... > table     FILE from src/luckmatch.c with WORTHS=1. The level 0 file is used with a push that goes to nothing
   For a level: V(left) = the average over the deals met of the most, over x, of  sum of p w - the fair average  + DISCOUNT x V(left + 1 - spent), all in units of a level's push. With DISCOUNT 1 play has no end. What the push is worth is V's slope
   gcc -std=gnu11 -O3 -march=native -ffast-math -Isrc tools/luckprice.c -lm */
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "luckprice.h"
enum{DEALS=1500,PRICES=36};
static const double grid[]={0,.05,.15,.3,.5,.75,1,1.4,1.9,2.6,3.6,5,7,10,14,20,30,45,70,110,200,400};enum{G=sizeof grid/sizeof*grid};
int main(int c,char**a){double d=atof(a[1]);printf("%d %d\n",c-2,G);for(int i=2;i<c;i++)printf("%g ",atof(a[i]));puts("");for(int i=0;i<G;i++)printf("%.4f ",sqrt(grid[i]));puts("");
 for(int f=2;f<c;f++){double level=atof(a[f]),sign=level<0?-1:1,L=level?fabs(level):.01,unit=.0425*.0425*L*L;char s[500];int N,from=0,to=1000;assert(sscanf(strchr(a[f],'=')+1,"%499[^,],%d,%d,%d",s,&N,&from,&to)>=2);if(to>N)to=N;FILE*q=fopen(s,"rb");assert(q);fseek(q,0,2);long games=ftell(q)/4/(2+9*N);rewind(q);float*g=malloc(4*(2+9*N));static double w[DEALS][7];int n=0;long total=games*(to-from),every=total/DEALS+1,at=0;
  for(long k=0;k<games;k++){assert(fread(g,4,2+9*N,q)==(size_t)(2+9*N));for(int i=from;i<to&&i<g[0];i++)if(at++%every==0&&n<DEALS){for(int p=0;p<7;p++)w[n][p]=sign*g[2+2*N+7*i+p];n++;}}fclose(q);
  // for each deal, what a price buys: more tricks for the push spent
  static float got[DEALS][PRICES],cost[DEALS][PRICES];for(int k=0;k<n;k++){double m=0;for(int p=0;p<7;p++)m+=w[k][p]/7;for(int j=0;j<PRICES;j++){double x[7],z=0,v=0,price=exp(log(.004)+j*log(400)/(PRICES-1)*1.3)*1/(.0425*L);cost[k][j]=tilt(w[k],price,x)/unit;for(int p=0;p<7;p++)z+=exp(x[p]);for(int p=0;p<7;p++)v+=exp(x[p])/z*w[k][p];got[k][j]=v-m;}}
  double V[G]={0},U[G],slope[G];for(int i=0;i<G;i++)V[i]=.3*L*.0425*sqrt(grid[i]);
  for(int t=0;t<6000;t++){double most=0;static float to[4097];for(int b=0,u=0;b<=4096;b++){double y=b*20./4095;while(u<G-2&&y*y>grid[u+1])u++;double r=fmin(1,(y-sqrt(grid[u]))/(sqrt(grid[u+1])-sqrt(grid[u])));to[b]=V[u]+r*(V[u+1]-V[u]);}
   for(int i=0;i<G;i++){float have=grid[i]+1;double sum=0;
     for(int k=0;k<n;k++){float top=-1e9;for(int j=0;j<PRICES;j++){float e=cost[k][j],v=got[k][j];if(e>have){v*=sqrtf(have/e);e=have;} // cut down to what there is
        float y=sqrtf(fmaxf(0,fminf(400,have-e)))*(4095/20.f);int b=y;float z=v+d*(to[b]+(y-b)*(to[b+1]-to[b]));if(z>top)top=z;}sum+=top;}
     U[i]=sum/n;}
   double base=d<1?0:U[0];for(int i=0;i<G;i++){double q=U[i]-base;most=fmax(most,fabs(q-V[i]));V[i]=q;}if(most<1e-6*L)break;}
  for(int i=0;i<G;i++){int l=i?i-1:0,h=i<G-1?i+1:i;slope[i]=(V[h]-V[l])/(grid[h]-grid[l])*d;if(!i)slope[i]=(V[1]-V[0])/(grid[1]-grid[0])*d;} // tricks for one level's push more
  for(int i=0;i<G;i++)printf("%.3f ",log(fmax(1e-9,slope[i]/(L*.0425))));puts("");fflush(stdout);
  fprintf(stderr,"%g: %d deals, V %.4f %.4f %.4f %.4f\n",level,n,V[0],V[6],V[12],V[G-1]);}}
