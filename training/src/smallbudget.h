/* The best solve in a small table: every hunt has 98 x (.0425 x level)^2 of push, and each deal takes from it the x that makes most (level below 0: least) of the chance of a ten. For src/pushten.c (WORTH=budget, PACE=small) and tools/smallbudget.c, which makes the table.
   The table holds the log odds of a ten, ln(V / (1 - V)), by pieces to come h, b = root of the budget left, and z = ln of the chance after a piece, 12.25 x and at most 1. Straight lines between its h's; smooth curves that never overshoot (Fritsch and Carlson) between its b's and z's. With 4 pieces to come V is exact, no table: the chance is then a quarter, a half, three quarters or 1, and anything less is a network's guess at a board with no hope.
   A deal, B the budget left: x = 0; 50 times: b = root(B - mean square of x), V and its slope in b for each piece, p = odds by e^x; x goes half way (a quarter of the way in the last 20) to 7 p (V - sum of p V) / (2 rate) less its average, rate = sum of p x slope / 2b, and above level 0 also .00001 x (sum of p V)^2; x is scaled down if its mean square is over B. What it costs is its mean square. */
static double smallEps=1e-5; // above level 0 a unit of push always counts as worth at least this much of a ten, so that a hunt that's as good as won doesn't spend on next to nothing, and no small change of level changes a deal by much
enum{SH=97,SB=32,SZ=32};
typedef struct{int nh,nb,nz;double h[SH],b[SB],z[SZ],v[SH][SB][SZ];}Small;
static int smallRead(Small*t,const char*file){FILE*f=fopen(file,"r");if(!f)return 0;int ok=fscanf(f,"%d%d%d",&t->nh,&t->nb,&t->nz)==3&&t->nh<=SH&&t->nb<=SB&&t->nz<=SZ;for(int i=0;ok&&i<t->nh;i++)ok=fscanf(f,"%lf",t->h+i)==1;for(int i=0;ok&&i<t->nb;i++)ok=fscanf(f,"%lf",t->b+i)==1;for(int i=0;ok&&i<t->nz;i++)ok=fscanf(f,"%lf",t->z+i)==1;
 for(int i=0;ok&&i<t->nh;i++)for(int j=0;j<t->nb;j++)for(int k=0;k<t->nz;k++){ok=ok&&fscanf(f,"%lf",t->v[i][j]+k)==1;t->v[i][j][k]/=100;}fclose(f);return ok;} // hundredths
static void smallSlopes(const double*x,const double*y,int n,double*d){double w[SB],g[SB];for(int i=0;i<n-1;i++)w[i]=x[i+1]-x[i],g[i]=(y[i+1]-y[i])/w[i];d[0]=g[0];d[n-1]=g[n-2];for(int i=1;i<n-1;i++)d[i]=g[i-1]*g[i]<=0?0:3*(w[i-1]+w[i])/((2*w[i]+w[i-1])/g[i-1]+(w[i]+2*w[i-1])/g[i]);}
static double smallAt(const double*x,const double*y,const double*d,int n,double a,double*slope){a=fmax(x[0],fmin(x[n-1],a));int i=0;while(i<n-2&&a>x[i+1])i++;double w=x[i+1]-x[i],t=(a-x[i])/w,u=1-t;if(slope)*slope=6*t*u*(y[i+1]-y[i])/w+u*(1-3*t)*d[i]+t*(3*t-2)*d[i+1];return u*u*(1+2*t)*y[i]+t*t*(3-2*t)*y[i+1]+w*t*u*(u*d[i]-t*d[i+1]);}
typedef struct{int kind;double q,y[SB],d[SB];}SmallCurve; // kind 0: no hope, 1: the table, 2: exact, 3: sure
static void smallCurves(const Small*t,const double*q,int h,SmallCurve*c){
 for(int i=0;i<7;i++)c[i].q=q[i],c[i].kind=!(q[i]>(h==4?.2:0))?0:h==4?q[i]<.99?2:3:1;if(h==4)return;
 int a=0;while(a<t->nh-2&&h>t->h[a+1])a++;double f=fmax(0,fmin(1,(h-t->h[a])/(t->h[a+1]-t->h[a])));
 for(int j=0;j<t->nb;j++){double y[SZ],d[SZ];for(int k=0;k<t->nz;k++)y[k]=(1-f)*t->v[a][j][k]+f*t->v[a+1][j][k];smallSlopes(t->z,y,t->nz,d);for(int i=0;i<7;i++)if(c[i].kind)c[i].y[j]=smallAt(t->z,y,d,t->nz,log(q[i]),0);}
 for(int i=0;i<7;i++)if(c[i].kind)smallSlopes(t->b,c[i].y,t->nb,c[i].d);}
static double smallV(const Small*t,const SmallCurve*c,double b,int sign,double*slope){ // the chance of a ten with b left, and what more b adds
 double l,s;if(c->kind==0||c->kind==3){if(slope)*slope=0;return c->kind==3;}if(c->kind==2){double r=1/sqrt(c->q*(1-c->q));l=log(c->q/(1-c->q))+sign*b*r;s=sign*r;}else l=smallAt(t->b,c->y,c->d,t->nb,b,&s);
 double v=1/(1+exp(-l));if(slope)*slope=v/(1+exp(l))*s;return v;}
static void smallOdds(const double*x,double*p){double top=-1e9,s=0;for(int i=0;i<7;i++)top=fmax(top,x[i]);for(int i=0;i<7;i++)s+=p[i]=exp(x[i]-top);for(int i=0;i<7;i++)p[i]/=s;}
static double smallSolve(const Small*t,const SmallCurve*c,double B,int sign,double*x){ // gives x and returns its mean square
 double m=0,p[7],v[7];memset(x,0,7*sizeof*x);if(!(B>1e-12))return 0;
 for(int n=0;n<50;n++){double b=sqrt(fmax(B*1e-6,B-m)),e=0,rate=0,mean=0,g=0,z[7],k=n<30?.5:.25;smallOdds(x,p);for(int i=0;i<7;i++){double s;v[i]=smallV(t,c+i,b,sign,&s);e+=p[i]*v[i];rate+=p[i]*s/(2*b);}rate=sign*fmax(sign*rate,1e-30);if(sign>0)rate+=smallEps*e*e;
  for(int i=0;i<7;i++)mean+=(z[i]=fmax(-12,fmin(12,7*p[i]*(v[i]-e)/(2*rate))))/7;for(int i=0;i<7;i++)x[i]+=k*(z[i]-mean-x[i]),g+=x[i]*x[i]/7;if(g>B){double r=sqrt(B/g);for(int i=0;i<7;i++)x[i]*=r;g=B;}m=g;}
 return m;}
static double smallDeal(const Small*t,const double*q,int h,double B,int sign,double*x){SmallCurve c[7];smallCurves(t,q,h,c);return smallSolve(t,c,B,sign,x);}
