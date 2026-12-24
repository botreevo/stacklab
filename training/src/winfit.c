/* Teaching the correction for playing to win by playouts: PLAN.md, "Can the win network learn from its close calls?"
   winfit labels NET OWN RULE FORECAST STARTS FIRST N OUT     its games against the rival: at one move in EVERY, and all with under LATE lines left, the candidates of winroom.c, each played on K times
   winfit gate   NET OWN RULE FORECAST STARTS FIRST N NEW     its games again: wherever the player with the correction NEW lands elsewhere, both landings played on SCORE times by RULE's player
   winfit fit    NET OWN RULE OUT SEED EPOCHS HELD LABELS...  from RULE; the last HELD files are only looked at
   winfit score  NET OWN RULE NEW LABELS...    how well both corrections agree with the playouts
   Environment as for winroom. The first two need the searchers, and `fit` has none of their settings. */
/* Built with LEAVES=1 (winteach) a label is one board, a position the replies to one piece on one board, and the teacher the search's own opinion:
   PLAN.md, "Teaching the win player its own search's opinion".
     winteach teach NET OWN RULE FORECAST STARTS FIRST N OUT     its games; at one move in EVERY, GROUPS positions. worth: a look one piece further, gap: two
     fit and score as above. TEACH=2 fits to gap, not worth. Held positions are always judged by gap. */
