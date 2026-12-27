/* Trains the dealer of dealp.h: dealptrain OUT STEPS SEED FILE...     FILE: deals kept by pushten.c (KEEP). + in front: this rule dealt them, each hunt at its own level and price.
   As dealvtrain.c, which says how a step goes, but every deal drawn also gets a price, from .01 to 1, and the aim is the chance of a ten less price x unlikeliness. The two sides of level 0 aren't tied. FROM, SLOW, OWN, DOWN and LR as there.
   ENDS=.15: for 7 in 10 of the deals taken as they really were, with the hunt's own price and purse, that share of the aim is how the hunt really ended. Without it the estimate feeds on itself for 97 deals and comes out too hopeful.
   The hunts must have been kept with WORTH=dealp, which puts the Tetrises still to make in the first of a board's 64 numbers.
   PURSE (9.4) is the square root of the largest purse practised, LEAST (.01) the lowest price below level 0: spending the level's push there takes one far lower than above it. MOST (1) is the highest there. Under 1, hunts this rule dealt with bad luck lend their boards and purses but not their prices.
   STAKES=1: below 0 the price is a share of the board's chance (pStakes in dealp.h), each deal gets a price of its own from LEAST to MOST, and a miss counts as a share of the worth, as that gets very small. ENDS is for above 0 only. BELOW (1): how much a miss below 0 counts, so that it doesn't crowd out the other side. CUT (100): misses there are cut to this, before BELOW. At 5 the worth came out too low and the dealer saved push it never spent.
   Build: gcc -O3 -march=native -ffast-math -fopenmp src/dealptrain.c -lm */
#include "dealernet.h"
#include "dealp.h"
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <assert.h>
#include <omp.h>
static uint64_t mix(uint64_t z){z+=0x9e3779b97f4a7c15ull;z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;return z^z>>31;}
static float unit(uint64_t z){return (mix(z)>>40)*0x1p-24f;}
enum{Weights=sizeof(DealP)/4-1,Batch=1024,Threads=4};
typedef struct{int game;short left,piece;float odds,purse,lnq[8];char make[8];}Slim;
static DealP now,slow;static float m1[Weights],m2[Weights],grad[Threads][Weights+16];static Slim*deals;static long count;
static float worth(const PCurve*c,float b,float price,int sign){float f[VC],g[VC],miss,slope;vBasis(b,f,g);return pWorth(c,f,g,b,price,sign,&miss,&slope);}
static float aim(const Slim*d,float b,float price,int sign){ // for the board before this deal, by the slow copy
 PCurve c[7],on;float x[7],p[7],t=0,luck;for(int q=0;q<7;q++){if(d->lnq[q]<-90)pDead(sign,c+q);else if(d->left==4)pLast(lroundf(4*expf(d->lnq[q])),sign,c+q);else pCurve(&slow,d->lnq[q],d->left-1,d->make[q],price,sign,c+q,0);}
 float m=pDeal(c,b*b,price,sign,x,p,3,&luck),bb=sqrtf(fmaxf(0,b*b-m));for(int q=0;q<7;q++)t+=p[q]*worth(c+q,bb,price,sign);t-=sign*pPrice(price,pStake(c))*luck;
 if(d->left>4){int k=d->piece;float v=0;if(d+1<deals+count&&d[1].game==d->game&&d[1].left==d->left-1){pCurve(&slow,d[1].lnq[7],d->left-1,d[1].make[7],price,sign,&on,0);v=worth(&on,bb,price,sign);}t+=fminf(p[k]/d->odds,20)*(v-worth(c+k,bb,price,sign));} // may be below 0 or above 1: cut to size, it came out too hopeful
 return t;}
static void back(const DealP*d,const PCache*c,const float*dz,DealP*g){
 float e2[PHide],e1[PHide];for(int j=0;j<PHide;j++){float s=0;for(int k=0;k<VOut;k++)s+=dz[k]*d->o[j][k],g->o[j][k]+=dz[k]*c->h2[j];float a=1-fabsf(c->h2[j]);e2[j]=s*a*a;}for(int k=0;k<VOut;k++)g->o[PHide][k]+=dz[k];
 for(int i=0;i<PHide;i++){float s=0;for(int j=0;j<PHide;j++)s+=e2[j]*d->b[i][j],g->b[i][j]+=e2[j]*c->h1[i];float a=1-fabsf(c->h1[i]);e1[i]=s*a*a;}
 for(int j=0;j<PHide;j++)g->b[PHide][j]+=e2[j],g->a[PIn][j]+=e1[j];for(int i=0;i<PIn;i++)for(int j=0;j<PHide;j++)g->a[i][j]+=e1[j]*c->x[i];}
