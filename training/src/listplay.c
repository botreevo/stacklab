/* Plays a weakened player through a list of games, whichever player it is, for tools/predictor.py. Built as looks.c is, with -DDROP=1.
     listplay play MODEL < LIST > RESULTS   LIST, a line a game: id seed setting share goal target left made rows. rows: 60 hex digits, or - for an empty board.
          share: how much is dropped, or with OPINION=LIBRARY:NETWORK the other network's say. setting: the same on the predictor's own scale, only written down.
          target 0: it goes for GOAL, then one more, or for the most still possible once GOAL isn't. With PREDICTOR=LIBRARY:NETWORK (predict.c), n: before every piece it
          goes for whatever gives the best chance of n in all; -n: it chooses that way on the first board and keeps to it.
          RESULTS, a line a game: id,final,topped,first aim,chance of n said on the first board
          BOARDS=file: a Seen for the first board and one in five after it, or for the first only when EVERY=0
          seed deals the pieces and id draws what's dropped, so one deal can be played many times. JITTER=x with OPINION: x of the units are dropped as well.
          SIZES=a:b with OPINION: how far apart landings are by the player and by the opinion, instead of measuring it.
          TRAINED=DIR with both: the networks strengths.c wrote, DIR/WEIGHT.bin. The player for a share is the two nearest ones blended by share. Their weights are START's + the
          share x one correction (CORRECT=1), so the blend of weights is exact, and only the biases between two weights are a guess.
     listplay say MODEL FILE > CHANCES      the full-strength player's ten chances for each Seen of FILE: 1 or more, ... 10 or more, going for just that. float32 */
