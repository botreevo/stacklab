/* A pruner for the search of an endless player (both.c): labels to teach one, and what its search loses by it.

     endlessprune labels MODEL SPELLS SEED SECONDS > records     records for prunetrain.c, values lost in units of 100 points (UNIT=100),
          pieces left replaced by the kind of board: 0 where the log risk of the best landing is under -14, 1 under -10, 2 above
     endlessprune compare MODEL SPELLS SEED MOVES DEPTH MASS...  > CSV     how good the search's choice is with the replies pruned at each
          share, and with no search, judged by the same search unpruned. Two ahead only where the risk is above DEEP (-14).
   SPELLS: boards on the way to danger, as doomboth.c's spells writes them. 4 in 10 games are ordinary play, the rest go on from one of these.
   PRICE, SEARCH, SEARCH_ABOVE and so on are the player's, as for doomboth.c; PRUNER_NET is the pruner for compare. Build as doomboth.c with PRUNED=1. */
#define NO_MAIN
#include "doomboth.c"
#if !PRUNED
#error "build with PRUNED=1"
#endif
static Pieces dice;static int kindOf(float risk){return risk<-14?0:risk<-10?1:2;}
static char (*spell)[96];static int spells;
static void readSpells(const char *path){FILE *f=fopen(path,"r");assert(f);spell=malloc(100000*sizeof *spell);while(spells<100000&&fgets(spell[spells],96,f))spells++;assert(spells);fclose(f);}
typedef struct {Board b;int piece,ordinary;long age;LongPieces rng;} Game;
static void begin(Game *g,long i){
 g->age=0;g->ordinary=0;g->rng=(LongPieces){mix64(mix64(dice.state)+i)};char rows[80];
 assert(sscanf(spell[(int)(uniform(&dice)*spells)],"%60[^,],%d",rows,&g->piece)==2);FOLLOWS(g->rng,g->piece);g->b=fromRows(rows);
}
static double label(const Board *x,int kind,Board *next){ // a record of board x. next: a good reply to a random piece
 uint16_t head[22];memcpy(head,x->rows,40);head[20]=130;head[21]=kind;_Float16 out[LANDINGS];for(int i=0;i<LANDINGS;i++)out[i]=-1;
 int chosen=(int)(uniform(&dice)*7),want=(int)(uniform(&dice)*3);next->finished=1;
 for(int q=0;q<7;q++){
  int g[MAXC],r[MAXC],c[MAXC],h[10];double u[MAXC],top=-INFINITY;Board a[MAXC];int n=placements(x,q,g,r,c,h);
  for(int j=0;j<n;j++){a[j]=after(x,g[j],r[j],c[j]);Pair p={0,0};if(!a[j].finished)p.points=bothAt(0,a+j,&s.target,&slow,&p.risk);u[j]=a[j].score-x->score+1000.*p.points-price*exp(p.risk);if(u[j]>top)top=u[j];}
  for(int j=0;j<n;j++){int s=prunerLanding(h,q,g[j],r[j],c[j]);double lost=fmin((top-u[j])/100,60000);if(out[s]<0||lost<out[s])out[s]=lost;}
  if(q==chosen&&n){int best=0;for(int t=0;t<=want&&t<n;t++){best=0;for(int j=1;j<n;j++)if(u[j]>u[best])best=j;if(t<want&&t<n-1)u[best]=-INFINITY;}*next=a[best];}
 }
 fwrite(head,2,22,stdout);fwrite(out,2,LANDINGS,stdout);return 0;
}
// The landings the search would look ahead from, best first by the network alone
static int best(const Board *b,int piece,int keep,Board *out,float *risk){
 Board c[MAXC];double v[MAXC];float l[MAXC];int n=choices(b,piece,c),k=0;
 for(int i=0;i<n;i++){Pair p={0,0};if(!c[i].finished)p.points=bothAt(0,c+i,&s.target,&slow,&p.risk);l[i]=p.risk;v[i]=c[i].finished?-INFINITY:c[i].score-b->score+1000.*p.points-price*exp(p.risk);}
 for(;k<keep;k++){int m=0;for(int i=1;i<n;i++)if(v[i]>v[m])m=i;if(!n||v[m]==-INFINITY)break;if(!k)*risk=l[m];out[k]=c[m];out[k].horizon=1;v[m]=-INFINITY;}
 return k;
}
static double micros(void){struct timespec t;clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t);return t.tv_sec*1e6+t.tv_nsec*1e-3;}
int main(int argc,char **argv){
 int teach=argc==6&&!strcmp(argv[1],"labels");assert(teach||(argc>=8&&!strcmp(argv[1],"compare")));
 openNet(argv[2]);indexLandings();int search=always();float asked=pruneMass;pruneMass=0;readSpells(argv[3]);dice.state=atoi(argv[4])*7919u+5;(void)asked;
 Game games[2]={{.ordinary=1}},*g;ENDLESS(rng,atoi(argv[4]));games[0].rng=rng;games[0].piece=nextLongPiece(&games[0].rng);begin(games+1,0);
 long end=atol(argv[5]),done=0,boards=0;time_t until=time(0)+end;int depth=teach?1:atoi(argv[6]),arms=teach?0:argc-7;double deep=getenv("DEEP")?atof(getenv("DEEP")):-14;
 enum {Most=16};static double sum[2][3][Most+2][6];assert(arms<=Most);
 if(!teach)assert(prunerLoad(getenv("PRUNER_NET")));
 for(long i=1;teach?time(0)<until:done<end;i++){
  int o=uniform(&dice)<.4;g=games+!o;Board to,x[3];float risk=0;int n=best(&g->b,g->piece,3,x,&risk),kind=kindOf(risk);
  if(n&&uniform(&dice)<.25){
   if(teach){Board a,b;boards++;label(x+(int)(uniform(&dice)*n),kind,&a);if(!a.finished&&uniform(&dice)<.33){boards++;label(&a,kind,&b);}}
   else if(n>1&&(depth==1||risk>deep)){
    done++;double full[3],most=-INFINITY,t0=micros();
    for(int k=0;k<n;k++){full[k]=x[k].score-g->b.score+aheadBoth(x+k,depth);if(full[k]>most)most=full[k];}
    double *y=sum[o][kind][0];y[0]++;y[1]+=micros()-t0;y=sum[o][kind][1];y[0]++;y[2]+=most-full[0];y[3]+=full[0]<most;y[4]+=fmin(most-full[0],price*1e-5);
    for(int m=0;m<arms;m++){
     pruneMass=atof(argv[7+m]);replies=replyBoards=0;t0=micros();int pick=0;double top=-INFINITY;
     for(int k=0;k<n;k++){double v=x[k].score-g->b.score+aheadBoth(x+k,depth);if(v>top){top=v;pick=k;}}
     y=sum[o][kind][m+2];y[0]++;y[1]+=micros()-t0;y[2]+=most-full[pick];y[3]+=full[pick]<most;y[4]+=fmin(most-full[pick],price*1e-5);y[5]+=(double)replies/replyBoards/7;
    }
    pruneMass=0;
   }
  }
  float v=played(&g->b,g->piece,search,&to);
  if(to.finished||(!g->ordinary&&(v<=-14||++g->age>400))){if(g->ordinary)to=(Board){0};else{begin(g,i);continue;}}
  g->b=clean(to);g->piece=nextLongPiece(&g->rng);
 }
 if(teach){fprintf(stderr,"%ld records\n",boards);return 0;}
 puts("ordinary,kind,player,moves,microseconds,points lost,other choices,points lost up to a hundred-thousandth of a life,replies valued a piece");
 for(int o=0;o<2;o++)for(int k=0;k<3;k++)for(int m=0;m<arms+2;m++){double *y=sum[o][k][m];printf("%d,%d,%s,%.0f,%.1f,%.2f,%.0f,%.2f,%.3f\n",o,k,m==0?"unpruned":m==1?"no search":argv[5+m],y[0],y[1],y[2],y[3],y[4],y[5]);}
}
