/* Teaches a perfect-ten network the last pieces from src/tencounts.c's lessons, whose chances are counted out. PLAN.md, "How I'd teach route 2". Built as fitted/tenleaffit.c
     tencountfit SEED STEPS IN.bin OUT.bin CHECKS LESSONS...     the first CHECKS files are only to check by
   A landing's error is the network's chance less the exact one, as a share of the best there. Loss: error^2 + GAP (3) x (error less the mean of the good landings', those worth .7 of the best or more)^2 for the good ones + LOG (.03) x the error in the log ^2, where there's a chance at all.
   HOLD (.3) x (what IN.bin said less what it says now, in the log)^2 for the positions with 12 or more to come: every step has HOLDS (4) of them beside PER (16) lessons. RATE (4e-4) is the highest learning rate. */
#define main goalsMain
#include "../src/goals.c"
#undef main
#include "../src/tencounts.h"
static float setting(const char*name,float other){char*v=getenv(name);return v?atof(v):other;}
static float low(float z){return z<-8?-8:z>10?10:z;}
static float asLog(float v){return low(logf(fmaxf(v,1e-14f))+10);}
static Board boardOf(const Counted*l,int n){Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(l->rows[y]>>(9-x)&1)flip(&b,y,x);b.horizon=n;return b;}
typedef struct{Lesson*at;long n;}Set;
static double best(const Lesson*l){double t=0;for(int i=0;i<l->many;i++)t=fmax(t,l->at[i].exact);return t;}
static int last; // LAST (11): the most pieces to come that there are lessons for. Boards held with so many or fewer aren't used
static void load(Set*s,Set*held,const char*name){FILE*f=fopen(name,"rb");assert(f);Lesson l;while(fread(&l,sizeof l,1,f)==1){if(l.root<0?l.left<=last:best(&l)<=0)continue;Set*t=l.root<0?held:s;if(!(t->n&(t->n-1)))t->at=realloc(t->at,(t->n?2*t->n:1)*sizeof l);t->at[t->n++]=l;}fclose(f);}
static void readings(const char*what,const Set*c,const Set*h,double fit){ // the share of the squared error that's left: the gaps between good landings, level out as the judge does
 double is[32]={0},was[32]={0},all[32]={0},then[32]={0};for(long v=0;v<c->n;v++){Lesson*l=c->at+v;int n=l->left;double top=best(l),x[10],mx=0,mo=0,me=0;int k=0;
  for(int i=0;i<l->many;i++){Cache q;Board b=boardOf(l->at+i,n);x[i]=exp(low(forward(&b,&s.net,&online,&q))-10);all[n]+=l->weight*pow((x[i]-l->at[i].exact)/top,2);then[n]+=l->weight*pow((l->at[i].old-l->at[i].exact)/top,2);if(l->at[i].exact>=.7*top)mx+=x[i],mo+=l->at[i].old,me+=l->at[i].exact,k++;}
  if(k>1)for(int i=0;i<l->many;i++)if(l->at[i].exact>=.7*top){double e=l->at[i].exact/me*k;is[n]+=l->weight*pow(x[i]/mx*k-e,2);was[n]+=l->weight*pow(l->at[i].old/mo*k-e,2);}}
 printf("%s gaps left:",what);double a=0,b=0;for(int n=8;n<=last;n++)if(was[n])a+=is[n],b+=was[n],printf(" %d %.3f",n,is[n]/was[n]);printf(" all %.3f; whole error:",a/b);for(int n=8;n<=last;n++)if(then[n])printf(" %.3f",all[n]/then[n]);
 double d=0,m=0;long z=0;for(long v=0;v<h->n&&v<2000;v++){Lesson*l=h->at+v;for(int i=0;i<l->many;i++)if(l->at[i].old>1e-7){Cache q;Board y=boardOf(l->at+i,l->left);double e=low(forward(&y,&s.net,&online,&q))-asLog(l->at[i].old);d+=e*e;m+=e;z++;}}printf("; held moved %.3f, mean %+.3f; fit %.4f\n",sqrt(d/z),m/z,fit);fflush(stdout);}
int main(int argc,char**argv){
 assert(argc>6);last=setting("LAST",11);long steps=atol(argv[2]);int checks=atoi(argv[5]);initTables();initBasis();float peak=setting("RATE",4e-4f),gapWeight=setting("GAP",3),logWeight=setting("LOG",.03f),hold=setting("HOLD",.3f);int per=setting("PER",16),holds=setting("HOLDS",4),every=setting("EVERY",5000);
 FILE*f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.net,&online);
 Set learn={0},check={0},held={0},heldCheck={0};for(int i=6;i<argc;i++)load(i-6<checks?&check:&learn,i-6<checks?&heldCheck:&held,argv[i]);double sum=0,off=0;for(long i=0;i<learn.n;i++)sum+=learn.at[i].weight/learn.n;
 for(long v=0;v<check.n&&v<300;v++){Lesson*l=check.at+v;for(int i=0;i<l->many;i++)if(l->at[i].old>1e-7){Cache q;Board b=boardOf(l->at+i,l->left);off=fmax(off,fabs(low(forward(&b,&s.net,&online,&q))-asLog(l->at[i].old)));}}
 printf("%ld lessons, %ld to check, %ld held; old values agree to %.2g\n",learn.n,check.n,held.n,off);if(!getenv("OTHER"))assert(off<1e-3);
 Pieces g={atoi(argv[1])*7919u+18};double fit=0;long seen=0;
 for(long step=0;step<=steps;step++){
  if(step%every==0||step==steps){char what[40];snprintf(what,40,"step %ld",step);readings(what,&check,&heldCheck,seen?sqrt(fit/seen):0);fit=seen=0;if(step==steps)break;}
  static Net grad;static Table dt;memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);
  for(int t=0;t<per+holds;t++){int kept=t>=per;Set*from=kept?&held:&learn;if(!from->n)continue;Lesson*l=from->at+(long)(uniform(&g)*from->n);int m=l->many,n=l->left,k=0;static Cache c[10];Board b[10];double x[10],z[10],e[10],top=kept?0:best(l),mean=0;
   if(kept)for(int i=0;i<m;i++)top=fmax(top,l->at[i].old);
   for(int i=0;i<m;i++){b[i]=boardOf(l->at+i,n);z[i]=low(forward(b+i,&s.net,&online,c+i));x[i]=exp(z[i]-10)/top;if(kept)continue;e[i]=x[i]-l->at[i].exact/top;if(l->at[i].exact>=.7*top)mean+=e[i],k++;}
   double w=kept?1./holds/m:fmin(5,l->weight/sum)/per/m;
   for(int i=0;i<m;i++){double d;if(kept){d=z[i]-asLog(l->at[i].old);d=hold*fmax(-1,fmin(1,d))*(l->at[i].old>=.2*top?1:.2);}
    else{double a=fmax(-1,fmin(1,e[i]));d=a*x[i];fit+=a*a;seen++;if(k>1&&l->at[i].exact>=.7*top){double u=fmax(-.5,fmin(.5,e[i]-mean/k));d+=gapWeight*u*x[i];}if(l->at[i].exact>0){double u=z[i]-asLog(l->at[i].exact);d+=logWeight*fmax(-1,fmin(1,u));}}
    backBoth(c+i,w*d,0,&grad,&dt,b+i);}}
  kernelGradient(&grad,&dt);learningRate=peak*(step<200?(step+1)/200.f:1)*(.05f+.95f*.5f*(1+cosf((float)M_PI*step/steps)));update(&grad);}
 f=fopen(argv[4],"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1&&!fclose(f));
}
