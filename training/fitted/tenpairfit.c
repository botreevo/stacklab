/* Teaches one of the app's two perfect-ten networks from boards played on, src/tenpairasks.c's by src/tenpairplays.c. PLAN.md, "Mending the app's pair with played-out lessons". After fitted/tenleaffit.c, which teaches the ends of a search's look.
     tenpairfit SEED STEPS IN.bin OUT.bin CHECKS LESSONS...     LESSONS: NAME for NAME.asks, NAME.E and NAME.C; the first CHECKS only to check by. Networks with their well on the right and the clock of 340. Built as src/endfit.c with -DCLOCK=340
   What two players made is averaged, each brought to IN's level first: over groups of a kind (short plays, whole plays) and a range of pieces to come, the ratio of what IN gives to what the player made. So only differences are taught, and curves take the level up afterwards.
   S is a group's mean value by IN. Loss of a landing: GAP x (its value / S less what it made / S, less that of its group's mean)^2, HOLD x (its move in the log)^2, LEVEL x (the group's mean move)^2. A doubted board is a group by itself: GAP x (value / S less made / S)^2, nothing held.
   SHUT, DOUBT: the weights of groups with a landing that closes the last open outer column and of doubted boards. CUT, CUTFAR: one landing's pull is cut there, for the short plays and the whole ones.
   Late boards (kind 3) weren't played on: LATE x (the move in the log)^2 keeps each where IN had it, as the other lessons say nothing of the last pieces.
   Groups of rivals where a half of a landing's short plays made over 4 S are left out: the luck taken out of those ran wild.
   RATE the highest learning rate, PER groups a step. Every EVERY steps, and at the start: the share learned of what the plays would correct on the boards to check by, their own noise taken out by their halves, by kind. SAVE=1 writes OUT.STEP then too. */
