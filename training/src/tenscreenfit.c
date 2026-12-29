/* Do counts a network can hardly make explain what it gets wrong? (PLAN.md, "What our networks can't see")
     tenscreenfit DIR OWN SEEDS     DIR/N.{leaf,gap,names} from src/tenscreen.c, DIR/N.OWN: `own` for the lessons' network, or the ending src/tenown.c's files have for another, whose values are brought to the lessons' level in each position
   A small model says how much each board at the end of a look should move, in the log. A landing is worth the sum of its boards' values so moved. Learned: how much nearer that brings the gaps between a position's landings to the playouts', their noise taken off by their halves, as in fitted/tenleaffit.c
   LEARN=0-52 CHOOSE=52-56 TEST=56-60 (0-0: not read) EPOCHS=6 JOBS=4 SETS=plain,everything EACH=1 (each count alone beside the plain ones) SHUFFLE=1 (the counts that aren't plain come from another landing: nothing to learn)
   gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -ffast-math -Isrc src/tenscreenfit.c -lm */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
#include <assert.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
enum{W=64,H=32,B=49,MOST=64,PER=512};
static int N,group[MOST];static char name[MOST][32],groups[16][32];static int ngroups;
static int low[MOST],step[MOST],many[MOST];
typedef struct{long n,p;uint8_t*f;float*v,*y,*w;int*first;}Set; /* landings, positions; a position's landings run on. f[0]=255: a board the table knows, not moved */
static void need(int x,const char*w){if(!x){fprintf(stderr,"tenscreenfit: %s\n",w);exit(1);}}
static void*whole(const char*d,int n,const char*e,long*size){char s[400];snprintf(s,400,"%s/%d.%s",d,n,e);FILE*f=fopen(s,"rb");need(f!=0,s);fseek(f,0,2);*size=ftell(f);rewind(f);void*m=malloc(*size+1);need(fread(m,1,*size,f)==(size_t)*size,s);fclose(f);return m;}
static Set load(const char*d,const char*own,int a,int b){Set s={0};if(a>=b)return s;long total=0;for(int n=a;n<b;n++){char q[400];snprintf(q,400,"%s/%d.gap",d,n);FILE*f=fopen(q,"rb");need(f!=0,q);fseek(f,0,2);total+=ftell(f)/20;fclose(f);}
  s.f=malloc(total*B*N);s.v=malloc(total*B*4);s.y=malloc(total*8);s.w=malloc(total*4);s.first=malloc((total+1)*sizeof(int));
  for(int n=a;n<b;n++){long x,l,o;float*g=whole(d,n,"gap",&x);int8_t*f=whole(d,n,"leaf",&l);float*v=whole(d,n,own,&o);long k=x/20;need(l==k*B*N&&o==k*B*4,"sizes differ");
    for(long i=0;i<k;){long j=i;double t=0;while(j<k&&g[j*5]==g[i*5]){for(int q=0;q<B;q++)t+=v[j*B+q];j++;}t/=j-i;s.first[s.p++]=s.n+i;for(long q=i*B;q<j*B;q++)s.v[s.n*B+q]=v[q]/t;i=j;}
    for(long i=0;i<k;i++){s.w[s.n+i]=g[i*5+1];s.y[2*(s.n+i)]=g[i*5+2];s.y[2*(s.n+i)+1]=g[i*5+3];}
    memcpy(s.f+s.n*B*N,f,l);s.n+=k;free(g);free(f);free(v);}
  s.first[s.p]=s.n;return s;}
