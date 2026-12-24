// Adaptive search: one dial, the price of time in points per microsecond. Every placement starts with its
// greedy value. The search then repeatedly picks the placement whose value it is most worth looking into
// one level deeper, judged by the expected improvement in the final choice per microsecond, and stops
// when nothing is worth the price. Included by race.c. The fitted model is made by tools/adaptive.py from recorded positions:
// how far a deeper look moves a value (spread, by stack height and pieces left), by how much on average
// (shift), what it costs, and the expected gain g(t) = E max(0, z - t) for a gap of t spreads.
enum {Levels=3,Bands=12,Gains=121}; // gains at t = 0, .1, ... 12
static struct {int levels;float spread[Levels][Bands],shift[Levels][Bands],cost[Levels][Bands],prior[Levels],gain[Levels][Gains];} fitted;
static float price;static long looks[Levels];
static void adaptiveSetup(void){
 FILE *f=fopen(getenv("ADAPT"),"r");assert(f&&getenv("PRICE"));price=atof(getenv("PRICE"));
 assert(fscanf(f,"%d",&fitted.levels)==1&&fitted.levels>0&&fitted.levels<=Levels);
 for(int d=0;d<fitted.levels;d++){
  float *part[]={fitted.spread[d],fitted.shift[d],fitted.cost[d],fitted.prior+d,fitted.gain[d]};int n[]={Bands,Bands,Bands,1,Gains};
  for(int k=0;k<5;k++)for(int i=0;i<n[k];i++)assert(fscanf(f,"%f",part[k]+i)==1);
 }
 fclose(f);
}
static float expectedGain(int d,float gap,float spread){
 float t=gap/spread*10;int i=t;if(i>=Gains-1)return 0;
 return spread*(fitted.gain[d][i]+(t-i)*(fitted.gain[d][i+1]-fitted.gain[d][i]));
}
#if defined AIM || ROOTED // ROOTED=1 keeps this without changing the search
static struct {int n,best,depth[MAXC];float score[MAXC],one[MAXC];Board a[MAXC];} rooted; // what the last search thought of each landing; one: its value one piece ahead, if it looked
#endif
static Board adaptive(Board b,int piece,int h){
 Board a[MAXC];float value[MAXC],score[MAXC];int order[1],depth[MAXC]={0},n;
 ranked(&b,piece,h-1,a,value,order,1,0,1);n=landings;if(!n){b.finished=1;return b;}
#ifdef AIM
 float extra[MAXC];extras(a,n,h-1,extra);
#else
 static const float extra[MAXC];
#endif
 int tall=maxHeight(&b),band=(tall>=4)+(tall>=8)+(tall>=11);band=band*3+(h>=12)+(h>=60);
 float moved[Levels]={0};int seen[Levels]={0},best=0;
 for(;;){
  // Bring values from different depths onto one footing before comparing them.
  float later[Levels+1]={0};
  for(int d=fitted.levels-1;d>=0;d--)
   later[d]=later[d+1]+(fitted.prior[d]*fitted.shift[d][band]+moved[d])/(fitted.prior[d]+seen[d]);
  int second=-1,pick=-1;best=0;
  for(int i=0;i<n;i++){score[i]=value[i]+later[depth[i]]+extra[i];if(score[i]>score[best])best=i;}
  for(int i=0;i<n;i++)if(i!=best&&(second<0||score[i]>score[second]))second=i;
  if(second<0)break;
  float top=price;
  for(int i=0;i<n;i++){
   int d=depth[i];if(d>=fitted.levels)continue;
   float r=expectedGain(d,i==best?score[best]-score[second]:score[best]-score[i],fitted.spread[d][band])/fitted.cost[d][band];
   if(r>top){top=r;pick=i;}
  }
  if(pick<0)break;
  int d=depth[pick];float v=(a[pick].score-b.score)+ahead(a[pick],h-1,d);
  moved[d]+=v-value[pick];seen[d]++;looks[d]++;value[pick]=v;depth[pick]++;
#if defined AIM || ROOTED
  if(!d)rooted.one[pick]=v;
#endif
 }
#if defined AIM || ROOTED
 rooted.n=n;rooted.best=best;memcpy(rooted.a,a,n*sizeof *a);memcpy(rooted.score,score,n*sizeof *score);memcpy(rooted.depth,depth,n*sizeof *depth);
#endif
 return a[best];
}
