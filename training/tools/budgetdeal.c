/* The same push budget for every hunt, compared on paper: tools/budgetdeal.sh builds and runs it, KEEP=file keeps V for src/pushbudget.h.
   budgetdeal RULE NUMBER SHARE FILE.deals7...
   A board is its fair chance of a ten and the pieces to come, as in tools/bestdeal.py, and now the budget left, B. A deal spends the mean of x^2 over the seven. Going back from the last piece, V(chance, to come, B) is fitted for each B on a grid, a smooth curve of ln chance (logistic, cubic), from hunts kept with DUMPS=1. SHARE: one hunt in that many is used.
   RULEs with a budget:
     solve   the best x at every deal, B counted. NUMBER 1; -1: the fewest tens
     even    spends B / n, n the deals left; x in the best direction
     logs    x = NUMBER sqrt(B / n) (ln fair chance less its average), at most B. Floor .001 of the best
     plain   x = NUMBER sqrt(B / n) (V less its average)
     spread  spends B s^2 / (s^2 + NUMBER x what later deals' s^2 should sum to), s the spread of V over the seven; x in the best direction
   without: fixed    x = NUMBER (ln fair chance less its average)     UNLIKELY=1: what's counted is the luck, as with fair
     price    the best x at a price of NUMBER on push
     fair     x = ln(1 + NUMBER x V0), V0 the chance of a ten from here if the rest is dealt fairly: the most tens for a cap on how unlikely a hunt's pieces are. What's counted is the luck, sum of p ln(7 p); POWER=a: x is a times that. METER=push: the sum of the mean square of x
   with a budget of luck, sum of p ln(7 p), instead of push: luck     x = V / price, less its average
   Out, a line a budget: rule,number,b (square root of the budget),level,tens %,spent,unspent % */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>
enum{NB=32};static const double grid[NB]={0,.03,.06,.1,.15,.2,.27,.35,.425,.52,.65,.85,1.05,1.275,1.5,1.7,1.9,2.125,2.4,2.7,2.975,3.4,3.8,4.25,4.7,5.1,5.6,6.375,7,7.7,8.5,9.2};
typedef struct{int next,k;float q[7];}Row;
static Row*rows[101];static int count[101],cap[101];static char rule[16];static double number,power=1;static int nb=NB,sign=1;
enum{SO,EVEN,LOGS,PLAIN,SPREAD,FIXED,PRICE,FAIR,LUCK};static int kind,meter,unlike;
static double*val[3]; // tens; share of B unspent, or spent if there's no budget; sum of s^2 to come
typedef struct{double w[4],m,s,lo,hi;int link;}Fit;
static double at(const Fit*f,double q){if(!(q>0))return f->link==0&&0?0:0;double z=(fmin(f->hi,fmax(f->lo,log(q)))-f->m)/f->s,e=f->w[0]+z*(f->w[1]+z*(f->w[2]+z*f->w[3]));e=fmin(30,fmax(-40,e));return f->link?exp(e):1/(1+exp(-e));}
static double loss(const double*x,const double*y,int n,const double*w,int link,double pen){double l=pen/2*(w[1]*w[1]+w[2]*w[2]+w[3]*w[3]);for(int i=0;i<n;i++){double z=x[i],e=w[0]+z*(w[1]+z*(w[2]+z*w[3]));e=fmin(30,fmax(-40,e));l+=(link?exp(e):e>0?e+log1p(exp(-e)):log1p(exp(e)))-y[i]*e;}return l;}
static Fit fit(const double*lq,const double*y,int n,int link){Fit f={{0},0,0,1e9,-1e9,link};double sum=0;for(int i=0;i<n;i++){f.m+=lq[i]/n;f.lo=fmin(f.lo,lq[i]);f.hi=fmax(f.hi,lq[i]);sum+=y[i];}for(int i=0;i<n;i++)f.s+=pow(lq[i]-f.m,2)/n;f.s=sqrt(f.s)+1e-9;double*x=malloc(n*sizeof*x);for(int i=0;i<n;i++)x[i]=(lq[i]-f.m)/f.s;
 double mean=fmax(sum/n,1e-12);if(!link)mean=fmin(mean,1-1e-9);f.w[0]=link?log(mean):log(mean/(1-mean));double pen=1e-3*fmax(sum,1e-9)/50;double now=loss(x,y,n,f.w,link,pen);
 for(int it=0;it<40;it++){double g[4]={0,pen*f.w[1],pen*f.w[2],pen*f.w[3]},H[4][5]={{1e-10},{0,pen+1e-10},{0,0,pen+1e-10},{0,0,0,pen+1e-10}};
  for(int i=0;i<n;i++){double p[4]={1,x[i],x[i]*x[i],x[i]*x[i]*x[i]},e=f.w[0]+f.w[1]*p[1]+f.w[2]*p[2]+f.w[3]*p[3];e=fmin(30,fmax(-40,e));double u=link?exp(e):1/(1+exp(-e)),v=link?u:u*(1-u);for(int a=0;a<4;a++){g[a]+=(u-y[i])*p[a];for(int b=0;b<4;b++)H[a][b]+=v*p[a]*p[b];}}
  for(int a=0;a<4;a++)H[a][4]=g[a];for(int a=0;a<4;a++){for(int b=a+1;b<4;b++){double r=H[b][a]/H[a][a];for(int c=a;c<5;c++)H[b][c]-=r*H[a][c];}}double d[4];for(int a=3;a>=0;a--){d[a]=H[a][4];for(int b=a+1;b<4;b++)d[a]-=H[a][b]*d[b];d[a]/=H[a][a];}
  double t=1,next=now,w[4];for(;t>1e-6;t/=2){for(int a=0;a<4;a++)w[a]=f.w[a]-t*d[a];next=loss(x,y,n,w,link,pen);if(next<now)break;}if(t<=1e-6)break;memcpy(f.w,w,sizeof w);if(now-next<1e-9*fabs(now)){now=next;break;}now=next;}
 free(x);return f;}
