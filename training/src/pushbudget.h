/* Luck in a hunt from a budget of push, for src/pushten.c (WORTH=budget): 100 x (.0425 x level)^2 at the start, and a deal spends the mean of x^2 over the seven. V(chance, pieces to come, budget left) is a table kept by tools/budgetdeal.c (KEEP=file).
   PACE=solve    the x that makes most of  sum of odds x V(what's left after paying for x)
   PACE=price    the same by a short repeated step: x = 7 p (V - its average) / (2 x what a little more budget is worth)
   PACE=check    the exact one, and how much of V the short step would have lost, on stderr
   PACE=even     budget / deals left, x in the best direction
   PACE=spread   by V's spread squared against .35 of what later deals' should sum to */
enum{BB=32};static double budB[BB],budV[2][101][BB][49];static int budMode,budCheck;static double budSign=1; // -1: hurts, by the x that makes V smallest
static double budLost,budWorst,budUsed;static long budN;
static void budgetSetup(const char*file,const char*pace){budCheck=!strcmp(pace,"check");budMode=!strcmp(pace,"solve")?0:!strcmp(pace,"price")||budCheck?1:!strcmp(pace,"even")?2:3;FILE*f=fopen(file,"r");assert(f);for(int h=4;h<=100;h++)for(int k=0;k<2;k++)for(int j=0;j<BB;j++){int a,c;double b;assert(fscanf(f,"%d%d%lf",&a,&c,&b)==3&&a==h&&c==2*k);budB[j]=b;for(int u=0;u<49;u++){assert(fscanf(f,"%lf",budV[k][h][j]+u)==1);budV[k][h][j][u]=log(fmax(budV[k][h][j][u],1e-30));}}fclose(f);}
typedef struct{double v[BB],d[BB];}BudCurve;
static double budRead(const BudCurve*c,double b,double*slope){int j=0;while(j<BB-2&&b>budB[j+1])j++;double h=budB[j+1]-budB[j],t=(b-budB[j])/h,u=1-t;if(slope)*slope=6*t*u*(c->v[j+1]-c->v[j])/h+u*(1-3*t)*c->d[j]+t*(3*t-2)*c->d[j+1];return u*u*(1+2*t)*c->v[j]+t*t*(3-2*t)*c->v[j+1]+h*t*u*(u*c->d[j]-t*c->d[j+1]);}
static void budOdds(const double*x,double*p){double top=-1e9,s=0;for(int i=0;i<7;i++)top=fmax(top,x[i]);for(int i=0;i<7;i++)s+=p[i]=exp(x[i]-top);for(int i=0;i<7;i++)p[i]/=s;}
static double budDirect(const double*v,double m,double*x,double*p,int rounds){double r=sqrt(m),got=0;for(int n=0;n<rounds;n++){budOdds(x,p);double a=0,y[7],s=0,mean=0,t=0;for(int i=0;i<7;i++)a+=p[i]*v[i];for(int i=0;i<7;i++)y[i]=p[i]*(v[i]-a),s+=y[i]*y[i]/7;if(!(s>0)){memset(x,0,7*sizeof*x);break;}s=r/sqrt(s);for(int i=0;i<7;i++)mean+=(x[i]=n?.4*x[i]+.6*s*y[i]:s*y[i])/7;for(int i=0;i<7;i++)x[i]-=mean,t+=x[i]*x[i]/7;t=t>0?r/sqrt(t):0;for(int i=0;i<7;i++)x[i]*=t;}
 budOdds(x,p);for(int i=0;i<7;i++)got+=p[i]*v[i];return got;}
