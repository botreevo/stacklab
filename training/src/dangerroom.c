/* How much of the endless player's dying could better choices on dangerous boards prevent? Build and set the search as for
   src/doomboth.c, whose spells it starts from. Driven by tools/dangerroom.py.

   dangerroom risks MODEL STARTS                      the log risk of the greedy landing on each start
   dangerroom states MODEL STARTS LEVEL TIMES SEED CHANCE ABOVE
        replays every start TIMES times, as doomboth replay does (UP too), and prints one in 1/CHANCE of the moves met whose log
        risk is above ABOVE: start,log risk,rows,piece
   dangerroom play MODEL STATES TIMES SEED RIVALS WITHIN HORIZON     for each state, the landing the player takes and its RIVALS
        best others by the network's own value, if their log risk is up to WITHIN more than the best one's. Each is played on
        TIMES times, the same pieces for all, by the player itself, until the log risk after a move is down to -14, or 3 above
        where the player's own landing left it, or HORIZON pieces have gone, or it dies. Prints
        state,rank by the network,taken,log risk at once,batch,plays,mean chance of dying,points,share climbed,share dead,pieces
        in BATCHES (8) batches. The chance of dying at the end comes from the log risk there through CALIBRATED=x:y,x:y..., log
        risk to log chance, straight lines between. Points are the player's own, discounted, with its forecast at the end.
        SCREEN=n plays all of them on n times first, on other pieces, as batch -1, and only the two best rivals go on.
        PILOT=1 prints instead, for each play, the log risk after 5, 10, 20, 40 and 80 pieces and at the end, and the pieces.
   PLAY_PRUNE_BELOW is PRUNE_BELOW for the playouts alone: the landing taken is always the full player's.
   FROM and TO in the environment do only those lines. */