typedef struct{double v[NB],d[NB];}Curve; // over b, with slopes that keep it from overshooting
static void slopes(Curve*c){double h[NB],s[NB];for(int j=0;j<NB-1;j++)h[j]=grid[j+1]-grid[j],s[j]=(c->v[j+1]-c->v[j])/h[j];c->d[0]=s[0];c->d[NB-1]=s[NB-2];for(int j=1;j<NB-1;j++){if(s[j-1]*s[j]<=0)c->d[j]=0;else{double a=2*h[j]+h[j-1],b=h[j]+2*h[j-1];c->d[j]=(a+b)/(a/s[j-1]+b/s[j]);}}}
static int cell(double b){int j=0;while(j<NB-2&&b>grid[j+1])j++;return j;}
static double read(const Curve*c,double b,int j){double h=grid[j+1]-grid[j],t=(b-grid[j])/h,u=1-t;return u*u*(1+2*t)*c->v[j]+t*t*(3-2*t)*c->v[j+1]+h*t*u*(u*c->d[j]-t*c->d[j+1]);}
static double odds(const double*x,double*p){double top=-1e9,s=0;for(int i=0;i<7;i++)top=fmax(top,x[i]);for(int i=0;i<7;i++)s+=p[i]=exp(x[i]-top);for(int i=0;i<7;i++)p[i]/=s;return 0;}
static double dot(const double*p,const double*v){double s=0;for(int i=0;i<7;i++)s+=p[i]*v[i];return s;}
static double lean(const double*v,double m,double*x,double*p){ // softmax(t v) with luck m; returns the sum of p v
 double lo=0,hi=1,top=-1e9,low=1e9,k=0;for(int i=0;i<7;i++)top=fmax(top,v[i]),low=fmin(low,v[i]);if(!(top>low))return v[0];hi=1/(top-low);
 for(int n=0;n<60;n++){double t=n<30&&lo==0&&hi<1e9/(top-low)?hi:(lo+hi)/2;for(int i=0;i<7;i++)x[i]=t*(v[i]-top);odds(x,p);k=0;for(int i=0;i<7;i++)if(p[i]>0)k+=p[i]*log(7*p[i]);if(k<m){lo=t;if(hi<=t)hi=t*3;}else hi=t;if(hi-lo<1e-6*hi)break;}
 return dot(p,v);}
