/* Luck from a budget where there's always more to come. Every deal adds a level's push, unit = (0.0425 x level)^2, to what's saved, and never spends more than is there.
   x_i = 7 p_i (w_i - m) / (2 price): the most of  sum of p w  for the push spent. w: what each piece's best landing is worth, in tricks; p: the odds, as e^x; m: the average worth by those odds
   price: what a little more push is worth, from a table by what will be left */
#include <math.h>
#include <stdio.h>
#include <assert.h>
static double tilt(const double*w,double price,double*x){ // the x for a price; back comes the mean square. From nothing, by steps that shrink
 for(int i=0;i<7;i++)x[i]=0;double e=0;for(int n=0;n<60;n++){double p[7],z=0,m=0,r=n<4?1:4./n;for(int i=0;i<7;i++)z+=p[i]=exp(x[i]);for(int i=0;i<7;i++)m+=(p[i]/=z)*w[i];double av=0;for(int i=0;i<7;i++){double a=7*p[i]*(w[i]-m)/(2*price);a=a>12?12:a<-12?-12:a;x[i]+=r*(a-x[i]);av+=x[i]/7;}for(int i=0;i<7;i++)x[i]-=av;}
 for(int i=0;i<7;i++)e+=x[i]*x[i]/7;return e;}
static void fitted(double*x,double e,double c){if(e>c){double k=sqrt(c/e);for(int i=0;i<7;i++)x[i]*=k;}}
static void tiltFor(const double*w,double c,double*x){double lo=log(1e-6),hi=log(1e4);for(int n=0;n<30;n++){double q=(lo+hi)/2;if(tilt(w,exp(q),x)>c)lo=q;else hi=q;}fitted(x,tilt(w,exp(hi),x),c);} // spends c
/* The table: at each level (rows, from the cruellest; row 0 is what both sides come to as the push goes to nothing, so there's no jump there) and each count of deals' worth of push left (columns), ln(price x level's push): the price in tricks for the push one level's deal adds as a root */
enum{TL=16,TS=24};typedef struct{int l,s;double level[TL],left[TS],v[TL][TS];}Prices;
static void pricesRead(Prices*t,const char*f){FILE*i=fopen(f,"r");assert(i&&fscanf(i,"%d%d",&t->l,&t->s)==2&&t->l<=TL&&t->s<=TS);for(int j=0;j<t->l;j++)assert(fscanf(i,"%lf",t->level+j)==1);for(int j=0;j<t->s;j++)assert(fscanf(i,"%lf",t->left+j)==1);for(int j=0;j<t->l;j++)for(int k=0;k<t->s;k++)assert(fscanf(i,"%lf",&t->v[j][k])==1);fclose(i);}
static double between(const double*k,int n,double x,int*i){*i=0;if(x<=k[0])return 0;if(x>=k[n-1]){*i=n-2;return 1;}while(x>k[*i+1])++*i;return (x-k[*i])/(k[*i+1]-k[*i]);}
static double priceAt(const Prices*t,double level,double left){int i=0,j;double a=t->l>1?between(t->level,t->l,level,&i):0,b=between(t->left,t->s,sqrt(left),&j),r[2];for(int k=0;k<2;k++){int q=i+k<t->l?i+k:i;r[k]=t->v[q][j]+b*(t->v[q][j+1]-t->v[q][j]);}return exp(r[0]+a*(r[1]-r[0]))/(.0425*fabs(level));}
static void deal(const Prices*t,const double*w,double level,double saved,double*x){double unit=.0425*.0425*level*level,lo=0,hi=saved;for(int n=0;n<24;n++){double c=(lo+hi)/2,e=tilt(w,priceAt(t,level,(saved-c)/unit),x);if(e>c)lo=c;else hi=c;}fitted(x,tilt(w,priceAt(t,level,(saved-hi)/unit),x),saved);}