static float*real; // for the hunts this rule dealt: how each one ended, less price x the luck it got from this deal on
static inline float priceOf(int game){return pPractice((mix(game+0x9e1ceull-0x9e3779b97f4a7c15ull)>>11)*0x1p-53);}
static float pPart(int game){return game<3130000?0:pPartOf(game);} // practice hunts before that had none
static void reality(void){real=malloc(count*sizeof*real);for(long i=count-1;i>=0;i--){const Slim*d=deals+i;if(d->purse==-1)continue;int sign=d->purse<0?-1:1;float price=priceOf(d->game);pShare=pStakes?pPart(d->game):0;if(d->left==4){real[i]=aim(d,sqrtf(fabsf(d->purse)),price,sign);continue;}
  float next=i+1<count&&d[1].game==d->game&&d[1].left==d->left-1?real[i+1]:0;float stake=0;for(int q=0;q<7;q++)stake+=pOwn(d->lnq[q]<-90?0:fminf(expf(d->lnq[q]),1),sign)/7;real[i]=next-sign*pPrice(price,stake)*logf(7*d->odds);}}
static int*order;static long upto[102];
int main(int argc,char**argv){
 assert(argc>4);long steps=atol(argv[2]),seed=atol(argv[3]);float lr=getenv("LR")?atof(getenv("LR")):.002f,follow=getenv("SLOW")?atof(getenv("SLOW")):.005f,own=getenv("OWN")?atof(getenv("OWN")):.75f,down=getenv("DOWN")?atof(getenv("DOWN")):.4f;float ends=getenv("ENDS")?atof(getenv("ENDS")):0,cut=getenv("CUT")?atof(getenv("CUT")):100,below=getenv("BELOW")?atof(getenv("BELOW")):1;int from=getenv("FROM")!=0,stakes=pStakes=getenv("STAKES")!=0;float purse=getenv("PURSE")?atof(getenv("PURSE")):9.4f,least=getenv("LEAST")?atof(getenv("LEAST")):.01f,most=getenv("MOST")?atof(getenv("MOST")):1;
 for(int i=4;i<argc;i++){int ours=argv[i][0]=='+';FILE*f=fopen(argv[i]+ours,"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f)/sizeof(Deal);rewind(f);deals=realloc(deals,(count+n)*sizeof(Slim));static Deal part[512];long got;while((got=fread(part,sizeof(Deal),512,f))>0)for(long k=0;k<got;k++){Slim*to=deals+count;memcpy(to,part+k,offsetof(Slim,make));for(int q=0;q<8;q++)to->make[q]=part[k].f[q][0];assert(to->make[7]>0&&to->make[7]<11&&to->make[7]==part[k].f[7][0]);if(!ours)deals[count].purse=-1;count++;}fclose(f);}
 float*w=now.a[0],*v=slow.a[0];if(from)assert(pRead(&now,getenv("FROM")));else{for(int i=0;i<PIn*PHide;i++)now.a[i/PHide][i%PHide]=(unit(seed*1000003+i)*2-1)*2;for(int j=0;j<PHide;j++)now.a[PIn][j]=unit(seed*1000003+500+j)*2-1;for(int i=0;i<PHide*PHide;i++)now.b[i/PHide][i%PHide]=(unit(seed*1000003+99999+i)*2-1)*sqrtf(6.f/PHide);for(int j=1;j<VOut;j++)now.o[PHide][j]=-1;}
 pStakes=stakes;now.stakes=stakes;slow=now;omp_set_num_threads(Threads);double t0=omp_get_wtime(),seen=0;printf("%ld deals, %d weights\n",count,Weights);
 reality();order=malloc(count*sizeof*order);for(int h=0;h<=100;h++){long n=h?upto[h-1]:0;if(h>3)for(long i=0;i<count;i++)if(deals[i].left==h)order[n++]=i;upto[h]=n;}
 const Slim*first=deals;while(first->left!=100)first++;
 for(long s=1;s<=steps;s++){int far=from?100:4+(int)(96*fminf(1,s/(.6f*steps))),near=far>12?far-8:3;
  memset(grad,0,sizeof grad);float rate=lr*powf(.1f,(float)s/steps);double miss=0;
#pragma omp parallel for schedule(dynamic,32) reduction(+:miss)
  for(int i=0;i<Batch;i++){uint64_t z=mix(seed*7919+s*Batch+i);int at=0;if(i%4==1&&far<100)at=near+1+z%(far-near);else if(i%2)at=4*powf((far+.99f)/4,unit(z+2));const Slim*d=deals+order[at?upto[at-1]+z/128%(upto[at]-upto[at-1]):z%upto[far]];
   int as=ends>0&&unit(z+8)<.7f;int sign=unit(z+5)<down?-1:1,mine=d->purse!=-1&&unit(z+3)<own;float price=sign<0?most*powf(least/most,1-unit(z+6)):pPractice(unit(z+6));if(mine)sign=d->purse<0?-1:1,price=sign<0&&(most<1||stakes)?least*powf(most/least,unit(z+6)):priceOf(d->game)*(as?1:expf(.6f*(unit(z+7)-.5f)));float b=mine?fminf(purse,sqrtf(fabsf(d->purse))*(as?1:expf(.2f*(unit(z+1)+unit(z+4)-1)))):purse*powf(unit(z+1),1.5f),h[VC],f[VC],g[VOut]={0};
   pShare=stakes?mine&&as?pPart(d->game):unit(z+9)<.4f?0:unit(z+10):0;float t=aim(d,b,price,sign);if(mine&&as&&d->left>4&&(sign>0||(most==1&&!stakes)))t+=ends*(real[d-deals]-t);PCurve c;PCache k;pCurve(&now,d->lnq[7],d->left,d->make[7],price,sign,&c,&k);float p=worth(&c,b,price,sign),P=1/(1+expf(4.8f-2.4f*sign*b)),dear=price*pOwn(fminf(1,expf(d->lnq[7])),1),most=dear*(logf(.0085f)+1/dear+logf(1+expf(-1/dear)/.0085f));P=fminf(P,most);float e=(p-t)/(P*(1-P)+(sign>0?.01f:.003f))/(1+b);if(stakes&&sign<0){PCurve o;pCurve(&slow,d->lnq[7],d->left,d->make[7],price,sign,&o,0);e=(p-t)/(worth(&o,b,price,sign)+.003f*fminf(1,expf(d->lnq[7]))+1e-30f)/(1+b);e=below*fmaxf(-cut,fminf(cut,e));}e=fmaxf(-100,fminf(100,e));
   vBasis(b,h,f);int o=1+(sign<0?VC:0);for(int j=0;j<VC;j++)g[o+j]=sign*e*h[j]/(1+expf(-k.o[o+j]))/Batch;
   g[0]=e/Batch;
   back(&now,&k,g,(DealP*)grad[omp_get_thread_num()]);miss+=(p-t)*(p-t);}
  float c1=1/(1-powf(.9f,s)),c2=1/(1-powf(.999f,s));
  for(int i=0;i<Weights;i++){float g=0;for(int t=0;t<Threads;t++)g+=grad[t][i];m1[i]=.9f*m1[i]+.1f*g;m2[i]=.999f*m2[i]+.001f*g*g;w[i]-=rate*m1[i]*c1/(sqrtf(m2[i]*c2)+1e-8f);}
  float fast=fmaxf(follow,1.f/(s+1));for(int i=0;i<Weights;i++)v[i]+=fast*(w[i]-v[i]);seen+=miss/Batch;
  if(s%(steps/8)==0){long n=steps/8;PCurve c;printf("%ld %.0f s, rms miss %.4f, W x 100 by price:",s,omp_get_wtime()-t0,sqrt(seen/n));seen=0;for(int m=0;m<4;m++){float price=(float[]){.01f,.05f,.15f,.4f}[m];printf(" | %g",price);for(int k=0;k<8;k++){pShare=0;int l=(int[]){-5,-1,0,1,2,5,10,20}[k],s=l<0?-1:1;pCurve(&now,first->lnq[7],100,10,price,s,&c,0);printf(" %+d %.3g",l,100*worth(&c,.425f*abs(l),price,s));}}puts("");fflush(stdout);}}
 FILE*f=fopen(argv[1],"wb");assert(f&&fwrite(&now,4,Weights+stakes,f)==Weights+stakes&&!fclose(f));}