static double direct(const double*v,double m,double*x,double*p,int rounds){ if(kind==LUCK)return lean(v,m,x,p); // the best x with mean square m, from x; returns the sum of p v
 double r=sqrt(m);for(int n=0;n<rounds;n++){odds(x,p);double a=dot(p,v),y[7],s=0;for(int i=0;i<7;i++)s+=pow(y[i]=sign*p[i]*(v[i]-a),2);if(!(s>0)){memset(x,0,7*sizeof*x);break;}s=r/sqrt(s/7);double t=0,mean=0;for(int i=0;i<7;i++)mean+=(x[i]=n?.4*x[i]+.6*s*y[i]:s*y[i])/7;for(int i=0;i<7;i++)x[i]-=mean,t+=x[i]*x[i]/7;t=t>0?r/sqrt(t):0;for(int i=0;i<7;i++)x[i]*=t;}
 odds(x,p);return dot(p,v);}
int main(int argc,char**argv){strcpy(rule,argv[1]);number=atof(argv[2]);int share=atoi(argv[3]);const char*names[]={"solve","even","logs","plain","spread","fixed","price","fair","luck"};meter=getenv("METER")!=0;unlike=getenv("UNLIKELY")!=0;if(getenv("POWER"))power=atof(getenv("POWER"));for(kind=0;strcmp(names[kind],rule);kind++)assert(kind<8);if(kind==SO&&number<0)sign=-1;int budget=kind<FIXED||kind==LUCK;if(!budget)nb=1;
 long hunts=0,seen=0;for(int a=4;a<argc;a++){FILE*f=fopen(argv[a],"rb");assert(f);int g=-1,h=0,keep=0,r[3];float q[7];while(fread(r,4,3,f)==3&&fread(q,4,7,f)==7){if(r[0]!=g){g=r[0];keep=seen++%share==0;hunts+=keep;h=0;}if(!keep)continue;int H=r[1];if(count[H]==cap[H])rows[H]=realloc(rows[H],(cap[H]=cap[H]*2+1024)*sizeof(Row));if(h==H+1)rows[h][count[h]-1].next=count[H];Row*w=rows[H]+count[H]++;w->next=-1;w->k=r[2];memcpy(w->q,q,28);h=H;}fclose(f);}
 int n3=count[3];for(int k=0;k<3;k++)val[k]=malloc(n3*nb*sizeof(double));
 for(int i=0;i<n3;i++){double w=0;for(int q=0;q<7;q++)w+=rows[3][i].q[q]>0;double z=w/4*(1-w/4);for(int j=0;j<nb;j++){double B=grid[j]*grid[j],y=0;if(z>0){if(budget)y=sign*(kind==LOGS?fmin(sqrt(B/z),number*sqrt(B)*log(1000)):kind==PLAIN?fmin(sqrt(B/z),number*sqrt(B)):sqrt(B/z));else if(kind==FIXED)y=number*log(1000);else{double best=-1;for(double t=0;t<12;t+=.005){double e=w*exp(t);e=e/(e+4-w)-number*t*t*z;if(e>best)best=e,y=t;}}}
   if(kind==FAIR)y=power*log1p(number);if(kind==LUCK&&z>0){double lo=0,hi=40;for(int t=0;t<60;t++){y=(lo+hi)/2;double e=w*exp(y);e/=e+4-w;double k=e*log(4*e/w)+(e<1?(1-e)*log(4*(1-e)/(4-w)):0);if(k<B)lo=y;else hi=y;}}
   double a=w*exp(y),m=y*y*z;if((kind==FAIR&&!meter||kind==LUCK||kind==FIXED&&unlike)&&z>0){double e=a/(a+4-w);m=e*log(4*e/w)+(e<1?(1-e)*log(4*(1-e)/(4-w)):0);if(kind==LUCK)m=fmin(m,B);}else if(kind==FAIR&&!(z>0))m=0;val[0][i*nb+j]=w>0?a/(a+4-w):0;val[1][i*nb+j]=budget?(B>0?1-m/B:0):m;val[2][i*nb+j]=kind==FAIR?w/4:z;}}
 long twice=0,better=0,where=0;double rounds=0;
 for(int h=4;h<=100;h++){int n=count[h],use=0;double*lq=malloc(n*sizeof*lq);int*who=malloc(n*sizeof*who);for(int i=0;i<n;i++)if(rows[h][i].q[rows[h][i].k]>0)who[use]=i,lq[use++]=log(rows[h][i].q[rows[h][i].k]);
  static Fit fits[3][NB];
  #pragma omp parallel for collapse(2) schedule(dynamic)
  for(int k=0;k<3;k++)for(int j=0;j<nb;j++){double*y=malloc(use*sizeof*y);for(int i=0;i<use;i++){int t=rows[h][who[i]].next;y[i]=t<0?(k==1&&budget?1:0):val[k][t*nb+j];}fits[k][j]=fit(lq,y,use,k==2&&kind!=FAIR||k==1&&!budget);free(y);}
  double*new[3];for(int k=0;k<3;k++)new[k]=malloc(n*nb*sizeof(double));int left=h-2;
  #pragma omp parallel for schedule(dynamic,32) reduction(+:twice,better,where)
  for(int i=0;i<n;i++){Row*r=rows[h]+i;Curve c[3][7];double z[7]={0},top=0,mean=0;for(int q=0;q<7;q++){top=fmax(top,r->q[q]);for(int k=0;k<3;k++){for(int j=0;j<nb;j++)c[k][q].v[j]=r->q[q]>0?at(&fits[k][j],r->q[q]):k==1&&budget;if(budget)slopes(&c[k][q]);}}
   if(top>0)for(int q=0;q<7;q++)mean+=(z[q]=log(fmax(r->q[q],.001*top)))/7;for(int q=0;q<7;q++)z[q]-=mean;
   for(int j=0;j<nb;j++){double x[7]={0},p[7],v[7],b=grid[j],B=b*b,m=0,s2=0;
    if(!budget){if(kind==FIXED)for(int q=0;q<7;q++)x[q]=number*z[q];else if(kind==FAIR){double a=0;for(int q=0;q<7;q++)a+=(x[q]=power*log1p(number*c[2][q].v[0]))/7;for(int q=0;q<7;q++)x[q]-=a;}else{for(int q=0;q<7;q++)v[q]=c[0][q].v[0]-number*c[1][q].v[0];for(int t=0;t<80;t++){odds(x,p);double a=dot(p,v);for(int q=0;q<7;q++)x[q]+=(t<50?.6:.3)*(fmax(-12,fmin(12,7*p[q]*(v[q]-a)/(2*number)))-x[q]);}double a=0;for(int q=0;q<7;q++)a+=x[q]/7;for(int q=0;q<7;q++)x[q]-=a;}
     odds(x,p);for(int q=0;q<7;q++)m+=(kind==FAIR||kind==FIXED&&unlike)&&!meter?p[q]>0?p[q]*log(7*p[q]):0:x[q]*x[q]/7;double t=0,d=m,fair=0;for(int q=0;q<7;q++)fair+=c[2][q].v[0]/7;for(int q=0;q<7;q++)t+=p[q]*c[0][q].v[0],d+=p[q]*c[1][q].v[0];new[0][i]=t;new[1][i]=d;new[2][i]=kind==FAIR?fair:0;continue;}
    double a=0,later=0;for(int q=0;q<7;q++)a+=(v[q]=c[0][q].v[j])/7,later+=c[2][q].v[j]/7;for(int q=0;q<7;q++)s2+=(v[q]-a)*(v[q]-a)/7;
    if(s2>0&&B>0){
     if(kind==EVEN)m=B/left;if(kind==SPREAD)m=B*s2/(s2+number*later);
     if(kind==EVEN||kind==SPREAD){for(int t=0;t<3;t++){double bb=sqrt(fmax(0,B-m));int u=cell(bb);for(int q=0;q<7;q++)v[q]=read(&c[0][q],bb,u);memset(x,0,sizeof x);direct(v,m,x,p,40);break;}}
     if(kind==LOGS||kind==PLAIN){for(int q=0;q<7;q++)x[q]=number*sqrt(B/left)*(kind==LOGS?z[q]:v[q]-a),m+=x[q]*x[q]/7;if(m>B){double f=sqrt(B/m);m=B;for(int q=0;q<7;q++)x[q]*=f;}}
     if(kind==SO||kind==LUCK){double best=-1e9,bx[7]={0},bm=0,f1=0;int away=0;
      for(int start=0;start<2-(kind==LUCK);start++){double y[7]={0},yp[7];int hi=0;for(int q=1;q<7;q++)if(sign*v[q]>sign*v[hi])hi=q;double lastM=0;
       #define TRY(F) ({double M=B*(F),bb=sqrt(fmax(0,B-M)),V[7];int u=cell(bb);for(int q=0;q<7;q++)V[q]=read(&c[0][q],bb,u);if(start&&lastM==0)for(int q=0;q<7;q++)y[q]=4*((q==hi)-1/7.);double got=M>0?sign*direct(V,M,y,yp,start&&lastM==0?60:25):sign*(V[0]+V[1]+V[2]+V[3]+V[4]+V[5]+V[6])/7;lastM=M;if(got>best){if(start&&got>best+1e-5)away=1;best=got;bm=M;f1=F;memcpy(bx,y,sizeof bx);if(!(M>0))memset(bx,0,sizeof bx);}got;})
       if(!start){TRY(0.);for(double f=.0005;f<1;f*=1.7)TRY(f);TRY(1.);}else for(double f=1;f>.02;f/=1.7)TRY(f);
       if(start&&!away)break;double lo=log(fmax(f1,.0003)/1.7),up=fmin(0,log(fmax(f1,.0003)*1.7));for(int t=0;t<14;t++){double a1=lo+.382*(up-lo),a2=lo+.618*(up-lo),g1=TRY(exp(a1)),g2=TRY(exp(a2));if(g1>g2)up=a2;else lo=a1;}}
      twice++;better+=away;memcpy(x,bx,sizeof x);m=bm;}}
    odds(x,p);double bb=sqrt(fmax(0,B-m));int u=cell(bb);double t=0,un=0,sp=s2;for(int q=0;q<7;q++)t+=p[q]*read(&c[0][q],bb,u),un+=p[q]*read(&c[1][q],bb,u),sp+=p[q]*read(&c[2][q],bb,u);
    new[0][i*nb+j]=fmin(1,fmax(0,t));new[1][i*nb+j]=B>0?fmin(1,fmax(0,un))*(B-m)/B:0;new[2][i*nb+j]=sp;}}
  if(getenv("KEEP")){char o[300];snprintf(o,300,"%s%s",getenv("KEEP"),"");static FILE*f;if(!f)f=fopen(o,"w");for(int k=0;k<3;k+=2){for(int j=0;j<nb;j++){fprintf(f,"%d %d %g",h,k,grid[j]);for(int u=0;u<=48;u++)fprintf(f," %.6g",at(&fits[k][j],exp(-24+u*.5)));fputc('\n',f);}}if(h==100)fclose(f);}
  for(int k=0;k<3;k++){free(val[k]);val[k]=new[k];}free(lq);free(who);}
 for(int j=0;j<nb;j++){double t=0,u=0;for(int i=0;i<count[100];i++)t+=val[0][i*nb+j]/count[100],u+=val[1][i*nb+j]/count[100];double B=grid[j]*grid[j];if(budget)printf("%s,%g,%g,%.3g,%.3f,%.4f,%.2f\n",rule,number,grid[j],grid[j]/.425,100*t,B*(1-u),100*u);else printf("%s,%g,,,%.3f,%.4f,\n",rule,number,100*t,u);}
 if(twice)fprintf(stderr,"another start did better in %.4f%% of solves; %ld hunts\n",100.*better/twice,hunts);
}