typedef struct{float e[MOST*16][W],b[W],h[H][W],hb[H],o[H],ob;}Net;enum{SIZE=sizeof(Net)/4};
typedef struct{int n,use[MOST],at[MOST],off;}Use; /* off: which other landing's counts, for SHUFFLE */
static int plain;
static inline const uint8_t*row(const Set*s,long i,int c,const Use*u){long j=c<plain||!u->off?i:(i+u->off*(long)B)%(s->n*B);return s->f+j*N;}
static inline float forward(const Net*m,const Set*s,long i,const Use*u,float*a,float*g){for(int k=0;k<W;k++)a[k]=m->b[k];
  if(!u->off){const uint8_t*f=s->f+i*N;for(int j=0;j<u->n;j++){const float*e=m->e[u->at[j]+f[u->use[j]]];for(int k=0;k<W;k++)a[k]+=e[k];}}
  else for(int j=0;j<u->n;j++){uint8_t x=row(s,i,u->use[j],u)[u->use[j]];if(x>15)x=0;const float*e=m->e[u->at[j]+x];for(int k=0;k<W;k++)a[k]+=e[k];}
  for(int k=0;k<W;k++)a[k]=a[k]>0?a[k]:0;float z=m->ob;for(int h=0;h<H;h++){float t=m->hb[h];for(int k=0;k<W;k++)t+=m->h[h][k]*a[k];g[h]=t>0?t:0;z+=m->o[h]*g[h];}return z;}
static float landing(const Net*m,const Set*s,long l,const Use*u,float*z,float (*a)[W],float (*g)[H]){float t=0;for(int q=0;q<B;q++){long i=l*B+q;z[q]=0;if(s->f[i*N]==255){t+=s->v[i];continue;}z[q]=forward(m,s,i,u,a[q],g[q]);float c=z[q]<-1?-1:z[q]>1?1:z[q];t+=s->v[i]*expf(c);}return t;}
/* how much is learned, and each position's part in it */
static double learned(const Net*m,const Set*s,const Use*u,float*part,double*se,double*scale){double was=0,gain=0,noise=0;static float a[B][W],g[B][H],z[B];
  for(long p=0;p<s->p;p++){int f=s->first[p],k=s->first[p+1]-f;double n[64],b[64],h[64],mn=0,mb=0,mh=0;need(k<=64,"many landings");for(int i=0;i<k;i++){float*y=s->y+2*(f+i);double t=(y[0]+y[1])/2,v=0;for(int q=0;q<B;q++)v+=s->v[(long)(f+i)*B+q];mn+=n[i]=landing(m,s,f+i,u,z,a,g)-t;mb+=b[i]=v-t;mh+=h[i]=(y[0]-y[1])/2;}
    double e=0;for(int i=0;i<k;i++){double w=s->w[f+i];n[i]-=mn/k;b[i]-=mb/k;h[i]-=mh/k;was+=w*b[i]*b[i];noise+=w*h[i]*h[i];e+=w*(b[i]*b[i]-n[i]*n[i]);}gain+=e;if(part)part[p]=e;}
  double q=0;*scale=was-noise;if(part)for(long p=0;p<s->p;p++)q+=(double)part[p]*part[p];*se=100*sqrt(q)/ *scale;return 100*gain/ *scale;}