#ifndef LEAVES
#define LEAVES 7
#endif
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#define INSIDE
#include "winroom.c"
#undef main
#ifdef PLAYING // included by winplay.c
#define main winfit_main
#endif
typedef struct {uint16_t rows[20];int16_t lines,made;} Leaf; // lines: still to clear, 0 when the game is over
typedef struct {int start,turn;uint8_t cand,of,lead,k;float worth,gap,w[2][Most];Leaf leaf[LEAVES];} Label; // lead: Tetrises ahead + 100
static void readRule(const char *path){FILE *f=fopen(path,"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1);readRest(f,&told.target);fclose(f);}
static void useRule(const Net *n,const Told *t){s.target=*n;told.target=*t;cacheAt=0;build(&s.target,&slow);tellAll();}
static Side them[Longest+1];static int piece[Longest+1],ends;
static struct {Side x,own;} path_[Longest+1];static int steps;
static void game(const Record *r){ // the rival's game, then this side's
 Pieces rng={r->game};Side x=them[0]=(Side){boardOf(r->rows),r->lines,r->points/Unit,0};ends=0;steps=0;
 for(int t=1;t<=Longest;t++)piece[t]=nextPiece(&rng);
 while(!done(them+ends)){assert(ends<Longest);them[ends+1]=them[ends];moveRival(them+ends+1,piece[ends+1],ends+1);ends++;}
 for(int t=1;!done(&x);t++){assert(t<=Longest);path_[t].x=x;moveSide(&x,piece[t],t,1,THEM(t-1));path_[t].own=x;steps=t;}
}
/* As playOn(), looking with C only at the TOP landings that are best without it. */
static int top=6;static long looks,kept; // CHECKED=1 counts how often the full look agrees
static float quick(const Side *x,const Side *y,float *v,Side *to,int turn){
 float w[Made][Most],sum=0;weigh(x,y,w);if(done(x)){for(int q=0;q<7;q++){v[q]=w[0][0];to[q]=*x;}return w[0][0];}
 for(int q=0;q<7;q++){
  Board c[MAXC];int n=choices(&x->b,q,c);float e[MAXC],p[MAXC];to[q]=*x;if(!n){to[q].b.finished=1;sum+=v[q]=w[0][0];continue;}
  trained=0;for(int i=0;i<n;i++){int lines=x->end-c[i].linesCleared,got=c[i].score-x->b.score;e[i]=c[i].finished||lines<=0?0:forecast(c+i,lines)+bias[c[i].horizon];p[i]=reachAll(c+i,lines,w[got/Unit],e[i])+TIE*(got+e[i]);}
  trained=1;int best=0;float most=-INFINITY,chance=0;
  for(int k=0;k<top&&k<n;k++){int m=0;for(int i=0;i<n;i++)if(p[i]>p[m])m=i;int got=c[m].score-x->b.score;float r=reachAll(c+m,x->end-c[m].linesCleared,w[got/Unit],e[m]),u=r+TIE*(got+e[m]);p[m]=-INFINITY;if(u>most){most=u;best=m;chance=r;}}
  sum+=v[q]=chance;landed(to+q,c+best,turn);
 }
 return sum/7;
}
static double playQuick(Side x,int pieces,int turn,int early,double *then){
 double luck=0;trained=1;
 for(int i=0;;i++){float v[7];Side to[7];double mean=quick(&x,path+i,v,to,turn+1+i);if(i==early-1&&then)*then=mean-luck;if(i==pieces-1)return mean-luck;
  if(getenv("CHECKED")){float u[7];Side t2[7];replies(&x,path+i,u,t2,turn+1+i);for(int q=0;q<7;q++){looks++;kept+=!memcmp(t2[q].b.rows,to[q].b.rows,sizeof t2[q].b.rows);}}
  luck+=v[drawn[i]]-mean;x=to[drawn[i]];}
}
#if LEAVES==7
static void labels(const char *starts,int first,int count,const char *out){
 top=env("TOP",6);int late=env("LATE",30),K=env("K",12),span=env("WITHIN",10),every=env("EVERY",3);double margin=env("MARGIN",.01);long made=0;double took[2]={0};
 FILE *f=fopen(starts,"rb"),*o=fopen(out,"wb");Record r[2];assert(f&&o&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));
 for(int d=0;d<count&&fread(r,sizeof *r,2,f)==2;d++){
  double t0=now();game(r);took[0]+=now()-t0;t0=now();
  for(int t=1;t<=steps;t++)if(mix(r[0].game*7919u+t)%every==0||path_[t].x.end-path_[t].x.b.linesCleared<late){
   const Side *y=THEM(t);Side c[Cands]={path_[t].own},from=path_[t].x,to[Cands][7];float gap[Cands]={0},v[7],best[MAXC];Board a[MAXC];int k=1,n=choices(&from.b,piece[t],a);if(!n)continue;
   trained=1;float own=replies(c,y,v,0,t+1);
   for(int i=0;i<n;i++){Side z=from;landed(&z,a+i,t);best[i]=!memcmp(a[i].rows,c[0].b.rows,sizeof a->rows)?-INFINITY:replies(&z,y,v,0,t+1)-own;}
   while(k<Cands-1){int m=0;for(int i=0;i<n;i++)if(best[i]>best[m])m=i;if(!(best[m]>-margin))break;c[k]=from;landed(c+k,a+m,t);gap[k++]=best[m];best[m]=-INFINITY;}
   if(k<2)continue;
   double m[Cands]={0};uint32_t base=mix(r[0].game+t*2654435761u);
   for(int j=0;j<K;j++){rivalOn(y,mix(base+j),span,t);for(int i=0;i<k;i++)m[i]+=playQuick(c[i],span,t,0,0)/K;}
   for(int i=0;i<k;i++){
    float w[Made][Most];trained=1;replies(c+i,y,v,to[i],t+1);weigh(c+i,y,w);
    Label l={first+d,t,i,k,100+from.count-THEM(t-1)->count,K,m[i],gap[i]};memcpy(l.w,w,sizeof l.w);
    for(int q=0;q<7;q++){Side *z=to[i]+q;l.leaf[q].made=done(c+i)?0:z->count-c[i].count;l.leaf[q].lines=done(z)?0:z->end-z->b.linesCleared;memcpy(l.leaf[q].rows,z->b.rows,sizeof l.leaf[q].rows);}
    assert(fwrite(&l,sizeof l,1,o)==1);
   }
   made++;
  }
  took[1]+=now()-t0;
 }
 assert(!fclose(o));fprintf(stderr,"%ld positions; seconds: games %.1f, playouts %.1f\n",made,took[0],took[1]);if(looks)fprintf(stderr,"same landing %.2f%%\n",100.*kept/looks);
}
#else
int mineTeach(const void*,int,int,const float (*)[Most],int,int,int,uint32_t*,void*,int*,float*,float*,float*);
static void labels(const char *starts,int first,int count,const char *out){
 int every=env("EVERY",3),groups=env("GROUPS",4),narrow=env("NARROW",5);long made=0,boards=0;double took[2]={0};
 FILE *f=fopen(starts,"rb"),*o=fopen(out,"wb");Record r[2];assert(f&&o&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));
 for(int d=0;d<count&&fread(r,sizeof *r,2,f)==2;d++){
  double t0=now();game(r);took[0]+=now()-t0;t0=now();
  for(int t=1;t<=steps;t++)if(mix(r[0].game*7919u+t)%every==0)for(int g=0;g<groups;g++){
   uint32_t rnd=mix(r[0].game+t*2654435761u+g*7u);int deep=rnd%20;deep=deep<3?0:deep<12?1:2;
   const Side *x=&path_[t].x,*y=THEM(t-1);float w[Made][Most],own[Cands],one[Cands],two[Cands];int count_[Cands];Board b[Cands];trained=1;weigh(x,y,w);
   int n=mineTeach(&x->b,piece[t],x->end,w,deep,Cands,narrow,&rnd,b,count_,own,one,two);if(n<2)continue;
   for(int i=0;i<n;i++){
    Label l={first+d,t,i,n,100+x->count-y->count,deep,one[i],two[i]};memcpy(l.w[0],w[count_[i]<Made?count_[i]:Made-1],sizeof l.w[0]);int lines=x->end-b[i].linesCleared;
    l.leaf[0].made=0;l.leaf[0].lines=b[i].finished||lines<0?0:lines;memcpy(l.leaf[0].rows,b[i].rows,sizeof l.leaf[0].rows);assert(fwrite(&l,sizeof l,1,o)==1);boards++;
   }
   made++;
  }
  took[1]+=now()-t0;
 }
 assert(!fclose(o));fprintf(stderr,"%ld positions, %ld boards; seconds: games %.1f, labels %.1f\n",made,boards,took[0],took[1]);
}
#endif
static void gate(const char *starts,int first,int count,const char *new){
 static Net a,b;static Told ta,tb;a=s.target;ta=told.target;readRule(new);b=s.target;tb=told.target;int two=getenv("SECOND")!=0; // then the player is the average of NEW and SECOND
 if(two){FILE *f=fopen(getenv("SECOND"),"rb");assert(f&&fread(&second,sizeof(Net),1,f)==1);readRest(f,&secondTold);fclose(f);build(&second,&secondTable);cacheAt=3;tabulate(&second,&secondTable);cacheAt=0;}
 useRule(&a,&ta);
 int score=env("SCORE",128),span=env("WITHIN",10),later=env("LATER",30);FILE *f=fopen(starts,"rb");Record r[2];assert(f&&!fseek(f,first*2L*sizeof(Record),SEEK_SET));double took[2]={0};long asked=0;
 printf("start,moves,turn,tetrises,rival_tetrises,lines,chance,cleared,new_cleared,height,new_height,gain,gain_se,gain_later,gain_later_se\n");
 for(int d=0;d<count&&fread(r,sizeof *r,2,f)==2;d++){
  game(r);static Side other[Longest+1];useRule(&b,&tb);pair=two;double t0=now();
  for(int t=1;t<=steps;t++){other[t]=path_[t].x;moveSide(other+t,piece[t],t,1,THEM(t-1));}
  took[1]+=now()-t0;pair=0;useRule(&a,&ta);t0=now();for(int t=1;t<=steps;t++){Side z=path_[t].x;moveSide(&z,piece[t],t,1,THEM(t-1));assert(alike(&z,&path_[t].own));}took[0]+=now()-t0;asked+=steps;
  printf("%d,%d,0,,,,,,,,,,,,\n",first+d,steps);
  for(int t=1;t<=steps;t++)if(memcmp(other[t].b.rows,path_[t].own.b.rows,sizeof other[t].b.rows)){
   const Side *x=&path_[t].x,*o=&path_[t].own,*n=other+t,*y=THEM(t);double e=0,ee=0,l=0,ll=0;uint32_t base=mix(r[0].game+t*2654435761u);float v[7];
   for(int j=0;j<score;j++){rivalOn(y,mix(~base+j*2u),later,t);double z[2],u=playQuick(*n,later,t,span,z)-playQuick(*o,later,t,span,z+1);z[0]-=z[1];e+=z[0];ee+=z[0]*z[0];l+=u;ll+=u*u;}
   e/=score;l/=score;trained=1;
   printf("%d,%d,%d,%d,%d,%d,%.4f,%d,%d,%d,%d,%.5f,%.5f,%.5f,%.5f\n",first+d,steps,t,x->count,THEM(t-1)->count,x->end-x->b.linesCleared,replies(o,y,v,0,t+1),o->b.linesCleared-x->b.linesCleared,n->b.linesCleared-x->b.linesCleared,height(&o->b),height(&n->b),e,sqrt(fmax(0,ee/score-e*e)/score),l,sqrt(fmax(0,ll/score-l*l)/score));
  }
 }
 fprintf(stderr,"ms a move %.3f, new %.3f\n",1e3*took[0]/asked,1e3*took[1]/asked);
}
// ---------------- the fit ----------------
/* One leaf's value and, with grad, the loss's gradient for it sent back. As reachAll() without its shortcuts for play. */
static struct {int n;float gap[Most],w[Most],sure;int pieces,lines;} *terms; // sure: what doesn't depend on C
static Board leafBoard(const Leaf *l){Board b=boardOf(l->rows);b.horizon=piecesLeft(&b,l->lines);return b;}
static void termsOf(const Label *l,int q,int at){
 const Leaf *z=l->leaf+q;const float *w=l->w[z->made>1?1:z->made<0?0:z->made];terms[at].n=0;terms[at].sure=w[0];if(z->lines<=0)return;
 Board b=leafBoard(z);terms[at].pieces=b.horizon;terms[at].lines=z->lines;float e=forecast(&b,z->lines)+bias[b.horizon];int most=(z->lines+3)/4;
 for(int n=1;n<=most&&n<Most;n++)if(w[n]){float gap=(n*Unit-Unit/2-e)/spread[b.horizon],p=sigmoid(odds(gap));if(fabsf(w[n])*p*(1-p)<skip)terms[at].sure+=w[n]*p;else{int k=terms[at].n++;terms[at].gap[k]=gap;terms[at].w[k]=w[n];}}
}
static void below(const Base *z,Cache *c,float *dh,Net *g,Table *dt,const Board *b){ // backSum() under the hidden layer: dh is for its input
 float dx[F]={0};(void)z;
 for(int i=0;i<F;i++)mul(1,D,1,c->x+i,dh,g->dense[i]);
 mul(D,F,1,dh,(const float*)(transposed.dense+0),dx);for(int i=0;i<Spatial;i++)dx[i]*=c->x[i]>0?1:LEAK;
 for(int i=0;i<18*R;i++)g->rows[10*H][i%R]+=dx[i];
 for(int x=0;x<Columns;x++)for(int i=0;i<C;i++)g->cols[18*H][i]+=dx[18*R+x*C+i];
 float cells[18][10*H],columns[10][18*H];look(b,&online,cells,columns);
 for(int i=0;i<10*H;i++)mul(18,R,10*H,(const float*)cells+i,dx,g->rows[i]);
 for(int i=0;i<18*H;i++)mul(10,C,18*H,(const float*)columns+i,dx+18*R,g->cols[i]);
 memset(cells,0,sizeof cells);memset(columns,0,sizeof columns);
 for(int y=0;y<18;y++)mul(R,10*H,1,dx+y*R,(const float*)(transposed.rows+0),cells[y]);
 for(int x=0;x<10;x++)mul(C,18*H,1,dx+18*R+x*C,(const float*)(transposed.cols+0),columns[x]);
 for(int y=0;y<18;y++)for(int x=0;x<10;x++){float *w=dt->t[window(b,y,x)];for(int k=0;k<H;k++)w[k]+=cells[y][x*H+k]+columns[x][y*H+k];}
}
typedef struct {Board b;Base z;Cache c;float p[Most];int at;} Work; // z.h without the need's share
static float value(const Leaf *l,int at,Work *k){
 float v=terms[at].sure;k->at=at;if(!terms[at].n)return v;k->b=leafBoard(l);prepare(&k->b,&s.net,&online,&k->z,&k->c);
 for(int i=0;i<terms[at].n;i++){float x[D],t[K];memcpy(x,k->z.h,sizeof x);tell(terms[at].gap[i],t);if(lined)tellLines(terms[at].lines,t+Gap);else memset(t+Gap,0,(K-Gap)*sizeof *t);mul(K,D,1,t,(const float*)told.net.cond,x);Cache c;finish(&s.net,x,&c);v+=terms[at].w[i]*(k->p[i]=sigmoid(odds(terms[at].gap[i])+logit(&s.net,&c)));}
 return v;
}
static void send(Work *k,float d,Net *g,Told *tg,Table *dt){ // d: the loss's gradient for this leaf's value
 int at=k->at;if(!terms[at].n)return;float all[D]={0};
 for(int i=0;i<terms[at].n;i++){
  float x[D],t[K],dh[D],db[D],e=d*terms[at].w[i]*k->p[i]*(1-k->p[i]);memcpy(x,k->z.h,sizeof x);tell(terms[at].gap[i],t);if(lined)tellLines(terms[at].lines,t+Gap);else memset(t+Gap,0,(K-Gap)*sizeof *t);mul(K,D,1,t,(const float*)told.net.cond,x);Cache c;finish(&s.net,x,&c);
  g->win[D]+=e;for(int j=0;j<D;j++){g->win[j]+=e*c.sum[j];dh[j]=e*s.net.win[j];db[j]=dh[j]*deriv(c.branch[j]);g->residual[D][j]+=db[j];}
  mul(D,D,1,db,(const float*)(transposed.residual+0),dh);for(int j=0;j<D;j++){dh[j]*=deriv(c.h[j]);all[j]+=dh[j];}
  for(int j=0;j<D;j++)mul(1,D,1,c.h+j,db,g->residual[j]);for(int a=0;a<K;a++)if(t[a])mul(1,D,1,t+a,dh,tg->cond[a]);
 }
 below(&k->z,&k->c,all,g,dt,&k->b);
}
enum {Slots=2};
static Label *all;static long labelled,*from;static long places,held; // from: each position's first label; the last `held` positions are never fitted
static double offset=.02,near=0; // near: in points. A reply counts 1 / (1 + (g / near)^2), g being how far the teacher puts it below the best. 0: all alike
static double loss1(long p,Work *k,float *v,float *d){ // the loss of a position in points squared, its candidates' values and the gradient for each
 const Label *l=all+from[p];int n=l->of;double mean=0,sum=0,w[Cands],most=-INFINITY,total=0;static int slot;long first=(long)(slot=(slot+1)%Slots)*Cands*LEAVES;
 for(int i=0;i<n;i++){v[i]=0;if(l[i].worth>most)most=l[i].worth;for(int q=0;q<LEAVES;q++){termsOf(l+i,q,first+i*LEAVES+q);v[i]+=value(l[i].leaf+q,first+i*LEAVES+q,k+i*LEAVES+q)/LEAVES;}}
 for(int i=0;i<n;i++){double g=100*(most-l[i].worth);total+=w[i]=near?1/(1+g*g/near/near):1;}
 for(int i=0;i<n;i++)mean+=w[i]*(v[i]-l[i].worth)/total;
 for(int i=0;i<n;i++){double e=v[i]-l[i].worth-mean;d[i]=2e4*w[i]*(e+offset*mean);sum+=1e4*w[i]*(e*e+offset*mean*mean);}
 return sum;
}
static float (*was)[Cands]; // the starting network's values of the held positions
static void looked(int epoch,double fitted){
 double nearest=near;near=0;double raw=0,old=0,new=0,gain=0,g2=0,level1=0;long n=0,moved=0;static Work k[Cands*LEAVES];
 for(long p=places-held;p<places;p++){
  const Label *l=all+from[p];float v[Cands],d[Cands];loss1(p,k,v,d);float *o=was[p-places+held];if(epoch==0)memcpy(o,v,sizeof v);int a=0,b=0;
  for(int i=0;i<l->of;i++){if(o[i]>o[a])a=i;if(v[i]>v[b])b=i;if(i){double y=l[i].worth-l->worth,e=o[i]-o[0]-y,f=v[i]-v[0]-y;raw+=y*y;old+=e*e;new+=f*f;n++;}}
  level1+=(v[0]-l->worth);double x=l[b].worth-l[a].worth;gain+=x;g2+=x*x;moved+=a!=b;
 }
 double m=gain/held;printf("%d,%.4f,%.4f,%.4f,%.4f,%.3f,%.4f,%.4f,%.3f\n",epoch,fitted,1e4*raw/n,1e4*old/n,1e4*new/n,100.*moved/held,100*m,100*sqrt((g2/held-m*m)/held),100*level1/held);fflush(stdout);near=nearest;
}
static void fitAll(const char *out,unsigned seed,int epochs,int heldFiles,char **files,int n){
 if(n==1&&getenv("HELD")){ // one file, shared by the fits that run beside each other; deals from HELD on are held, and come last
  int h=open(files[0],O_RDONLY);struct stat z;assert(h>=0&&!fstat(h,&z));labelled=z.st_size/sizeof(Label);all=mmap(0,z.st_size,PROT_READ,MAP_SHARED,h,0);assert(all!=MAP_FAILED);
  long P=0;for(long i=0;i<labelled;i+=all[i].of)P++;from=malloc(P*sizeof *from);int first=atoi(getenv("HELD")),end=atoi(getenv("HELD_TO"));
  for(long i=0;i<labelled;i+=all[i].of){int in=all[i].start>=first&&all[i].start<end;assert(in||!held);held+=in;from[places++]=i;}
 }else{
 long room=0;for(int i=0;i<n;i++){FILE *f=fopen(files[i],"rb");assert(f&&!fseek(f,0,SEEK_END));room+=ftell(f)/sizeof(Label);fclose(f);}
 all=malloc(room*sizeof *all);from=malloc(room*sizeof *from);long fitted=0;
 for(int i=0;i<n;i++){FILE *f=fopen(files[i],"rb");if(i==n-heldFiles)fitted=labelled;labelled+=fread(all+labelled,sizeof *all,room-labelled,f);fclose(f);}
 assert(labelled==room);for(long i=0;i<labelled;i++)if(!all[i].cand){if(i>=fitted&&heldFiles)held++;from[places++]=i;}
 if(LEAVES==1)for(long i=0;i<labelled;i++)if(epochs<0||i>=fitted||env("TEACH",1)==2)all[i].worth=all[i].gap;
 }
 terms=malloc(Slots*Cands*LEAVES*sizeof *terms);
 was=malloc((held+1)*sizeof *was);dice.state=seed*2654435761u;s.net=s.target;told.net=told.target;build(&s.net,&online);
 offset=env("LEVEL",.02);near=env("NEAR",0);int batch=env("BATCH",32);float rate=env("LR",3e-4);long use=places-held,each=use/batch,updates=each*epochs,u=0;if(getenv("USE"))use=atol(getenv("USE")),each=use/batch,updates=each*epochs;
 fprintf(stderr,"%ld positions fitted, %ld held, %ld steps\n",use,held,updates);printf("epoch,fitted,spread,old,new,moved_pct,gain,gain_se,level\n");looked(0,0);
 if(epochs<0)return;
 long *order=malloc((use+1)*sizeof *order);for(long i=0;i<use;i++)order[i]=i;static Work k[Cands*LEAVES];memset(&meanNet,0,sizeof meanNet);double t0=now();
 for(int e=1;e<=epochs;e++){
  double sum=0;for(long i=0;i<use;i++){long j=i+(long)(uniform(&dice)*(use-i)),x=order[i];order[i]=order[j];order[j]=x;}
  for(long b=0;b<each;b++){
   static Table dt;static Net g;static Told q;memset(&dt,0,sizeof dt);memset(&g,0,sizeof g);memset(&q,0,sizeof q);
   for(int i=0;i<batch;i++){long p=order[b*batch+i];float v[Cands],d[Cands];sum+=loss1(p,k,v,d);for(int c=0;c<all[from[p]].of;c++)for(int z=0;z<LEAVES;z++)send(k+c*LEAVES+z,d[c]/LEAVES/batch,&g,&q,&dt);}
   u++;learningRate=rate*(1-(u-1.)/updates);kernelGradient(&g,&dt);update(&g);for(int j=0;j<K*D;j++)step((float*)&told.net+j,(float*)&told.m+j,(float*)&told.v+j,((float*)&q)[j]);
   s.target=s.net;told.target=told.net;average(u,updates); // the average of about the last tenth
  }
  looked(e,sum/(each*batch));
 }
 s.net=meanNet;told.net=meanTold;build(&s.net,&online);looked(epochs+1,0);save(out);fprintf(stderr,"%.0f seconds\n",now()-t0);
}
static void score(const char *new,char **files,int n){ // squared error of the gaps to its own landing, in points, and what choosing one piece ahead by NEW gains; errors over deals
 fitAll("",0,-1,n,files,n);static Work k[Cands*LEAVES];enum {Deals=20000};static double e0[Deals],e1[Deals],g[Deals],c[Deals];static int id[Deals];int m=-1,last=-1;readRule(new);s.net=s.target;told.net=told.target;build(&s.net,&online);long moved=0;double best=0;
 for(long p=0;p<places;p++){const Label *l=all+from[p];float v[Cands],d[Cands],*o=was[p];loss1(p,k,v,d);if(getenv("BOTH"))for(int i=0;i<l->of;i++)v[i]=(v[i]+o[i])/2;if(l->start!=last){m++;assert(m<Deals);id[m]=last=l->start;}int a=0,b=0,t=0;
  for(int i=0;i<l->of;i++){if(o[i]>o[a])a=i;if(v[i]>v[b])b=i;if(l[i].worth>l[t].worth)t=i;if(i){double y=l[i].worth-l->worth,e=o[i]-o[0]-y,f=v[i]-v[0]-y;e0[m]+=1e4*e*e;e1[m]+=1e4*f*f;c[m]++;}}g[m]+=100*(l[b].worth-l[a].worth);moved+=a!=b;best+=100*(l[t].worth-l[a].worth);}
 m++;double A=0,B_=0,N_=0,G=0,q=0,h=0;for(int i=0;i<m;i++)A+=e0[i],B_+=e1[i],N_+=c[i],G+=g[i];for(int i=0;i<m;i++){double u=e1[i]-e0[i]-(B_-A)/N_*c[i];q+=u*u;u=g[i]-G/m;h+=u*u;}
 fprintf(stderr,"%d deals, %ld positions: error %.4f -> %.4f, %+.4f +- %.4f; moved %.1f%%, gain a deal's sampled moves %+.3f +- %.3f points, of %.3f\n",m,places,A/N_,B_/N_,(B_-A)/N_,sqrt(q)/N_,100.*moved/places,G/m,sqrt(h/m/(m-1)),best/m);
}
static void checkGradient(char **files){ // the gradient against small steps of single weights
 char *f[]={files[0]};labelled=0;FILE *h=fopen(f[0],"rb");all=malloc(200*sizeof *all);from=malloc(200*sizeof *from);labelled=fread(all,sizeof *all,200,h);fclose(h);while(labelled&&all[labelled-1].cand!=all[labelled-1].of-1)labelled--;for(long i=0;i<labelled;i++)if(!all[i].cand)from[places++]=i;
 terms=malloc(Slots*Cands*LEAVES*sizeof *terms);s.net=s.target;told.net=told.target;build(&s.net,&online);
 static Table dt;static Net g;static Told tg;static Work k[Cands*LEAVES];float v[Cands],d[Cands];long P=places<20?places:20;
 for(long p=0;p<P;p++){loss1(p,k,v,d);for(int c=0;c<all[from[p]].of;c++)for(int z=0;z<LEAVES;z++)send(k+c*LEAVES+z,d[c]/LEAVES,&g,&tg,&dt);}kernelGradient(&g,&dt);
 struct {const char *n;float *x,*g;long size;} part[]={{"kernel",(float*)s.net.kernel,(float*)g.kernel,(Bits+1)*H},{"rows",(float*)s.net.rows,(float*)g.rows,(10*H+1)*R},{"cols",(float*)s.net.cols,(float*)g.cols,(18*H+1)*C},{"dense",(float*)s.net.dense,(float*)g.dense,F*D},{"residual",(float*)s.net.residual,(float*)g.residual,(D+1)*D},{"win",s.net.win,g.win,D+1},{"told",(float*)told.net.cond,(float*)tg.cond,K*D}};
 for(int a=0;a<7;a++){long top=0;for(int m=0;m<3;m++){top=0;for(long i=0;i<part[a].size;i++)if(fabsf(part[a].g[i])>fabsf(part[a].g[top]))top=i;float x=part[a].x[top],h=2e-3;double y[2];for(int s_=0;s_<2;s_++){part[a].x[top]=x+(s_?h:-h);build(&s.net,&online);y[s_]=0;for(long p=0;p<P;p++)y[s_]+=loss1(p,k,v,d);}
  part[a].x[top]=x;build(&s.net,&online);printf("%-9s %6ld gradient %10.4f by steps %10.4f\n",part[a].n,top,part[a].g[top],(y[1]-y[0])/(2*h));part[a].g[top]=0;}}
}
int main(int argc,char **argv){
 assert(argc>=7);openPoints(argv[2],argv[3]);readRule(argv[4]);trained=1;
 if(!strcmp(argv[1],"fit")){assert(argc>=9);fitAll(argv[5],atoi(argv[6]),atoi(argv[7]),atoi(argv[8]),argv+9,argc-9);return 0;}
 if(!strcmp(argv[1],"score")){score(argv[5],argv+6,argc-6);return 0;}
 if(!strcmp(argv[1],"check")){checkGradient(argv+6);return 0;}
 assert(argc==10);cacheAt=0;build(&s.target,&slow);tellAll();
 rivalOpen(getenv("SEARCH_RIVAL"));rivals=searching=1;wide=-1;setenv("PRICE",getenv("MINE_PRICE"),1);mineOpen(argv[2]);mineMiss(spread,bias);mineJudge(judge);openTotal(argv[5]);
 if(!strcmp(argv[1],"labels")||!strcmp(argv[1],"teach"))labels(argv[6],atoi(argv[7]),atoi(argv[8]),argv[9]);else{assert(!strcmp(argv[1],"gate"));gate(argv[6],atoi(argv[7]),atoi(argv[8]),argv[9]);}
}