#ifndef DROP
#define DROP 1
#endif
#define LOOKS_PARTS
#include "looks.c"
static void (*forecast)(const uint16_t*,int,float,int,float*);
#include <glob.h>
typedef struct {float part,net[sizeof(Net)/4],head[sizeof(Head)/4];} Trained;static Trained *trained;static int trainings;
static int byShare(const void *a,const void *b){float x=((const Trained*)a)->part,y=((const Trained*)b)->part;return (x>y)-(x<y);}
static void openTrained(const char *dir){
 char name[600];snprintf(name,sizeof name,"%s/*.bin",dir);glob_t g;assert(!glob(name,0,0,&g));trainings=g.gl_pathc;trained=malloc(trainings*sizeof *trained);assert(trained&&trainings>1);
 for(int i=0;i<trainings;i++){double w=atof(strrchr(g.gl_pathv[i],'/')+1)*size[1];Trained *t=trained+i;t->part=w/(w+size[0]);FILE *f=fopen(g.gl_pathv[i],"rb");assert(f&&fread(t->net,sizeof t->net,1,f)==1&&fread(t->head,sizeof t->head,1,f)==1&&fgetc(f)==EOF);fclose(f);}
 qsort(trained,trainings,sizeof *trained,byShare);globfree(&g);
}
static void blend(float part){
 static float now=-1;if(part==now)return;now=part;assert(part>=trained[0].part&&part<=trained[trainings-1].part+1e-5f);int i=0;while(i<trainings-2&&trained[i+1].part<part)i++;
 const Trained *a=trained+i,*b=a+1;float u=(part-a->part)/(b->part-a->part);if(u>1)u=1;float *n=(float*)&s.target,*h=(float*)&head.target;
 for(size_t j=0;j<sizeof(Net)/4;j++)n[j]=u==1?b->net[j]:a->net[j]+u*(b->net[j]-a->net[j]);
 for(size_t j=0;j<sizeof(Head)/4;j++)h[j]=u==1?b->head[j]:a->head[j]+u*(b->head[j]-a->head[j]);
 build(&s.target,&slow);
}
static int possible(const Board *b,int left){int c=4*left;for(int y=0;y<20;y++)c+=__builtin_popcount(b->rows[y]);return c/40<left?c/40:left;}
static int bestAim(const Board *b,int left,float setting,int more,float *chance){ // of `more` or more. Only aims the player can have: 1 to the most possible
 int most=possible(b,left),best=1;*chance=-1;if(more<=0){*chance=1;return 1;}if(more>most){*chance=0;return most?most:1;}
 for(int k=1;k<=most&&k<=K;k++){float p[K+1],c=0;forecast(b->rows,left,setting,k,p);for(int i=more;i<=K;i++)c+=p[i];if(c>*chance)*chance=c,best=k;}
 return best;
}
static int picked(const Board *b,const Board *a,int m,int left,int k){ // on the last piece all but the Tetris it wants tie, and the first landing is taken, as in dropplay.c and strengths.c
 if(left>1)return mixed(b,a,m,left,k,NULL);if(k==1)for(int j=0;j<m;j++)if(a[j].tetrises>b->tetrises)return j;return 0;
}
int main(int argc,char **argv){
 assert(argc>=3);units=Features;exactly=!strcmp(argv[1],"say");initTables();initBasis();tableSetup();model(argv[2]);build(&s.target,&slow);
 if(exactly){FILE *f=fopen(argv[3],"rb");assert(f);Seen z;whole=1;while(fread(&z,sizeof z,1,f)==1){Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(z.rows[y]>>(9-x)&1)flip(&b,y,x);float p[K]={0};says(&b,z.left,p);assert(fwrite(p,sizeof p,1,stdout)==1);}return fclose(stdout);}
 char *o=getenv("OPINION"),*p=getenv("PREDICTOR");if(o)openOpinion(strdup(o));
 if(o&&getenv("SIZES"))assert(sscanf(getenv("SIZES"),"%lf:%lf",size,size+1)==2);if(getenv("TRAINED")){assert(o);openTrained(getenv("TRAINED"));}
 if(p){p=strdup(p);char *net=strchr(p,':');assert(net);*net++=0;void *l=dlopen(p,RTLD_NOW|RTLD_LOCAL);if(!l){fprintf(stderr,"%s\n",dlerror());exit(1);}((void(*)(const char*))dlsym(l,"forecastOpen"))(net);forecast=(void(*)(const uint16_t*,int,float,int,float*))dlsym(l,"forecast");}
 FILE *boards=getenv("BOARDS")?fopen(getenv("BOARDS"),"wb"):0;float jitter=getenv("JITTER")?atof(getenv("JITTER")):0;int every=getenv("EVERY")?atoi(getenv("EVERY")):5;
 unsigned id;int g,goal,target,left,made;float setting,share;char u[80];
 while(scanf("%u %d %f %f %d %d %d %d %79s",&id,&g,&setting,&share,&goal,&target,&left,&made,u)==9){
  Board b={0};b.tetrises=made;if(*u!='-')for(int y=0;y<20;y++){unsigned v;sscanf(u+3*y,"%3x",&v);for(int x=0;x<10;x++)if(v>>(9-x)&1)flip(&b,y,x);}
  assert((!target||forecast)&&left<=CAP);static Seen seen[CAP];int kept=0,decided=0,first=0;float said=0;Pieces r={mix64(g+0x7e4ull)};if(o)say=share,gone=jitter;else gone=share;if(trained)blend(share);whole=gone==0;
  if(target<0)goal=made+bestAim(&b,left,setting,-target-made,&said);
  for(int h=left;h>0;h--){
   float c;aimed=goal;int k=target>0?bestAim(&b,h,setting,target-b.tetrises,&c):aim(&b,h,b.tetrises);if(h==left){first=k;if(target>0)said=c;}
   if(!decided&&(b.tetrises>=goal||goal-b.tetrises>possible(&b,h)))decided=h;
   if(boards&&(h==left||(every&&(h+g)%every==0))){Seen *z=seen+kept++;*z=(Seen){.left=h,.made=b.tetrises,.goal=goal,.aim=k,.game=id,.dropped=setting};memcpy(z->rows,b.rows,sizeof z->rows);}
   int q=nextPiece(&r);if(h==1)q=0;Board a[MAXC];int m=choices(&b,q,a);if(!m){b.finished=1;break;}
   if(!whole)draw(mix64(((uint64_t)id<<8|h)+0x51a95e11ull));b=a[o?picked(&b,a,m,h,k):choose(&b,a,m,h,k)];if(b.finished)break;
  }
  if(boards){for(int i=0;i<kept;i++)seen[i].final=b.tetrises,seen[i].topped=b.finished,seen[i].decided=decided;assert(fwrite(seen,sizeof *seen,kept,boards)==(size_t)kept);}
  printf("%u,%d,%d,%d,%.4f\n",id,b.tetrises,b.finished,first,said);
 }
 if(boards)assert(!fclose(boards));
}