static uint64_t rng;static double uni(void){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return (rng>>11)*0x1p-53;}static double normal(void){return sqrt(-2*log(uni()+1e-300))*cos(6.283185307*uni());}
static double fit(const Set*l,const Set*c,const Use*u,int seed,int epochs,Net*best){Net*m=calloc(1,sizeof(Net)),*d=calloc(1,sizeof(Net)),*m1=calloc(1,sizeof(Net)),*m2=calloc(1,sizeof(Net));rng=0x9E3779B97F4A7C15ull*(seed+1);for(int i=0;i<20;i++)uni();
  for(int i=0;i<MOST*16;i++)for(int k=0;k<W;k++)m->e[i][k]=.1*normal();for(int h=0;h<H;h++)for(int k=0;k<W;k++)m->h[h][k]=(uni()*2-1)/sqrt(W);for(int h=0;h<H;h++)m->hb[h]=(uni()*2-1)/sqrt(W);
  double wm=0,top=-1e9;for(long i=0;i<l->n;i++)wm+=l->w[i];wm/=l->n;int*o=malloc(l->p*4);long steps=l->p/PER,total=steps*epochs,at=0;static float a[64][B][W],g[64][B][H],z[64][B];
  for(int e=0;e<epochs;e++){for(int i=0;i<l->p;i++)o[i]=i;for(int i=l->p-1;i>0;i--){int j=uni()*(i+1),t=o[i];o[i]=o[j];o[j]=t;}
    for(long b=0;b<steps;b++){memset(d,0,sizeof*d);for(int q=0;q<PER;q++){int p=o[b*PER+q],f=l->first[p],k=l->first[p+1]-f;float r[64],mean=0,dg[64],md=0;
        for(int i=0;i<k;i++){float*y=l->y+2*(f+i);mean+=r[i]=landing(m,l,f+i,u,z[i],a[i],g[i])-(y[0]+y[1])/2;}
        for(int i=0;i<k;i++){float x=r[i]-mean/k;dg[i]=l->w[f+i]/wm*(fabsf(x)<.2f?2*x:x>0?.4f:-.4f)/PER;md+=dg[i];}
        for(int i=0;i<k;i++){float gr=dg[i]-md/k;for(int w=0;w<B;w++){long n=(long)(f+i)*B+w;if(l->f[n*N]==255||fabsf(z[i][w])>1)continue;float x=gr*l->v[n]*expf(z[i][w]),*A=a[i][w],*G=g[i][w],back[W]={0};d->ob+=x;
            for(int h=0;h<H;h++)if(G[h]>0){d->o[h]+=x*G[h];float t=x*m->o[h];d->hb[h]+=t;for(int j=0;j<W;j++){d->h[h][j]+=t*A[j];back[j]+=t*m->h[h][j];}}
            for(int j=0;j<W;j++){back[j]=A[j]>0?back[j]:0;d->b[j]+=back[j];}
            for(int j=0;j<u->n;j++){uint8_t v=row(l,n,u->use[j],u)[u->use[j]];if(v>15)v=0;float*E=d->e[u->at[j]+v];for(int t=0;t<W;t++)E[t]+=back[t];}}}}
      at++;float lr=2e-3*.5*(1+cos(M_PI*(at-1)/total)),c1=1-pow(.9,at),c2=1-pow(.999,at);float*M=(float*)m,*D=(float*)d,*X=(float*)m1,*Y=(float*)m2;for(int i=0;i<SIZE;i++){X[i]=.9f*X[i]+.1f*D[i];Y[i]=.999f*Y[i]+.001f*D[i]*D[i];M[i]-=lr*(X[i]/c1)/(sqrtf(Y[i]/c2)+1e-8f);}}
    double se,sc,s=learned(m,c,u,0,&se,&sc);if(s>top){top=s;*best=*m;}}
  free(m);free(d);free(m1);free(m2);free(o);return top;}
