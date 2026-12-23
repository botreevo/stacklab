/* How kind is a deal? Reads the first 97 pieces of a 100-piece game, one at a time, and says how likely a player is to reach each goal.
   A small recurrent network (a GRU) and nothing else: no board, no play.
     kind deal FIRST COUNT                         the pieces of src/goals.c's games FIRST.. , 97 bytes a game, 0-6 for IOJLSZT, to stdout
     kind train PIECES CHANCES GOALS EPOCHS RATE SEED OUT [START]
     kind ask NETWORK GOALS < PIECES               float32 chances to stdout, GOALS a game
   CHANCES holds for each game and goal ten float32: the player's own chance after 10, 20, ... 90 pieces and after 97. The last is what the
   network is for. The others teach it on the way, with half its weight between them (AUX). The network file is Net as it stands. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <assert.h>
#include <omp.h>
#ifndef H
#define H 64
#endif
#ifndef AUX
#define AUX .5f
#endif
enum {T=97,B=32,S=2,IN=7+3,X=H+IN,Marks=10,MaxG=10,Shards=8};
typedef float V __attribute__((vector_size(64),aligned(64)));
typedef V Row[S]; // one number for each of 32 games
typedef struct {float w[3][H][X],out[MaxG][H],bias[MaxG][Marks];} Net; // update, reset, new; inputs: state, piece, time, T so far odd, one
static Net net,m,v;static int G;
static int mark(int t){return t==T?Marks-1:t%10==0?t/10-1:-1;}
static V vexp(V x){ // to about 1e-6
 typedef int32_t I __attribute__((vector_size(64)));
 for(int i=0;i<16;i++)x[i]=x[i]>80?80:x[i]<-80?-80:x[i];
 const V one=(V){0}+1;V n=x*1.44269504f;I k=__builtin_convertvector(n+128.5f,I)-128;n=__builtin_convertvector(k,V);
 V r=x-n*.693359375f+n*2.12194440e-4f,p=one*1.9875691e-4f;p=p*r+1.3981999e-3f;p=p*r+8.3334519e-3f;p=p*r+4.1665795e-2f;p=p*r+1.6666665e-1f;p=p*r+.5f;p=p*r*r+r+1;return p*(V)((k+127)<<23);
}
static V sig(V x){return 1/(1+vexp(-x));}
static V hyp(V x){return 1-2/(1+vexp(2*x));}
static void times(const float w[H][X],const Row *x,Row *y){
 for(int i=0;i<H;i+=4){
  V a[4][S]={0};
  for(int k=0;k<X;k++)for(int j=0;j<4;j++)for(int s=0;s<S;s++)a[j][s]+=w[i+j][k]*x[k][s];
  memcpy(y+i,a,sizeof a);
 }
}
static void back(const float w[H][X],const Row *x,const Row *d,Row *dx,float g[H][X]){
 for(int i=0;i<H;i++)for(int k=0;k<X;k++){V a={0};for(int s=0;s<S;s++){dx[k][s]+=w[i][k]*d[i][s];a+=d[i][s]*x[k][s];}float q=0;for(int l=0;l<16;l++)q+=a[l];g[i][k]+=q;}
}
typedef struct {Row h[T+1][H],x[T][X],y[T][X],z[T][H],r[T][H],c[T][H];} Run;
static void inputs(Row *x,uint8_t (*p)[T],int t){
 for(int k=0;k<7;k++)for(int s=0;s<S;s++)x[H+k][s]=(V){0};
 for(int b=0;b<B;b++)x[H+p[b][t]][b/16][b%16]=1;
 for(int s=0;s<S;s++){x[H+7][s]=(V){0}+t/97.f;x[H+8][s]=(V){0};x[H+9][s]=(V){0}+1;}
 for(int b=0;b<B;b++){int odd=0;for(int i=0;i<=t;i++)odd^=p[b][i]==6;x[H+8][b/16][b%16]=odd;}
}
static void forward(Run *u,uint8_t (*p)[T]){
 memset(u->h[0],0,sizeof u->h[0]);
 for(int t=0;t<T;t++){
  Row *x=u->x[t],*y=u->y[t];memcpy(x,u->h[t],sizeof u->h[t]);inputs(x,p,t);
  times(net.w[0],x,u->z[t]);times(net.w[1],x,u->r[t]);
  for(int i=0;i<H;i++)for(int s=0;s<S;s++){u->z[t][i][s]=sig(u->z[t][i][s]);u->r[t][i][s]=sig(u->r[t][i][s]);y[i][s]=u->r[t][i][s]*u->h[t][i][s];}
  memcpy(y+H,x+H,sizeof(Row)*IN);times(net.w[2],y,u->c[t]);
  for(int i=0;i<H;i++)for(int s=0;s<S;s++){u->c[t][i][s]=hyp(u->c[t][i][s]);u->h[t+1][i][s]=u->h[t][i][s]+u->z[t][i][s]*(u->c[t][i][s]-u->h[t][i][s]);}
 }
}
static void answer(const Run *u,int t,int g,Row out){
 for(int s=0;s<S;s++){V a=(V){0}+net.bias[g][mark(t)];for(int i=0;i<H;i++)a+=net.out[g][i]*u->h[t][i][s];out[s]=sig(a);}
}
static float weight[MaxG][Marks];
static void learn(Run *u,uint8_t (*p)[T],const float *const *want,Net *g,double *loss){
 forward(u,p);Row d[H]={0};
 for(int t=T;t>0;t--){
  int k=mark(t);
  if(k>=0)for(int a=0;a<G;a++){
   Row q,e;answer(u,t,a,q);
   for(int b=0;b<B;b++){float y=want[b][a*Marks+k],x=q[b/16][b%16];e[b/16][b%16]=(x-y)*weight[a][k];if(k==Marks-1)loss[a]-=y*log(x+1e-12)+(1-y)*log(1-x+1e-12);}
   for(int s=0;s<S;s++){for(int l=0;l<16;l++)g->bias[a][k]+=e[s][l];for(int i=0;i<H;i++){d[i][s]+=net.out[a][i]*e[s];V f=e[s]*u->h[t][i][s];for(int l=0;l<16;l++)g->out[a][i]+=f[l];}}
  }
  int j=t-1;Row dz[H],dr[H],dc[H],dx[X]={0},dy[X]={0},next[H];
  for(int i=0;i<H;i++)for(int s=0;s<S;s++){
   V z=u->z[j][i][s],c=u->c[j][i][s],h=u->h[j][i][s],D=d[i][s];
   dz[i][s]=D*(c-h)*z*(1-z);dc[i][s]=D*z*(1-c*c);next[i][s]=D*(1-z);
  }
  back(net.w[2],u->y[j],dc,dy,g->w[2]);
  for(int i=0;i<H;i++)for(int s=0;s<S;s++){V r=u->r[j][i][s];dr[i][s]=dy[i][s]*u->h[j][i][s]*r*(1-r);next[i][s]+=dy[i][s]*r;}
  back(net.w[0],u->x[j],dz,dx,g->w[0]);back(net.w[1],u->x[j],dr,dx,g->w[1]);
  for(int i=0;i<H;i++)for(int s=0;s<S;s++)d[i][s]=next[i][s]+dx[i][s];
 }
}
static uint64_t state;
static uint64_t rnd(void){uint64_t z=state+=0x9e3779b97f4a7c15ull;z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;return z^z>>31;}
static void *slurp(const char *name,size_t *n){FILE *f=fopen(name,"rb");assert(f);fseek(f,0,SEEK_END);*n=ftell(f);rewind(f);void *p=malloc(*n);assert(p&&fread(p,1,*n,f)==*n);fclose(f);return p;}
#ifndef NO_DEAL
#include "deal.h"
#endif
int main(int argc,char **argv){
 if(argc==4&&!strcmp(argv[1],"deal")){
  int first=atoi(argv[2]),count=atoi(argv[3]);
  for(int g=first;g<first+count;g++){uint8_t p[T];dealGame(g,p,T);assert(fwrite(p,T,1,stdout)==1);}
  return 0;
 }
 if(argc==4&&!strcmp(argv[1],"ask")){
  G=atoi(argv[3]);FILE *f=fopen(argv[2],"rb");assert(f&&fread(&net,sizeof net,1,f)==1);fclose(f);
  static uint8_t p[Shards*B][T];static Run u[Shards];static float out[Shards*B][MaxG];size_t n;
  while((n=fread(p,T,Shards*B,stdin))){
   #pragma omp parallel for
   for(int s=0;s<Shards;s++){forward(u+s,p+s*B);for(int g=0;g<G;g++){Row q;answer(u+s,T,g,q);for(int b=0;b<B;b++)out[s*B+b][g]=q[b/16][b%16];}}
   for(size_t i=0;i<n;i++)assert(fwrite(out[i],4,G,stdout)==(size_t)G);
  }
  return 0;
 }
 assert(argc>=9&&!strcmp(argv[1],"train"));size_t np,nc;uint8_t (*pieces)[T]=slurp(argv[2],&np);float *chance=slurp(argv[3],&nc);
 G=atoi(argv[4]);int epochs=atoi(argv[5]);float rate=atof(argv[6]);state=atoi(argv[7]);int n=np/T;assert(G<=MaxG&&nc==(size_t)n*G*Marks*4);
 for(int g=0;g<G;g++)for(int k=0;k<Marks;k++){
  double a=0;for(int i=0;i<n;i++)a+=chance[((size_t)i*G+g)*Marks+k];a/=n;double e=-a*log(a)-(1-a)*log(1-a);weight[g][k]=(k==Marks-1?1:AUX/(Marks-1))/e/G;net.bias[g][k]=log(a/(1-a));
 }
 for(int g=0;g<3;g++)for(int i=0;i<H;i++)for(int k=0;k<X;k++)net.w[g][i][k]=(rnd()%20001/10000.f-1)*.12f+(g==0&&k==X-1?-2:0);
 if(argc>9){FILE *f=fopen(argv[9],"rb");assert(f&&fread(&net,sizeof net,1,f)==1);fclose(f);}
 int *order=malloc(n*sizeof *order);for(int i=0;i<n;i++)order[i]=i;
 long step=0,total=(long)epochs*(n/(Shards*B));static Run u[Shards];static Net part[Shards];static double loss[Shards][MaxG];
 static Net mean;double t0=omp_get_wtime();
 for(int e=0;e<epochs;e++){
  for(int i=n-1;i>0;i--){int k=rnd()%(i+1),t=order[i];order[i]=order[k];order[k]=t;}
  memset(loss,0,sizeof loss);
  for(int at=0;at+Shards*B<=n;at+=Shards*B){
   #pragma omp parallel for
   for(int s=0;s<Shards;s++){
    uint8_t p[B][T];const float *want[B];for(int b=0;b<B;b++){int i=order[at+s*B+b];memcpy(p[b],pieces[i],T);want[b]=chance+(size_t)i*G*Marks;}
    memset(part+s,0,sizeof(Net));learn(u+s,p,want,part+s,loss[s]);
   }
   float *g=(float*)part;int size=sizeof(Net)/4;double norm=0;
   for(int k=0;k<size;k++){for(int s=1;s<Shards;s++)g[k]+=((float*)(part+s))[k];g[k]/=Shards*B;norm+=g[k]*g[k];}
   norm=sqrt(norm);float cut=norm>1?1/norm:1;step++;
   float warm=step<500?step/500.f:1,r=rate*warm*(.5f+.5f*cosf(3.14159265f*step/total));if(r<rate*.01f)r=rate*.01f;
   float c1=1-powf(.9f,step),c2=1-powf(.999f,step),*w=(float*)&net,*a=(float*)&m,*b=(float*)&v,*o=(float*)&mean;
   float follow=5.f/(step+4);if(follow<.002f)follow=.002f;
   for(int k=0;k<size;k++){float q=g[k]*cut;a[k]+=.1f*(q-a[k]);b[k]+=.001f*(q*q-b[k]);w[k]-=r*(a[k]/c1)/(sqrtf(b[k]/c2)+1e-8f);o[k]+=follow*(w[k]-o[k]);}
   if(step%500==0){fprintf(stderr,"%ld/%ld %.0fs",step,total,omp_get_wtime()-t0);for(int q=0;q<G;q++){double l=0;for(int s=0;s<Shards;s++)l+=loss[s][q];fprintf(stderr," %.5f",l/(at+Shards*B)*weight[q][Marks-1]*G);}fputc('\n',stderr);}
  }
  FILE *f=fopen(argv[8],"wb");assert(f&&fwrite(&mean,sizeof mean,1,f)==1);assert(!fclose(f));
 }
}
