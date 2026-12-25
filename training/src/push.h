/* Luck counted as push. For a deal with worths w: x = s times (w less the seven's average), and the odds are softmax(x). Push is the root mean square of x, over the seven outcomes and all the deals counted.
   EACH=1: every deal is scaled by its own spread instead, so that each one's push is s (0 where the seven are worth the same).
   RULE=cost: the most expected worth for its cost, when a deal costs its mean square of x. With p the odds, that's x_i = 7 s p_i (w_i less the average of w under p). For small s it's s times (w less its average), as above. A piece that's
   already unlikely gets no more push. With EACH, s is set in every deal so that its push is the one asked for. */
#pragma once
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct{int n;double ms,got,due,var,low;}Push; // deals, and sums over them: mean square of x, ln(7p) of the piece dealt, that sum's expectation, mean square of w less its average, the part of ms from pieces marked low
static FILE*pushDeals; // DEALS=file: every counted deal's mean square of x, float32
static FILE*pushFeel; // FEEL=file: every counted deal for tools/feelpoints.py: int32 game (counted from 0), piece number, piece dealt, then the seven odds, float32
static int pushEach,pushCost;
static void pushSetup(void){pushEach=getenv("EACH")!=0;pushCost=getenv("RULE")&&!strcmp(getenv("RULE"),"cost");if(getenv("DEALS")){pushDeals=fopen(getenv("DEALS"),"wb");if(!pushDeals)abort();}if(getenv("FEEL")){pushFeel=fopen(getenv("FEEL"),"wb");if(!pushFeel)abort();}}
/* An allowance of push: ALLOW=P holds the push of a game's deals to P, whatever the strength, by setting s in each deal. The balance starts at WINDOW (100) deals' worth of P^2 and gets P^2 after each deal while over WINDOW are to come.
   A deal with v, the mean square of worth less its average, spends s^2 v = balance x v / (v + (m + 2) V), m being the deals to come with this one, WINDOW at most, and V a running average of v that starts at P^2 / strength^2. */
typedef struct{double left,usual,p2;int window,to;}Allowance;
static Allowance allowance(double p,double strength,int deals){int w=getenv("WINDOW")?atoi(getenv("WINDOW")):100;if(w>deals)w=deals;return (Allowance){w*p*p,p*p/(strength*strength),p*p,w,deals};}
static double allowed(Allowance*a,const double*w){ // the size of s for this deal
 double mean=0,v=0;for(int i=0;i<7;i++)mean+=w[i]/7;for(int i=0;i<7;i++)v+=(w[i]-mean)*(w[i]-mean)/7;int m=a->to<1?1:a->to<a->window?a->to:a->window;
 double s2=a->left/(v+(m+2)*a->usual);a->left-=s2*v;if(a->to>a->window)a->left+=a->p2;a->to--;a->usual+=(v-a->usual)/100;return sqrt(s2);}
static double pushGain(const double*w,double s,const double*x,double*p){ // 7 s times the average of w under p, less half the sum of squares of x: the rule for the cost has the most of this
 double top=-1e300,sum=0,a=0,c=0;for(int i=0;i<7;i++)if(x[i]>top)top=x[i];for(int i=0;i<7;i++)sum+=p[i]=exp(x[i]-top);for(int i=0;i<7;i++){p[i]/=sum;a+=p[i]*w[i];c+=x[i]*x[i];}return 7*s*a-c/2;}
static double pushClimb(const double*w,double s,double*x){ // from x to the nearest top
 double p[7],y[7],q[7],g=pushGain(w,s,x,p),step=1;
 for(int n=0;n<500&&step>1e-9;n++){double a=0,far=0;for(int i=0;i<7;i++)a+=p[i]*w[i];
  for(int i=0;i<7;i++){double d=7*s*p[i]*(w[i]-a)-x[i];far=fmax(far,fabs(d));y[i]=x[i]+step*d;}if(far<1e-7)break;
  double h=pushGain(w,s,y,q);if(h>=g){g=h;memcpy(x,y,sizeof y);memcpy(p,q,sizeof q);step=fmin(1,1.5*step);}else step/=2;}
 return g;}
static double pushBest(const double*w,double s,double*x){ // there can be more than one top, so it climbs from no push and from all of it on the best piece. Returns the mean square of x
 double y[7]={0},a=0;int top=0;for(int i=1;i<7;i++)if(s*w[i]>s*w[top])top=i;for(int i=0;i<7;i++)x[i]=0;for(int i=0;i<7;i++)y[i]=i==top?3:-.5;
 if(pushClimb(w,s,y)>pushClimb(w,s,x))memcpy(x,y,sizeof y);for(int i=0;i<7;i++)a+=x[i]*x[i]/7;return a;}
static double pushOdds(const double*w,double s,double*x,double*p){ // returns the mean square of w less its average
 double mean=0,var=0,top=-1e300,sum=0;for(int i=0;i<7;i++)mean+=w[i]/7;for(int i=0;i<7;i++)var+=(w[i]-mean)*(w[i]-mean)/7;
 if(pushEach)s=var>1e-18?s/sqrt(var):0;
 if(pushCost&&var>1e-18){
  if(pushEach){double want=s*s*var,lo=0,hi=1;while(pushBest(w,s*hi,x)<want&&hi<1e6)hi*=2;for(int n=0;n<24;n++){double m=(lo+hi)/2;if(pushBest(w,s*m,x)<want)lo=m;else hi=m;}}
  else pushBest(w,s,x);for(int i=0;i<7;i++)if(x[i]>top)top=x[i];
 }else for(int i=0;i<7;i++){x[i]=s*(w[i]-mean);if(x[i]>top)top=x[i];}
 for(int i=0;i<7;i++)sum+=p[i]=exp(x[i]-top);for(int i=0;i<7;i++)p[i]/=sum;return var;}
static void pushCount(Push*t,const double*x,const double*p,double var,int dealt,const int*low){
 double ms=0;for(int i=0;i<7;i++){ms+=x[i]*x[i]/7;if(low&&low[i])t->low+=x[i]*x[i]/7;if(p[i]>0)t->due+=p[i]*log(7*p[i]);}
 t->n++;t->ms+=ms;t->var+=var;t->got+=log(7*p[dealt]);if(pushDeals){float f=ms;fwrite(&f,4,1,pushDeals);}
 if(pushFeel){static int game=-1;if(t->n==1)game++;int32_t d[3]={game,t->n-1,dealt};float q[7];for(int i=0;i<7;i++)q[i]=p[i];fwrite(d,4,3,pushFeel);fwrite(q,4,7,pushFeel);}}
