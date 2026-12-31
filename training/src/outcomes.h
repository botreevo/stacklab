/* OUTCOMES=1 in the build: the network also learns how likely each outcome is, and not only the average (PLAN.md, "The spread of outcomes in Endless").
   The outcome of a board: the Tetrises made until play is stopped, where each piece has a chance of 1-DISCOUNT to be the last, or that the player dies first.
   Its mean is just what the value learns, and the chance to die is just what the risk learns. So a board's outcomes follow from those of the seven boards it can
   lead to, by the slow copy, exactly as its value does. The extra output never picks a move. It only shapes the layers it shares, by OUTCOME_WEIGHT (environment). */
enum {Most15=15,Dies=16,Fates=17}; // 0 to 14 Tetrises, 15 or more, dying
typedef struct {float w[D+1][Fates];} FateHead;
static struct {FateHead net,target,m,v;} fate;
static float fated[N][Fates],fateWeight=0;
static double fateLoss,fatePull,fateOwn;static long fateSeen; // for the log
static void fateOdds(const FateHead *f,const float *h,float *p){
 float z[Fates],top=-INFINITY,sum=0;for(int k=0;k<Fates;k++)z[k]=f->w[D][k];
 for(int j=0;j<D;j++)
#pragma omp simd
  for(int k=0;k<Fates;k++)z[k]+=h[j]*f->w[j][k];
 for(int k=0;k<Fates;k++)if(z[k]>top)top=z[k];
 for(int k=0;k<Fates;k++)sum+=p[k]=expf(z[k]-top);
 for(int k=0;k<Fates;k++)p[k]/=sum;
}
static void fateFrom(const Board *b,const Board *next,float *to){ // from where the player puts each of the seven pieces
 float all[Fates]={0};
 for(int q=0;q<7;q++){
  if(next[q].finished){all[Dies]++;continue;}
  Cache c;float p[Fates];cached(next+q,&s.target,&c);fateOdds(&fate.target,c.sum,p);
  int t=next[q].linesCleared-b->linesCleared==4;all[Dies]+=p[Dies];
  for(int k=0;k<=Most15;k++)all[k+t>Most15?Most15:k+t]+=p[k];
 }
 for(int k=0;k<Fates;k++)to[k]=DISCOUNT/7*all[k];
 to[0]+=1-DISCOUNT;
}
// One board's gradient, just before its backBoth: the head's own into g, the shared layers' into pull. Returns the loss above the target's own spread.
static double fateTeach(const Cache *c,const float *t,FateHead *g){
 float p[Fates],d[Fates];double loss=0;fateOdds(&fate.net,c->sum,p);
 for(int k=0;k<Fates;k++){d[k]=p[k]-t[k];if(t[k]>0)loss+=t[k]*log(t[k]/fmaxf(p[k],1e-30f));}
 for(int j=0;j<=D;j++){float x=j<D?c->sum[j]:1,a=0;for(int k=0;k<Fates;k++){g->w[j][k]+=d[k]*x;a+=d[k]*fate.net.w[j][k];}if(j<D)pull[j]=fateWeight*a;}
 return loss;
}
static void fateStep(FateHead *g){float *x=(float*)&fate.net,*m=(float*)&fate.m,*v=(float*)&fate.v,*d=(float*)g;for(int i=0;i<(int)(sizeof *g/sizeof *x);i++)step(x+i,m+i,v+i,d[i]);}
static void fateFollow(void){float *x=(float*)&fate.net,*y=(float*)&fate.target;for(int i=0;i<(int)(sizeof(FateHead)/sizeof *x);i++)y[i]+=FOLLOW*(x[i]-y[i]);}