static double budTry(const BudCurve*c,double B,double f,double*x,int rounds){double v[7],p[7],m=B*f,b=sqrt(fmax(0,B-m)),a=0;for(int q=0;q<7;q++)a+=(v[q]=budRead(c+q,b,0))/7;if(!(m>0)){memset(x,0,7*sizeof*x);return a;}return budDirect(v,m,x,p,rounds);}
static double budgetDeal(const double*q,int h,double B,double*x){ // q the seven chances, 12.25 x and at most 1, h pieces to come with this one; B the budget left. Gives x, returns its mean square
 BudCurve c[7];double later=0,v[7],a=0,s2=0,p[7],b=sqrt(B);memset(x,0,7*sizeof*x);if(!(B>1e-12))return 0;
 for(int i=0;i<7;i++){if(!(q[i]>0)){memset(c+i,0,sizeof*c);v[i]=0;continue;}double u=fmax(0,fmin(47.9999,(log(q[i])+24)*2));int k=u;u-=k;for(int j=0;j<BB;j++)c[i].v[j]=budSign*exp(budV[0][h][j][k]*(1-u)+budV[0][h][j][k+1]*u);double g[BB],w[BB];for(int j=0;j<BB-1;j++)w[j]=budB[j+1]-budB[j],g[j]=(c[i].v[j+1]-c[i].v[j])/w[j];c[i].d[0]=g[0];c[i].d[BB-1]=g[BB-2];for(int j=1;j<BB-1;j++)c[i].d[j]=g[j-1]*g[j]<=0?0:3*(w[j-1]+w[j])/((2*w[j]+w[j-1])/g[j-1]+(w[j]+2*w[j-1])/g[j]);
  v[i]=budRead(c+i,b,0);if(budMode==3){int j=0;while(j<BB-2&&b>budB[j+1])j++;double t=(b-budB[j])/w[j];later+=((1-t)*exp(budV[1][h][j][k]*(1-u)+budV[1][h][j][k+1]*u)+t*exp(budV[1][h][j+1][k]*(1-u)+budV[1][h][j+1][k+1]*u))/7;}}
 for(int i=0;i<7;i++)a+=v[i]/7;for(int i=0;i<7;i++)s2+=(v[i]-a)*(v[i]-a)/7;if(!(s2>0))return 0;
 if(budMode>=2){double f=budMode==2?1./(h-2):s2/(s2+.35*later);budTry(c,B,f,x,40);return B*f;}
 double best=-2,m=0,y[7]={0},short_=0;
 if(budMode==1){double g=0;for(int n=0;n<50;n++){double z[7],e=0,rate=0,bb=sqrt(fmax(B*1e-6,B-m)),mean=0;budOdds(x,p);for(int i=0;i<7;i++){double sl;v[i]=budRead(c+i,bb,&sl);e+=p[i]*v[i];rate+=p[i]*sl/(2*bb);}rate=fmax(rate,1e-12);g=0;for(int i=0;i<7;i++)mean+=(z[i]=fmax(-12,fmin(12,7*p[i]*(v[i]-e)/(2*rate))))/7;double k=n<30?.5:.25;for(int i=0;i<7;i++)x[i]+=k*(z[i]-mean-x[i]),g+=x[i]*x[i]/7;if(g>B){double k=sqrt(B/g);for(int i=0;i<7;i++)x[i]*=k;g=B;}m=g;}if(!budCheck)return m;budOdds(x,p);double bb=sqrt(fmax(0,B-m));for(int i=0;i<7;i++)short_+=p[i]*budRead(c+i,bb,0);memset(x,0,7*sizeof*x);}
 double at=0;
 #define BUDTRY(F) {double part_=F,got=budTry(c,B,part_,y,25);if(got>best)best=got,at=part_,memcpy(x,y,sizeof y);}
 BUDTRY(0.)for(double f=.0005;f<1;f*=1.7)BUDTRY(f)BUDTRY(1.)double lo=log(fmax(at,.0003)/1.7),up=fmin(0,log(fmax(at,.0003)*1.7));for(int t=0;t<14;t++){double f1=exp(lo+.382*(up-lo)),f2=exp(lo+.618*(up-lo)),was=best,g1,g2;g1=budTry(c,B,f1,y,25);if(g1>best)best=g1,at=f1,memcpy(x,y,sizeof y);g2=budTry(c,B,f2,y,25);if(g2>best)best=g2,at=f2,memcpy(x,y,sizeof y);if(g1>g2)up=log(f2);else lo=log(f1);}
 if(budCheck){budLost+=best-short_;budWorst=fmax(budWorst,best-short_);}
 return B*at;}
