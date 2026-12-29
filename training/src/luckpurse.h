/* Luck from a budget that grows with the game: each piece adds c = (.0425 x level)^2 of push, and a deal spends the mean of x^2 over the seven, never more than there is. For a game with no end, where a deal is worth
   the piece's worth and G(push left): what saved push is worth later, |level| x g(S / c, level), a small table made by tools/luckpurse.c. Straight lines between levels, and between saved amounts a smooth curve that never
   overshoots (Fritsch and Carlson), going on straight past the last. The level's sign says which way a deal leans.
   A deal, S the push there is with this piece's added: x = 0; 60 times, n from 0: p = odds by e^x, e = sum of p x worth, rate = G's slope at S less the mean square of x; x goes 4 / (8 + n) of the way to sign x 7 p (worth - e) / (2 rate), within -12
   and 12, less its average; x is scaled down if its mean square is over S. */
#pragma once
enum{PL=33,PS=32};
typedef struct{int nl,ns;double l[PL],s[PS],g[PL][PS],sd[PL];}Purse;
static void purseRead(Purse*t,const char*file){FILE*f=fopen(file,"r");assert(f&&fscanf(f,"%d%d",&t->nl,&t->ns)==2&&t->nl<=PL&&t->ns<=PS);for(int i=0;i<t->nl;i++)assert(fscanf(f,"%lf",t->l+i)==1);for(int i=0;i<t->ns;i++)assert(fscanf(f,"%lf",t->s+i)==1);for(int i=0;i<t->nl;i++)for(int j=0;j<t->ns;j++)assert(fscanf(f,"%lf",t->g[i]+j)==1),t->g[i][j]/=1e6;for(int i=0;i<t->nl;i++)if(fscanf(f,"%lf",t->sd+i)!=1)t->sd[i]=0;fclose(f);} // millionths
static void purseSlopes(const double*x,const double*y,int n,double*d){double w[PS],g[PS];for(int i=0;i<n-1;i++)w[i]=x[i+1]-x[i],g[i]=(y[i+1]-y[i])/w[i];d[0]=g[0];d[n-1]=g[n-2];for(int i=1;i<n-1;i++)d[i]=g[i-1]*g[i]<=0?0:3*(w[i-1]+w[i])/((2*w[i]+w[i-1])/g[i-1]+(w[i]+2*w[i-1])/g[i]);}
static double purseAt(const double*x,const double*y,const double*d,int n,double a,double*slope){
 if(a>=x[n-1]){*slope=d[n-1];return y[n-1]+d[n-1]*(a-x[n-1]);}
 int i=0;while(i<n-2&&a>x[i+1])i++;double w=x[i+1]-x[i],t=(a-x[i])/w,u=1-t;*slope=6*t*u*(y[i+1]-y[i])/w+u*(1-3*t)*d[i]+t*(3*t-2)*d[i+1];return u*u*(1+2*t)*y[i]+t*t*(3-2*t)*y[i+1]+w*t*u*(u*d[i]-t*d[i+1]);}
static void purseOdds(const double*x,double*p){double top=-1e300,s=0;for(int i=0;i<7;i++)top=fmax(top,x[i]);for(int i=0;i<7;i++)s+=p[i]=exp(x[i]-top);for(int i=0;i<7;i++)p[i]/=s;}
static void purseCurve(const Purse*t,double level,double*y,double*d){int a=0;while(a<t->nl-2&&level>t->l[a+1])a++;double f=fmax(0,fmin(1,(level-t->l[a])/(t->l[a+1]-t->l[a])));for(int j=0;j<t->ns;j++)y[j]=(1-f)*t->g[a][j]+f*t->g[a+1][j];purseSlopes(t->s,y,t->ns,d);}
static double purseSolve(const Purse*t,const double*y,const double*d,const double*w,double S,double level,double*x){ // gives x and returns its mean square
 double c=.0425*.0425*level*level,m=0,p[7],size=fabs(level),sign=level<0?-1:1;memset(x,0,7*sizeof*x);if(!(S>1e-15)||!level)return 0;
 for(int n=0;n<60;n++){double e=0,rate,mean=0,g=0,z[7],k=4./(8+n);purseOdds(x,p);for(int i=0;i<7;i++)e+=p[i]*w[i];purseAt(t->s,y,d,t->ns,(S-m)/c,&rate);rate=fmax(rate*size/c,1e-12);
  for(int i=0;i<7;i++)mean+=(z[i]=fmax(-12,fmin(12,sign*7*p[i]*(w[i]-e)/(2*rate))))/7;for(int i=0;i<7;i++)x[i]+=k*(z[i]-mean-x[i]),g+=x[i]*x[i]/7;if(g>S){double r=sqrt(S/g);for(int i=0;i<7;i++)x[i]*=r;g=S;}m=g;}
 return m;}
static double purseDeal(const Purse*t,const double*w,double S,double level,double*x){double y[PS],d[PS];purseCurve(t,level,y,d);return purseSolve(t,y,d,w,S,level,x);}
static double purseUsual(const Purse*t,double level){if(t->nl<2)return 0;int a=0;while(a<t->nl-2&&level>t->l[a+1])a++;double f=fmax(0,fmin(1,(level-t->l[a])/(t->l[a+1]-t->l[a]))),s=(1-f)*t->sd[a]+f*t->sd[a+1];return s*s;} // the usual mean square of a deal's worths less their average
static double pursePower(double a,double M,double sd,const double*w,double S,double level,double*x){ // the price is sd / 2 root(c) x (left / Mc)^-a, for trials
 double c=.0425*.0425*level*level,m=0,p[7],sign=level<0?-1:1;memset(x,0,7*sizeof*x);if(!(S>1e-15)||!level)return 0;
 for(int n=0;n<200;n++){double e=0,rate=sd/(2*sqrt(c))*pow(fmax(S-m,1e-6*S)/(M*c),-a),mean=0,g=0,z[7],k=4./(8+n);purseOdds(x,p);for(int i=0;i<7;i++)e+=p[i]*w[i];
  for(int i=0;i<7;i++)mean+=(z[i]=fmax(-12,fmin(12,sign*7*p[i]*(w[i]-e)/(2*rate))))/7;for(int i=0;i<7;i++)x[i]+=k*(z[i]-mean-x[i]),g+=x[i]*x[i]/7;if(g>S){double r=sqrt(S/g);for(int i=0;i<7;i++)x[i]*=r;g=S;}m=g;}
 return m;}
