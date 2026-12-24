/* The parts of src/doom.c that tools/raredeaths.py needs, for players from src/both.c. Build as src/both.c, with
   the same flags, and always LONG_CYCLE=1. PRICE in the environment is the price on dying.

   doomboth levels MODEL SEED PIECES                  doomboth spells MODEL SEED PIECES LEVEL OUT
        spells also prints pieces,deaths,Tetrises,lines cleared
   doomboth replay MODEL SPELLS LEVEL TIMES SEED      as src/doom.c, where the risk is that of the landing this
        player picks, and not of the safest one. The search is both.c's.
   doomboth rate MODEL SEED PIECES                    Tetrises a piece in greedy play
   With SEARCHED=1 in the environment, levels, spells and rate play with the search too, so replays needn't start where
   the search does. For players whose risk is seldom low enough to go without it.
   FROM and TO in the environment replay only the spells numbered FROM to TO - 1, exactly as the whole file would.
   TIMED=1 makes spells print seconds and the shares of moves searched and searched deeper on stderr. */
#define TESTING
#include "both.c"
#if !LONG_CYCLE
#error "build with LONG_CYCLE=1"
#endif
static void openNet(const char *name){
 initTables();initBasis();FILE *f=fopen(name,"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
 assert(getenv("PRICE"));setPrice(atof(getenv("PRICE")));
}
static Board fromRows(const char *x){
 Board b={0};for(int i=0;i<20;i++){int r;assert(sscanf(x+3*i,"%3x",&r)==1);for(int j=0;j<10;j++)if(r>>(9-j)&1)flip(&b,i,j);}return b;
}
static Board clean(Board b){b.linesCleared=b.score=b.tetrises=0;return b;}
// One greedy move: the log risk of the landing picked, 0 if it kills, and the board after in *o.
static float greedy(Board *b,int piece,Board *o){
 Base base;Cache z;b->horizon=1;ready(b,&s.target,&slow,&base,&z);float v=pick(b,piece,&s.target,&slow,&base,o).risk;return o->finished?0:v;
}
// A move with the search, if any, where the risk is above searchAbove. Returns what greedy does.
static float played(Board *b,int piece,int search,Board *o){
 float v=greedy(b,piece,o);
 if(search&&v>searchAbove&&!o->finished){Base base;Cache z;ready(b,&s.target,&slow,&base,&z);pickAhead(b,piece,&base,search,o);}
 return v;
}
static int always(void){deeper();if(getenv("SEARCH_ABOVE"))searchAbove=atof(getenv("SEARCH_ABOVE"));return getenv("SEARCHED")&&getenv("SEARCH")?atoi(getenv("SEARCH")):0;}
static void show(FILE *f,const Board *b,int piece,long at){for(int r=0;r<20;r++)fprintf(f,"%03x",b->rows[r]);fprintf(f,",%d,%ld\n",piece,at);}
static void levels(char **a,int write){
 openNet(a[2]);int search=always();long n=atol(a[4]),above[21]={0},spells[21]={0},died=0,tet=0,lines=0;int in[21]={0},inside=0;
 double level=write?atof(a[5]):0;FILE *f=write?fopen(a[6],"w"):0;ENDLESS(rng,atoi(a[3]));Board b={0},o;
 clock_t t=clock();
 for(long i=0;i<n;i++){
  int piece=nextLongPiece(&rng);float v=played(&b,piece,search,&o);tet+=o.linesCleared==4;lines+=o.linesCleared;
  if(write){if(v>level&&!inside){inside=1;show(f,&b,piece,i+1);}else if(v<=level-1)inside=0;}
  for(int x=1;x<=20;x++){if(v>-x){above[x]++;if(!in[x]){in[x]=1;spells[x]++;}}else if(v<=-x-1)in[x]=0;}
  if(o.finished){died++;o=(Board){0};inside=0;memset(in,0,sizeof in);}
  b=clean(o);
 }
 if(write&&getenv("TIMED"))fprintf(stderr,"%.3f,%.7f,%.7f\n",(double)(clock()-t)/CLOCKS_PER_SEC,(double)searched/n,(double)searchedDeep/n);
 if(write){fclose(f);printf("%ld,%ld,%ld,%ld\n",n,died,tet,lines);}
 for(int x=20;x&&!write;x--)printf("%d,%ld,%ld,%ld,%ld\n",-x,n,above[x],spells[x],died);
}
static void rate(char **a){
 openNet(a[2]);int search=always();long n=atol(a[4]),t=0;ENDLESS(rng,atoi(a[3]));Board b={0},o;
 for(long i=0;i<n;i++){played(&b,nextLongPiece(&rng),search,&o);if(o.finished)o=(Board){0};t+=o.tetrises-b.tetrises;b=clean(o);}
 printf("%.7f\n",(double)t/n);
}
static void replay(char **a){
 openNet(a[2]);FILE *f=fopen(a[3],"r");assert(f);double level=atof(a[4]);int times=atoi(a[5]),search=getenv("SEARCH")?atoi(getenv("SEARCH")):0,seed=atoi(a[6]);
 deeper();if(getenv("SEARCH_ABOVE"))searchAbove=atof(getenv("SEARCH_ABOVE"));
 double up=getenv("UP")?atof(getenv("UP")):INFINITY;FILE *out=getenv("OUT")?fopen(getenv("OUT"),"w"):0;
 // NEAR=file writes, for each death, one board from each of live.c's shelves of distance: distance,rows,price
 FILE *near=getenv("NEAR")?fopen(getenv("NEAR"),"w"):0;static uint16_t trail[Trail][20];Pieces luck={(uint32_t)seed};
 char line[200],rows[80];int first,g=0,from=getenv("FROM")?atoi(getenv("FROM")):0,to=getenv("TO")?atoi(getenv("TO")):1<<30;assert(searchAbove>=level||!search||getenv("SEARCHED"));
 while(fgets(line,sizeof line,f)){
  if(g<from){g++;continue;}if(g>=to)break;
  assert(sscanf(line,"%60[^,],%d",rows,&first)==2);Board start=fromRows(rows);int died=0;long n=0;clock_t t=clock();
  for(int k=0;k<times;k++){
   LongPieces rng={mix64(mix64(seed)+(uint64_t)g*1000003+k)};FOLLOWS(rng,first);Board b=start,o;long at=0;
   for(int piece=first;;piece=nextLongPiece(&rng)){
    if(near)memcpy(trail[at++%Trail],b.rows,sizeof b.rows);
    n++;float v=greedy(&b,piece,&o);if(v<=level-1)break;
    if(v>up&&!o.finished){died++;if(out)show(out,&b,piece,g);break;}
    if(search&&v>searchAbove&&!o.finished){Base base;Cache z;ready(&b,&s.target,&slow,&base,&z);pickAhead(&b,piece,&base,search,&o);}
    if(o.finished){
     died++;
     for(int i=0;near&&i<Shelves;i++){
      long lo=shelfEnd[i]+1,hi=shelfEnd[i+1]<at?shelfEnd[i+1]:at;if(hi<lo)break;
      long d=lo+(long)(uniform(&luck)*(hi-lo+1));fprintf(near,"%ld,",d);for(int r=0;r<20;r++)fprintf(near,"%03x",trail[(at-d)%Trail][r]);fprintf(near,",%.0f\n",price);
     }
     break;
    }
    b=clean(o);
   }
  }
  printf("%d,%d,%d,%ld,%.3f\n",g++,times,died,n,(double)(clock()-t)/CLOCKS_PER_SEC);
 }
}
#ifndef NO_MAIN
int main(int argc,char **argv){
 if(argc==5&&!strcmp(argv[1],"levels"))levels(argv,0);
 else if(argc==7&&!strcmp(argv[1],"spells"))levels(argv,1);
 else if(argc==7&&!strcmp(argv[1],"replay"))replay(argv);
 else if(argc==5&&!strcmp(argv[1],"rate"))rate(argv);
 else{fprintf(stderr,"see the top of src/doomboth.c\n");return 2;}
}
#endif
