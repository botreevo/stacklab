/* Luck's weights (src/forecast.h): at luck 0 every ending weighs 1; at any luck the average is 1, the reweighted races' rarity is
   centred on z with a spread of 1, and more Tetrises weigh more exactly when z is above 0. */
#define main unusedMain
#include "../src/zen.c"
#undef main
#include "../src/forecast.h"
int main(void){
 char path[]="/tmp/forecast-XXXXXX";int fd=mkstemp(path);assert(fd>=0);FILE *f=fdopen(fd,"w");double n[Most+1],all=0;
 for(int k=0;k<=Most;k++){n[k]=k%9==4?0:(double)(int)(1e5*exp(-.03*(k-20)*(k-20)))+(k?0:3000);if(n[k])fprintf(f,"340,%d,%.0f\n",k,n[k]);fprintf(f,"100,%d,7\n",k);n[k]+=.01;all+=n[k];}fclose(f);
 for(double z=-2.5;z<=2.5;z+=.5){
  double w[Most+1],mean=0,first=0,second=0,below=0;luckWeights(path,340,z,w);
  for(int k=0;k<=Most;k++){
   mean+=n[k]/all*w[k];if(z==0)assert(fabs(w[k]-1)<1e-6);if(k&&z)assert((w[k]>w[k-1])==(z>0));
   double a=k?under(below):-40,b=k<Most?under(below+n[k]/all):40;below+=n[k]/all; // u's first two moments over this ending
   for(int i=0;i<2000;i++){double l=fmax(a,-12),h=fmin(b,12),u=l+(h-l)*(i+.5)/2000,p=exp(-u*u/2+z*u-z*z/2)/sqrt(2*M_PI)*(h-l)/2000;first+=p*u;second+=p*u*u;}
  }
  assert(fabs(mean-1)<1e-6);assert(fabs(first-z)<1e-3&&fabs(sqrt(second-first*first)-1)<1e-3);
 }
 double place[Most+1],mean=0,below=0;luckPlaces(path,340,place);
 for(int k=0;k<=Most;k++){double a=k?under(below):-40,b=k<Most?under(below+n[k]/all):40,want=(exp(-a*a/2)-exp(-b*b/2))/sqrt(2*M_PI)/(n[k]/all);below+=n[k]/all;mean+=n[k]/all*place[k];assert(n[k]<1||fabs(place[k]-want)<1e-4);}
 assert(fabs(mean)<1e-6);
 remove(path);puts("luck's weights: average 1, centred on z with a spread of 1");
}
