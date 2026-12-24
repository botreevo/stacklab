/* How much win chance the player that plays to win gives away: PLAN.md, "How much more is there in playing to win?"
   winroom NET OWN RULE FORECAST STARTS FIRST N      starts as for goal split, the same pieces for both sides, environment as there
   It plays each deal against the rival. At a share EVERY of its moves, picked beforehand, the candidates are its own landing, up to three others
   whose chance to win, one piece ahead, is within MARGIN of it. Each is played on for WITHIN pieces, the same pieces for all, by this player
   without search against the rival without search, and is worth the chance to win after them, less this side's luck on the way. Up to K playouts
   a landing choose (those far behind are dropped), with the gap one piece ahead counting as TRUSTED playouts. Then SCORE new ones score the one chosen, its own and the
   landing of the rival's player (ALL=1: every candidate), over WITHIN pieces and on to LATER. Lines: a candidate each. gap: one piece ahead, against its own landing. */
#define main goal_main
#include "goal.c"
#undef main
#ifdef INSIDE // included by winfit.c
#define main winroom_main
#endif
enum {Cands=5,Batch=32,Span=400};
static double env(const char *n,double d){return getenv(n)?atof(getenv(n)):d;}
static uint32_t mix(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^x>>16;}
/* The best reply to each piece, and its chance to win, with the rival standing at y. */
static float replies(const Side *x,const Side *y,float *v,Side *to,int turn){
 float w[Made][Most],sum=0;weigh(x,y,w);
 for(int q=0;q<7;q++){Side a=*x;
  if(done(x))v[q]=w[0][0];
  else{Board c[MAXC];int mean,n=choices(&x->b,q,c),best=choose(&x->b,x->end,w,c,n,v+q,&mean);if(best<0){a.b.finished=1;v[q]=w[0][0];}else landed(&a,c+best,turn);}
  sum+=v[q];if(to)to[q]=a;}
 return sum/7;
}
static Side path[Span+1];static int drawn[Span+1]; // the rival's boards and the pieces of the playout in hand
static void rivalOn(const Side *y,uint32_t seed,int pieces,int turn){
 Pieces r={seed};path[0]=*y;for(int i=0;i<pieces;i++){drawn[i]=nextPiece(&r);path[i+1]=path[i];if(i<pieces-1)place(path+i+1,drawn[i],turn+1+i);}
}
static double playOn(Side x,int pieces,int turn,int early,double *then){ // then: its worth after `early` pieces
 double luck=0;trained=1;
 for(int i=0;;i++){float v[7];Side to[7];double mean=replies(&x,path+i,v,to,turn+1+i);if(i==early-1&&then)*then=mean-luck;if(i==pieces-1)return mean-luck;luck+=v[drawn[i]]-mean;x=to[drawn[i]];}
}
int main(int argc,char **argv){
 assert(argc==8);int K=env("K",128),score=env("SCORE",128),span=env("WITHIN",10),later=env("LATER",30),all=env("ALL",0),every=env("EVERY",10);double margin=env("MARGIN",.01),trusted=env("TRUSTED",32),drop=env("DROP",2.5);
 assert(span<=later&&span<=Span&&later<=Span);openPoints(argv[1],argv[2]);
 FILE *f=fopen(argv[3],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1);readRest(f,&told.target);fclose(f);build(&s.target,&slow);tellAll();
 rivalOpen(getenv("SEARCH_RIVAL"));rivals=searching=1;wide=-1;setenv("PRICE",getenv("MINE_PRICE"),1);mineOpen(argv[1]);mineMiss(spread,bias);mineJudge(judge);openTotal(argv[4]);
 f=fopen(argv[5],"rb");Record r[2];int first=atoi(argv[6]),count=atoi(argv[7]);assert(f&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));
 static Side them[Longest+1];static int piece[Longest+1];double took[2]={0};
 printf("start,moves,turn,tetrises,rival_tetrises,lines,rival_lines,chance,cand,own,tetris,gap,cleared,height,k,mean,chosen,scored,gain,gain_se,gain_later,gain_later_se\n");
 for(int d=0;d<count&&fread(r,sizeof *r,2,f)==2;d++){
  Pieces rng={r[0].game};Side x=them[0]=(Side){boardOf(r[0].rows),r[0].lines,r[0].points/Unit,0};int ends=0,moves=0;double t0=now();
  for(int t=1;t<=Longest;t++)piece[t]=nextPiece(&rng);
  while(!done(them+ends)){assert(ends<Longest);them[ends+1]=them[ends];moveRival(them+ends+1,piece[ends+1],ends+1);ends++;}
  static struct {Side x;int turn;Side own;} at[Longest];int picked=0;
  for(int t=1;!done(&x);t++){assert(t<=Longest);Side b=x;moveSide(&x,piece[t],t,1,THEM(t-1));moves++;if(mix(r[0].game*7919u+t)%every==0){at[picked].x=b;at[picked].turn=t;at[picked++].own=x;}}
  took[0]+=now()-t0;t0=now();
  if(!picked)printf("%d,%d,0,,,,,,,,,,,,,,,,,,,\n",first+d,moves);
  for(int p=0;p<picked;p++){
   int t=at[p].turn,k=1;const Side *y=THEM(t);Side c[Cands]={at[p].own},from=at[p].x;float gap[Cands]={0},v[7],best[MAXC];int tet=0;Board a[MAXC];int n=choices(&from.b,piece[t],a);
   trained=1;float own=replies(c,y,v,0,t+1),chance=own;
   for(int i=0;i<n;i++){Side z=from;landed(&z,a+i,t);best[i]=!memcmp(a[i].rows,c[0].b.rows,sizeof a->rows)?-INFINITY:replies(&z,y,v,0,t+1)-own;}
   Side z=from;moveRival(&z,piece[t],t);
   while(k<Cands-1&&n){int m=0;for(int i=0;i<n;i++)if(best[i]>best[m])m=i;if(!(best[m]>-margin))break;c[k]=from;landed(c+k,a+m,t);gap[k++]=best[m];best[m]=-INFINITY;}
   if(memcmp(z.b.rows,c[0].b.rows,sizeof z.b.rows)){for(int i=1;i<k;i++)if(!memcmp(z.b.rows,c[i].b.rows,sizeof z.b.rows))tet=i;if(!tet){c[k]=z;gap[k]=replies(&z,y,v,0,t+1)-own;tet=k++;}}
   double m[Cands]={0},q[Cands]={0},s2m[Cands]={0},s2q[Cands]={0},lm[Cands]={0},lq[Cands]={0};int in[Cands],done1[Cands]={0},alive=k,top=0,scored=0;for(int i=0;i<k;i++)in[i]=1;if(tet&&!all&&!(gap[tet]>-margin)){in[tet]=0;alive--;} // that landing is only scored
   uint32_t base=mix(r[0].game+t*2654435761u);
   if(k>1){
    for(int g=0;g<K&&alive>1;g+=Batch){
     for(int j=0;j<Batch;j++){rivalOn(y,mix(base+g+j),span,t);double u[Cands];for(int i=0;i<k;i++)if(in[i])u[i]=playOn(c[i],span,t,0,0);
      for(int i=0;i<k;i++)if(in[i]){double e=u[i]-(in[0]?u[0]:0);m[i]+=u[i];q[i]+=e*e;s2m[i]+=e;done1[i]++;}}
     top=-1;for(int i=0;i<k;i++)if(in[i]&&(top<0||(m[i]+trusted*fmin(0,gap[i]))/done1[i]>(m[top]+trusted*fmin(0,gap[top]))/done1[top]))top=i;
     for(int i=0;i<k;i++)if(in[i]&&i&&i!=top&&in[0]){double w=s2m[i]/done1[i],se=sqrt((q[i]/done1[i]-w*w)/done1[i]),lead=(m[top]-m[i])/done1[i];if(lead>drop*se&&lead>drop*.04/sqrt(done1[i]))in[i]=0,alive--;}
    }
    for(int i=0;i<k;i++)if(all||i==0||i==tet||i==top)scored|=1<<i;
    if(scored==1)scored=0;
    for(int i=0;i<k;i++)s2m[i]=s2q[i]=0;
    if(scored)for(int j=0;j<score;j++){rivalOn(y,mix(~base+j*2u),later,t);double u[Cands],z[Cands];for(int i=0;i<k;i++)if(scored>>i&1){u[i]=playOn(c[i],later,t,span,z+i);double e=z[i]-z[0],l=u[i]-u[0];s2m[i]+=e;s2q[i]+=e*e;lm[i]+=l;lq[i]+=l*l;}}
    for(int i=0;i<k;i++){
     double l=scored>>i&1?lm[i]/score:0,ls=scored>>i&1?sqrt(fmax(0,lq[i]/score-l*l)/score):0,e=scored>>i&1?s2m[i]/score:0,es=scored>>i&1?sqrt(fmax(0,s2q[i]/score-e*e)/score):0;
     printf("%d,%d,%d,%d,%d,%d,%d,%.4f,%d,%d,%d,%.5f,%d,%d,%d,%.5f,%d,%d,%.5f,%.5f,%.5f,%.5f\n",first+d,moves,t,from.count,THEM(t-1)->count,from.end-from.b.linesCleared,THEM(t-1)->end-THEM(t-1)->b.linesCleared,chance,i,i==0,i==tet&&tet,gap[i],
      c[i].b.linesCleared-from.b.linesCleared,height(&c[i].b),done1[i],done1[i]?m[i]/done1[i]:0,i==top,scored>>i&1,e,es,l,ls);
    }
   }else printf("%d,%d,%d,%d,%d,%d,%d,%.4f,0,1,0,0,,,0,,1,0,0,0,0,0\n",first+d,moves,t,from.count,THEM(t-1)->count,from.end-from.b.linesCleared,THEM(t-1)->end-THEM(t-1)->b.linesCleared,chance);
  }
  took[1]+=now()-t0;
 }
 fprintf(stderr,"seconds: games %.1f, playouts %.1f\n",took[0],took[1]);
}