static void range(const char*k,int*a,int*b){char*e=getenv(k);if(e)need(sscanf(e,"%d-%d",a,b)==2,k);}
int main(int argc,char**argv){need(argc==4,"DIR OWN SEEDS");char*D=argv[1];int seeds=atoi(argv[3]),la=0,lb=52,ca=52,cb=56,ta=56,tb=60,epochs=getenv("EPOCHS")?atoi(getenv("EPOCHS")):6,jobs=getenv("JOBS")?atoi(getenv("JOBS")):4,off=getenv("SHUFFLE")?100003:0;range("LEARN",&la,&lb);range("CHOOSE",&ca,&cb);range("TEST",&ta,&tb);
  {char s[400];snprintf(s,400,"%s/%d.names",D,la);FILE*f=fopen(s,"r");need(f!=0,s);char g[32];while(fscanf(f," %31[^,],%31[^\n]",g,name[N])==2){int i=0;while(i<ngroups&&strcmp(groups[i],g))i++;if(i==ngroups)strcpy(groups[ngroups++],g);group[N++]=i;if(!i)plain++;}fclose(f);need(!strcmp(groups[0],"plain"),"plain comes first");}
  Set L=load(D,argv[2],la,lb),C=load(D,argv[2],ca,cb),T=load(D,argv[2],ta,tb);printf("%ld positions to learn from, %ld to choose by, %ld to test\n",L.p,C.p,T.p);
  int hi[MOST];for(int i=0;i<N;i++)low[i]=127,hi[i]=-128;int8_t*f=(int8_t*)L.f;for(long i=0;i<L.n*B;i++)if(f[i*N]>0)for(int j=0;j<N;j++){int x=f[i*N+j];if(x<low[j])low[j]=x;if(x>hi[j])hi[j]=x;}
  for(int j=0;j<N;j++){step[j]=(hi[j]-low[j]+16)/16;many[j]=(hi[j]-low[j])/step[j]+1;need(many[j]<=16,"steps");}
  Set*sets[3]={&L,&C,&T};for(int s=0;s<3;s++)for(long i=0;i<sets[s]->n*B;i++){uint8_t*r=sets[s]->f+i*N;if((int8_t)r[0]<=0){memset(r,255,N);continue;}for(int j=0;j<N;j++){int x=((int8_t)r[j]-low[j])/step[j];if((int8_t)r[j]<low[j])x=0;r[j]=x>=many[j]?many[j]-1:x;}}
  static Use use[80];static char label[80][64];int n=0;char*only=getenv("SETS");
  for(int k=0;k<(getenv("EACH")?1+N-plain:ngroups+2);k++){Use u={0};char s[64];if(getenv("EACH"))snprintf(s,64,k?"plain+%s":"plain",name[plain+k-1]);else snprintf(s,64,k==0?"plain":k<ngroups?"plain+%s":k==ngroups?"counts alone":"everything",groups[k<ngroups?k:0]);
    for(int j=0;j<N;j++){int in=getenv("EACH")?j<plain||(k&&j==plain+k-1):k==0?j<plain:k<ngroups?j<plain||group[j]==k:k==ngroups?j>=plain:1;if(in){u.at[u.n]=u.n?u.at[u.n-1]+many[u.use[u.n-1]]:0;u.use[u.n++]=j;}}u.off=off;
    char q[80],w[400];snprintf(q,80,",%s,",s);snprintf(w,400,",%s,",only?only:"");if(only&&!strstr(w,q))continue;use[n]=u;strcpy(label[n++],s);}
  int all=n*seeds;typedef struct{double chose,test,se,scale,time;}Out;long row_=sizeof(Out)+(T.p+1)*4;char*shared=mmap(0,all*row_,PROT_READ|PROT_WRITE,MAP_SHARED|MAP_ANONYMOUS,-1,0);need(shared!=MAP_FAILED,"memory");fflush(stdout);int alive=0;
  for(int j=0;j<all;j++){if(alive==jobs){int st;wait(&st);need(!st,"a fit failed");alive--;}if(!fork()){Out*o=(Out*)(shared+j*row_);Net*b=malloc(sizeof(Net));o->chose=fit(&L,&C,&use[j/seeds],j%seeds+1,epochs,b);if(T.p)o->test=learned(b,&T,&use[j/seeds],(float*)(o+1),&o->se,&o->scale);o->time=clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&(struct timespec){0})?0:({struct timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);t.tv_sec+t.tv_nsec*1e-9;});_exit(0);}alive++;}
  while(alive){int st;wait(&st);need(!st,"a fit failed");alive--;}
  printf("counts,seed,learned_on_choosing_lots,learned_on_test,se,over_plain,over_plain_se,core_seconds\n");for(int j=0;j<all;j++){Out*o=(Out*)(shared+j*row_),*p=(Out*)(shared+(j%seeds)*row_);printf("%s,%d,%.2f",label[j/seeds],j%seeds+1,o->chose);if(T.p){double q=0;float*x=(float*)(o+1),*y=(float*)(p+1);for(long i=0;i<T.p;i++)q+=pow(x[i]-y[i],2);printf(",%.2f,%.2f,%.2f,%.2f",o->test,o->se,o->test-p->test,100*sqrt(q)/o->scale);}else printf(",,,,");printf(",%.0f\n",o->time);}}
