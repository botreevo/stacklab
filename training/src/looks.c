/* What different weak players do with the same pieces and on the same boards, for tools/looks.py's pictures. Boards are 60 hex digits, 20 rows from the top.
     looks play DEALS MODEL [SHARE]   a line of 100 letters from IOJLSZT is a game: for every move "game left piece before after made ended", made counting this move
     looks land TIMES MODEL [SHARE]   lines "left made piece rows" on stdin: the landings chosen in TIMES tries, commonest first, as times:rows
   Built with -DDROP=1 and as dropplay.c is, step 1's network going for GOAL (5), then one more, with SHARE of its row and column units dropped.
   OPINION=LIBRARY:NETWORK in the environment, with DROP=1: nothing is dropped, and SHARE of the say goes to another network (opinion.c), which always thinks the same of a
   board. A landing's worth is (1-SHARE) x the player's log odds + SHARE x the opinion, each divided by how much it differs between the landings of a board (the root mean
   square over the player's own first 2,000 moves of random pieces).
   Else a points network, as tools/moderacebuild.sh builds them, with LAPSE and MISTAKE from mode.c. */
#if DROP
#define DROP_PARTS
#include "dropplay.c"
#include <dlfcn.h>
static int aimed=5;static uint64_t tries;static double (*opinionOf)(const uint16_t*,int,int,int),say,size[2]={1,1};
static int aim(const Board *b,int left,int made){int most=4*left,k=aimed-made;for(int y=0;y<20;y++)most+=__builtin_popcount(b->rows[y]);most=most/40<left?most/40:left;if(k<=0)k=1;return k>most?most?most:1:k;}
static int mixed(const Board *b,const Board *a,int m,int left,int k,double *spread){ // the landing chosen. spread: adds the variances of both between landings
 int best=0,n=0;double top=-INFINITY,sum[2]={0},square[2]={0};
 for(int j=0;j<m;j++){int t=a[j].tetrises>b->tetrises;double v[2],w;if(a[j].finished)continue;
  if(t&&k==1)w=INFINITY;else if(left==1)w=-1e6;else{float p[K];says(a+j,left-1,p);v[0]=p[k-1-t];v[1]=opinionOf(a[j].rows,a[j].linesCleared-b->linesCleared,left-1,k-t);w=(1-say)*v[0]/size[0]+say*v[1]/size[1];n++;for(int i=0;i<2;i++)sum[i]+=v[i],square[i]+=v[i]*v[i];}
  if(w>top)top=w,best=j;}
 if(spread&&n>1)for(int i=0;i<2;i++)spread[i]+=square[i]/n-sum[i]/n*sum[i]/n;
 return best;
}
static void openOpinion(char *what){
 char *net=strchr(what,':');assert(net);*net++=0;void *lib=dlopen(what,RTLD_NOW|RTLD_LOCAL);if(!lib){fprintf(stderr,"%s\n",dlerror());exit(1);}
 ((void(*)(char*))dlsym(lib,"opinionOpen"))(net);opinionOf=(double(*)(const uint16_t*,int,int,int))dlsym(lib,"opinionOf");whole=1;double spread[2]={0},given=say;say=0;Pieces r={mix64(24122026)};
 for(int i=0,left=100,made=0;i<2000;i++){static Board b;if(b.finished||!left)memset(&b,0,sizeof b),left=100,made=0;Board a[MAXC],c=b;c.score=c.tetrises=c.linesCleared=0;int m=choices(&c,nextPiece(&r),a);if(!m){b.finished=1;continue;}b=a[mixed(&c,a,m,left,aim(&c,left,made),spread)];made+=b.tetrises;left--;}
 for(int i=0;i<2;i++)size[i]=sqrt(spread[i]/2000);say=given;fprintf(stderr,"differences between landings: player %.3g, opinion %.3g\n",size[0],size[1]);
}
static Board landing(const Board *b,int piece,int left,int made){
 Board a[MAXC];int m=choices(b,piece,a);Board none=*b;none.finished=1;if(!m)return none;
 int k=aim(b,left,made);if(opinionOf)return a[mixed(b,a,m,left,k,NULL)];
 whole=!gone;if(gone)draw(mix64(++tries+0x51a95e11ull));return a[choose(b,a,m,left,k)];
}
static void start(int argc,char **argv){units=Features;exactly=0;if(getenv("GOAL"))aimed=atoi(getenv("GOAL"));gone=argc>4?atof(argv[4]):0;initTables();initBasis();tableSetup();model(argv[3]);build(&s.target,&slow);char *o=getenv("OPINION");if(o){say=gone;gone=0;openOpinion(strdup(o));}}
#else
#define PLAYERS_ONLY
#include "mode.c"
static Board landing(const Board *b,int piece,int left,int made){(void)made;toCome=left-1;return place(*b,piece);}
static void start(int argc,char **argv){(void)argc;openPlayer(argv[3]);lapse=getenv("LAPSE")?atof(getenv("LAPSE")):0;const char *m=getenv("MISTAKE");mistake=m&&!strcmp(m,"near")?Near:m&&!strcmp(m,"lesser")?Lesser:Random;slips.state=24122026;}
#endif
#ifndef LOOKS_PARTS
static void rows(const Board *b){for(int y=0;y<20;y++)printf("%03x",b->rows[y]);}
int main(int argc,char **argv){
 assert(argc>=4);start(argc,argv);
 if(!strcmp(argv[1],"play")){
  char deal[200];FILE *f=fopen(argv[2],"r");assert(f);
  for(int g=0;fscanf(f,"%199s",deal)==1;g++){
   Board b={0};int made=0;
   for(int left=100;left;left--){
    int q=strchr("IOJLSZT",deal[100-left])-"IOJLSZT";Board c=b;c.score=c.tetrises=c.linesCleared=0;Board a=landing(&c,q,left,made);made+=!a.finished&&a.linesCleared==4;
    printf("%d %d %d ",g,left,q);rows(&b);putchar(' ');rows(&a);printf(" %d %d\n",made,a.finished);b=a;if(a.finished)break;
   }
  }
  return 0;
 }
 int left,made,q,times=atoi(argv[2]);char u[80];
 while(scanf("%d %d %d %79s",&left,&made,&q,u)==4){
  Board b={0},seen[MAXC];int n[MAXC]={0},k=0;for(int y=0;y<20;y++){unsigned v;sscanf(u+3*y,"%3x",&v);for(int x=0;x<10;x++)if(v>>(9-x)&1)flip(&b,y,x);}
  for(int t=0;t<times;t++){Board a=landing(&b,q,left,made);int i=0;while(i<k&&memcmp(seen[i].rows,a.rows,sizeof a.rows))i++;if(i==k)seen[k++]=a;n[i]++;}
  for(;;){int c=0;for(int i=1;i<k;i++)if(n[i]>n[c])c=i;if(!n[c])break;printf("%d:",n[c]);rows(seen+c);putchar(' ');n[c]=0;}putchar('\n');
 }
}
#endif