#define NO_MAIN
#include "doomboth.c"
static double calX[16],calY[16];static int calN;
static void openCal(void){char *x=getenv("CALIBRATED");assert(x);while(*x){calX[calN]=strtod(x,&x);assert(*x==':');calY[calN++]=strtod(x+1,&x);if(*x==',')x++;}assert(calN>1);}
static double chanceOf(double v){int i=0;while(i<calN-2&&v>calX[i+1])i++;double y=calY[i]+(calY[i+1]-calY[i])*(v-calX[i])/(calX[i+1]-calX[i]);return exp(y<0?y:0);}
// One move of the player: the log risk of the greedy landing, the board after in *o, and the risk and points forecast there.
static float oneMove(Board *b,int piece,int search,Board *o,Pair *after){
 Base base;Cache z;b->horizon=1;ready(b,&s.target,&slow,&base,&z);float v=pick(b,piece,&s.target,&slow,&base,o).risk;
 if(o->finished)return 0;
 if(search&&v>searchAbove)pickAhead(b,piece,&base,search,o);
 if(o->finished)return 0;
 if(after){ready(b,&s.target,&slow,&base,&z);after->points=bothAt(&base,o,&s.target,&slow,&after->risk);}
 return v;
}
static int sameRows(const Board *a,const Board *b){return !memcmp(a->rows,b->rows,sizeof a->rows);}
// Plays one landing on TIMES times and prints the batches. Q gets the mean chance of dying and points.
static void tries(int k,int first,int rank,int j,const Board *c,double r0,Pair p,double top,int times,int seed,int search,int horizon,int pilot,int batches,double *q){
 double die=0,points=0,climbed=0,dead=0,pieces=0;int size=times/batches;
 for(int t=0;t<times;t++){
  LongPieces rng={mix64(mix64(seed)+(uint64_t)k*1000003+t)};Board x=clean(*c),o;Pair now=p;double got=r0,disc=1;int m=0,over=0;double seen[5]={NAN,NAN,NAN,NAN,NAN};const int marks[5]={5,10,20,40,80};
  for(;m<horizon&&now.risk>-14&&now.risk<(pilot?INFINITY:top);){
   oneMove(&x,nextLongPiece(&rng),search,&o,&now);m++;disc*=DISCOUNT;if(o.finished){over=1;break;}
   got+=disc*o.score;x=clean(o);for(int i=0;i<5;i++)if(marks[i]==m)seen[i]=now.risk;
  }
  if(pilot){printf("%d,%d,%d,%.3f",k,j,t,p.risk);for(int i=0;i<5;i++)printf(",%.3f",seen[i]);printf(",%.3f,%d\n",over?1.:now.risk,m);continue;}
  die+=over?1:chanceOf(now.risk);points+=got+(over?0:disc*1000.*now.points);climbed+=!over&&now.risk>=top;dead+=over;pieces+=m;
  if((t+1)%size==0){double n=size;if(q){q[0]=die/n;q[1]=points/n;}
   printf("%d,%d,%d,%.4f,%d,%d,%.6e,%.3f,%.5f,%.5f,%.1f\n",k,rank,j==0,p.risk,first+t/size,size,die/n,points/n,climbed/n,dead/n,pieces/n);die=points=climbed=dead=pieces=0;}
 }
}
static int from,to;static FILE *in;static char line[400];static int at;
static int nextLine(void){while(fgets(line,sizeof line,in)){at++;if(at-1<from)continue;if(at-1>=to)return 0;return 1;}return 0;}
int main(int argc,char **a){
 assert(argc>3);openNet(a[2]);deeper();if(getenv("SEARCH_ABOVE"))searchAbove=atof(getenv("SEARCH_ABOVE"));int search=atoi(getenv("SEARCH"));
 from=getenv("FROM")?atoi(getenv("FROM")):0;to=getenv("TO")?atoi(getenv("TO")):1<<30;in=fopen(a[3],"r");assert(in);char rows[80];
 if(!strcmp(a[1],"risks"))while(nextLine()){int p;assert(sscanf(line,"%60[^,],%d",rows,&p)==2);Board b=fromRows(rows),o;printf("%.4f\n",greedy(&b,p,&o));}
 else if(!strcmp(a[1],"states")){
  double level=atof(a[4]),chance=atof(a[7]),above=atof(a[8]),up=getenv("UP")?atof(getenv("UP")):INFINITY;int times=atoi(a[5]),seed=atoi(a[6]);
  while(nextLine()){
   int first,g=at-1;assert(sscanf(line,"%60[^,],%d",rows,&first)==2);Board start=fromRows(rows);
   for(int k=0;k<times;k++){
    LongPieces rng={mix64(mix64(seed)+(uint64_t)g*1000003+k)},coin={mix64(mix64(seed^0x5bd1e995)+(uint64_t)g*1000003+k)};FOLLOWS(rng,first);Board b=start,o;
    for(int piece=first,t=0;;piece=nextLongPiece(&rng),t++){
     float v=oneMove(&b,piece,search,&o,0);if(v<=level-1)break;if(v>up&&!o.finished)break;
     // a board with no landing that lives has nothing to choose
     if(v>above&&!o.finished&&(mix64(coin.state+=0x9e3779b97f4a7c15ull)>>11)*0x1p-53<chance){printf("%d,%.4f,",g,v);for(int r=0;r<20;r++)printf("%03x",b.rows[r]);printf(",%d\n",piece);}
     if(o.finished)break;b=clean(o);
    }
   }
  }
 }else{
  assert(argc==9);int times=atoi(a[4]),seed=atoi(a[5]),rivals=atoi(a[6]),horizon=atoi(a[8]),pilot=getenv("PILOT")!=0,batches=getenv("BATCHES")?atoi(getenv("BATCHES")):8,screen=getenv("SCREEN")?atoi(getenv("SCREEN")):0;double within=atof(a[7]);openCal();float usual=pruneBelow,inPlay=getenv("PLAY_PRUNE_BELOW")?atof(getenv("PLAY_PRUNE_BELOW")):usual;
  while(nextLine()){
   int g,piece,k=at-1;double v0;assert(sscanf(line,"%d,%lf,%60[^,],%d",&g,&v0,rows,&piece)==4);Board b=fromRows(rows),own;b.horizon=1;Pair after;pruneBelow=usual;oneMove(&b,piece,search,&own,&after);pruneBelow=inPlay;assert(!own.finished);
   Board c[MAXC];Pair p[MAXC];double v[MAXC];int n=choices(&b,piece,c),took=0,take[MAXC],rank[MAXC];Base base;Cache z;ready(&b,&s.target,&slow,&base,&z);
   for(int i=0;i<n;i++){p[i]=(Pair){0,0};if(!c[i].finished)p[i].points=bothAt(&base,c+i,&s.target,&slow,&p[i].risk);v[i]=c[i].finished?-INFINITY:c[i].score-b.score+1000.*p[i].points-price*exp(p[i].risk);}
   int mine=0;while(mine<n&&!sameRows(c+mine,&own))mine++;assert(mine<n);double best=INFINITY,top=after.risk+3;take[took++]=mine;
   for(int r=0,left=rivals;r<n&&left;r++){int m=-1;for(int i=0;i<n;i++)if(v[i]>-INFINITY&&(m<0||v[i]>v[m]))m=i;if(m<0)break;v[m]=-INFINITY;if(best==INFINITY)best=p[m].risk;if(m==mine){rank[0]=r;continue;}if(p[m].risk<=best+within){rank[took]=r;take[took++]=m;left--;}}
   if(took==1)rank[0]=0;
   double own1=0,worth[MAXC]={0};int kept=took,order[MAXC];for(int j=0;j<took;j++)order[j]=j;
   if(screen){ // all are played on SCREEN times, and the two best rivals go on, unless their chance of dying is over three times the player's own
    kept=1;
    for(int j=0;j<took;j++){double q[2];tries(k,-1,rank[j],j,c+take[j],c[take[j]].score-b.score,p[take[j]],top,screen,seed+1,search,horizon,0,1,q);worth[j]=q[0]>3*own1&&j?-INFINITY:q[1]-price*q[0];if(!j)own1=q[0];}
    for(int r=0;r<2;r++){int m=0;for(int j=1;j<took;j++)if(worth[j]>-INFINITY&&(!m||worth[j]>worth[m]))m=j;if(!m)break;worth[m]=-INFINITY;order[kept++]=m;}
    if(kept==1)continue;
   }
   for(int i=0;i<kept;i++){int j=order[i];tries(k,0,rank[j],j,c+take[j],c[take[j]].score-b.score,p[take[j]],top,times,seed,search,horizon,pilot,batches,0);}
  }
 }
}