#define main goalsMain
#include "../src/goals.c"
#undef main
#include "../src/tenpairask.h"
static float setting(const char*name,float other){char*v=getenv(name);return v?atof(v):other;}
static double clocked(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
static float low(float z){return z<-8?-8:z>10?10:z;}
static Board boardOf(const Ask*q){Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(q->rows[y]>>(9-x)&1)flip(&b,y,x);b.horizon=q->left;return b;}
typedef struct{Board b;float own,half[2],plays[2][2];int kind,closes,left;}Item;typedef struct{int at,many;}Group;typedef struct{Item*x;Group*g;long n,items;}Set;
static double nets_[2][2][12],made[2][2][12];static int bandOf(int n){return n/9>11?11:n/9;}
static void*readAll(const char*name,const char*end,long size,long*n){char s[600];snprintf(s,600,"%s.%s",name,end);FILE*f=fopen(s,"rb");assert(f);fseek(f,0,SEEK_END);long k=ftell(f);rewind(f);assert(k%size==0);*n=k/size;void*p=malloc(k+1);assert(fread(p,1,k,f)==(size_t)k);fclose(f);return p;}
static void load(Set*s,const char*name){long n,m,l;Ask*q=readAll(name,"asks",sizeof*q,&n);float(*e)[2]=readAll(name,"E",8,&m),(*c)[2]=readAll(name,"C",8,&l);assert(m==n&&l==n);s->x=realloc(s->x,(s->items+n)*sizeof*s->x);s->g=realloc(s->g,(s->n+n)*sizeof*s->g);
 for(long i=0;i<n;i++){Item*x=s->x+s->items+i;*x=(Item){.b=boardOf(q+i),.kind=q[i].kind,.closes=q[i].closes,.left=q[i].left};for(int h=0;h<2;h++)x->plays[0][h]=e[i][h],x->plays[1][h]=c[i][h];if(!i||q[i].group!=q[i-1].group)s->g[s->n++]=(Group){s->items+i,1};else s->g[s->n-1].many++;}
 s->items+=n;free(q);free(e);free(c);}
static float worth(const Board*b,const Net*net,const Table*t,Cache*c){return expf(low(forward((Board*)b,net,t,c))-10);}
int main(int argc,char**argv){
 assert(argc>6);unsigned seed=atoi(argv[1]);long steps=atol(argv[2]);int checks=atoi(argv[5]);initTables();initBasis();
 float peak=setting("RATE",4e-4f),gapWeight=setting("GAP",20),hold=setting("HOLD",.1f),level=setting("LEVEL",1),weigh[4]={1,setting("SHUT",.1f),setting("DOUBT",.1f),setting("LATE",1)},cut[2]={setting("CUT",.2f),setting("CUTFAR",1)};int per=setting("PER",64),every=setting("EVERY",5000);
 FILE*f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.net,&online);static Net old;static Table before;old=s.net;before=online;
 Set sets[2]={0};for(int i=6;i<argc;i++)load(sets+(i-6<checks),argv[i]);
 for(int k=0;k<2;k++)for(long i=0;i<sets[k].items;i++){Item*x=sets[k].x+i;Cache c;x->own=worth(&x->b,&old,&before,&c);if(!k&&x->kind<2&&!x->closes){int w=x->kind>0,b=bandOf(x->left);for(int p=0;p<2;p++){double t=(x->plays[p][0]+x->plays[p][1])/2;if(fabs(t)<.5)nets_[w][p][b]+=x->own,made[w][p][b]+=t;}}}
 for(int w=0;w<2;w++)for(int p=0;p<2;p++){printf("level %s %s:",w?"whole":"short",p?"C":"E");for(int b=0;b<12;b++)printf(" %.2f",made[w][p][b]>0?nets_[w][p][b]/made[w][p][b]:0);puts("");}
 for(int k=0;k<2;k++)for(long i=0;i<sets[k].items;i++){Item*x=sets[k].x+i;int w=x->kind>0,b=bandOf(x->left);for(int h=0;h<2;h++){x->half[h]=0;for(int p=0;p<2;p++){double r=nets_[w][p][b]/fmax(1e-12,made[w][p][b]);x->half[h]+=r*x->plays[p][h]/2;}}}
 for(int k=0;k<2;k++){long n=0,wild=0;for(long i=0;i<sets[k].n;i++){Item*x=sets[k].x+sets[k].g[i].at;int m=sets[k].g[i].many,bad=0;double S=0;for(int q=0;q<m;q++)S+=x[q].own/m;if(!x->kind)for(int q=0;q<m;q++)for(int h=0;h<2;h++)bad|=fabs(x[q].half[h])>4*S;if(bad)wild++;else sets[k].g[n++]=sets[k].g[i];}sets[k].n=n;printf("%ld groups left out, their short plays ran wild\n",wild);}
 Set learn=sets[0],check=sets[1];printf("%ld groups, %ld to check\n",learn.n,check.n);
 Pieces r={seed*7919u+18};long k=0;double begun=clocked();int*order=malloc(learn.n*sizeof*order);for(long i=0;i<learn.n;i++)order[i]=i;
 for(long step=0;step<=steps;step++){
  if(step%every==0||step==steps){
   for(int kind=0;kind<3;kind++){double was=0,is=0,noise=0,var=0,move=0,claim[2]={0},got=0;long n=0;
    for(long v=0;v<check.n;v++){Item*x=check.x+check.g[v].at;int m=check.g[v].many;if(x->kind!=kind)continue;double S=0,a=0,b=0,h=0,V[5],O[5],N[5],d=0;for(int i=0;i<m;i++)S+=x[i].own/m;if(S<=0)continue;
     for(int i=0;i<m;i++){Cache c;double t=(x[i].half[0]+x[i].half[1])/2,now=worth(&x[i].b,&s.net,&online,&c);V[i]=(now-t)/S;O[i]=(x[i].own-t)/S;N[i]=(x[i].half[0]-x[i].half[1])/2/S;a+=V[i]/m;b+=O[i]/m;h+=N[i]/m;move+=log(now/x[i].own)/m;if(kind==2||x[i].closes)claim[0]+=x[i].own,claim[1]+=now,got+=t;}
     if(kind==2)a=b=h=0;for(int i=0;i<m;i++){is+=pow(V[i]-a,2);was+=pow(O[i]-b,2);noise+=pow(N[i]-h,2);d+=pow(V[i]-a,2)-pow(O[i]-b,2);}var+=d*d;n++;}
    if(n)printf("step %ld %s: %.1f%% +- %.1f learned, %ld groups, level %+.2f%%, claims x %.3f where %.3f was made, %.0fs\n",step,kind==0?"rivals":kind==1?"closing":"doubted",100*(was-is)/(was-noise),100*sqrt(var)/fabs(was-noise),n,100*move/n,claim[0]>0?claim[1]/claim[0]:0,claim[0]>0?got/claim[0]:0,clocked()-begun);}
   {double a=0,b=0;long n=0;for(long v=0;v<check.n;v++){Item*x=check.x+check.g[v].at;if(x->kind!=3)continue;Cache c;double m=log(worth(&x->b,&s.net,&online,&c)/x->own);a+=m;b+=m*m;n++;}if(n)printf("step %ld late: moved %+.2f%% on the whole, %.2f%% apart, %ld boards\n",step,100*a/n,100*sqrt(b/n-a*a/n/n),n);}
   fflush(stdout);if(step&&step<steps&&getenv("SAVE")){char name[600];snprintf(name,600,"%s.%ld",argv[4],step);FILE*o=fopen(name,"wb");assert(o&&fwrite(&s.net,sizeof(Net),1,o)==1&&!fclose(o));}
   if(step==steps)break;}
  static Net grad;static Table dt;memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);
  for(int i=0;i<per;i++){if(k==learn.n)k=0;long at=k+(long)(uniform(&r)*(learn.n-k));int id=order[at];order[at]=order[k];order[k++]=id;Item*x=learn.x+learn.g[id].at;int m=learn.g[id].many,kind=x->kind;static Cache c[5];float V[5],gap[5],moved[5],S=0,to=0,all=0,w=weigh[kind]/per/m;assert(m<=5);if(w<=0)continue;
   for(int q=0;q<m;q++)S+=x[q].own/m;if(S<=0)continue;for(int q=0;q<m;q++){float now=worth(&x[q].b,&s.net,&online,c+q);V[q]=now/S;moved[q]=logf(now/fmaxf(x[q].own,1e-9f));all+=moved[q]/m;gap[q]=V[q]-(x[q].half[0]+x[q].half[1])/2/S;to+=gap[q]/m;}
   if(kind==3){backBoth(c,w*fmaxf(-1,fminf(1,moved[0])),0,&grad,&dt,&x->b);continue;}
   if(kind==2)to=0,all=0;for(int q=0;q<m;q++){float limit=cut[kind>0],g=fmaxf(-limit,fminf(limit,gap[q]-to)),e=fmaxf(-1,fminf(1,moved[q]));backBoth(c+q,w*((kind==2?0:hold*e+level*all)+gapWeight*g*V[q]),0,&grad,&dt,&x[q].b);}}
  kernelGradient(&grad,&dt);learningRate=peak*(step<200?(step+1)/200.f:1)*(.05f+.95f*.5f*(1+cosf((float)M_PI*step/steps)));update(&grad);}
 f=fopen(argv[4],"wb");return !(f&&fwrite(&s.net,sizeof(Net),1,f)==1&&!fclose(f));}
