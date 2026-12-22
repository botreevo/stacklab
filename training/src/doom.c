/* Was a death avoidable? Build as src/live.c, with the same flags, and always LONG_CYCLE=1.

   doom hindsight MODEL LAST WIDTH AFTER STATES   LAST is a .last file (src/live.c). For each death, step back
        from the final board and ask whether any play survives the pieces that really came, up to AFTER
        pieces beyond the death. A beam of WIDTH boards, ranked by the network, shows that it can. Trying
        every landing, up to STATES different boards at once, proves that it can't. Prints
        seed,pieces,age,saved_left,doomed_left: the last board, counted in pieces before the fatal one, that
        the beam saves (-1 for none in the file), and the earliest board of the unbroken proven stretch at
        the end (-1 if even the fatal board is unproven).
   doom flood MODEL BOARDS LENGTH WIDTH STATES SEED PIECES   random sequences of LENGTH pieces drawn evenly from
        PIECES (such as SZ), each from another ordinary board of the network's own play. Prints
        board,height,beam_lived,proved_dead_at: how many pieces the beam survives knowing the whole
        sequence, and the piece by which every line of play is dead (-1 if not proved).
   doom levels MODEL SEED PIECES   greedy play: for each log risk from -20 to -1, the pieces whose safest landing
        is above it, and the spells: times the risk rises above it, having been 1 or more below it.
   doom spells MODEL SEED PIECES LEVEL OUT   greedy play again: write the board and piece that start each spell.
   doom replay MODEL SPELLS LEVEL TIMES SEED   play each spell TIMES times on fresh pieces, with the search set by
        the environment (src/live.c), until the risk is back to LEVEL-1 or the game ends. Prints
        spell,times,deaths,pieces,seconds. Deaths a piece are spells a piece times the average share that die,
        so long as play below LEVEL is greedy in both: keep SEARCH_ABOVE at LEVEL or higher. Players share
        their pieces, so they can be compared spell by spell.
        With UP=x and OUT=file in the environment a play also ends when the risk rises above x: that counts
        in place of a death, and the board is written to OUT as a spell. Chaining these estimates rare deaths.
   doom blame MODEL LAST LEVEL PIECES TIMES SEED   how the chance of dying rose over the last PIECES of each death in
        a .last file. The chance is judged by TIMES plays on fresh pieces, with the search set by the
        environment, until the risk is back to LEVEL-1. Before each piece it is V. Once the piece is known, the
        best of the network's 4 safest landings and the one played has W: picked on one set of plays, scored on
        another. Then W-V is luck, and the chance after the move actually played, less W, is a mistake. They add
        up to 1 less the first V. Prints seed,pieces,left,piece,V,W,after.
   doom calibrate MODEL SEED PIECES   greedy play: predicted against real risk, as src/calibrate.c does for both.c.
        Prints seed,pieces,log risk (rounded down),landings,sum predicted,sum that followed.
   doom near MODEL SPELLS LEVEL TIMES SEED   greedy: replay spells, and for each death print a board from each shelf
        of src/live.c's bank, as "pieces before death,rows". One play in 50 that survives gives a board marked 0.
   doom trainer STATE UPDATES   the boards a trainer without a bank learns from, one in 97, as "0,rows".
   doom hunted STATE   the boards of a bank filled by the adversary, shelf by shelf, as "shelf,rows".
   doom kinds MODEL BOARDS TIMES SEED   for each "x,rows" line: x,height,holes,log risk predicted,real risk: the
        average DISCOUNT^(pieces until death) of TIMES greedy plays of up to 600 pieces.
   doom adversary MODEL GAMES SEED LOOK LIMIT   the search from the environment plays from ordinary boards against the
        worst next piece every time, judged LOOK pieces ahead. Prints game,height,pieces lived,the pieces. */
#define TEST
#include "live.c"
#if !LONG_CYCLE
#error "build with LONG_CYCLE=1"
#endif
static int pieceAt(int seed,long i){ENDLESS(r,seed);r.state+=(uint64_t)(i-1)*0x9e3779b97f4a7c15ull;return nextLongPiece(&r);} // i from 1
typedef struct {Board b;float v;} Node;
static int byRisk(const void *a,const void *b){float x=((const Node*)a)->v,y=((const Node*)b)->v;return (x>y)-(x<y);}
static uint64_t key(const Board *b){uint64_t h=1;for(int i=0;i<20;i+=4){uint64_t w;memcpy(&w,b->rows+i,8);h=mix64(h^w)+i;}return h|!h;}
static uint64_t *seen;static size_t room;
static int fresh(uint64_t k){size_t i=k&(room-1);while(seen[i]){if(seen[i]==k)return 0;i=(i+1)&(room-1);}seen[i]=k;return 1;}
// Pieces survived, up to n, keeping the best WIDTH different boards at each.
static int beam(Board b,const int *piece,int n,int width){
 Node *now_=malloc(width*sizeof(Node)),*next=malloc((size_t)width*120*sizeof(Node));int m=1,t=0;now_[0].b=b;
 for(;t<n;t++){
  int k=0;memset(seen,0,room*sizeof *seen);
  for(int i=0;i<m;i++){
   Board *p=&now_[i].b;p->horizon=1;p->linesCleared=p->score=p->tetrises=0;
   Base base;Cache z;ready(p,&s.target,&slow,&base,&z);
   Board c[MAXC];int q=choices(p,piece[t],c);
   for(int j=0;j<q;j++)if(!c[j].finished&&fresh(key(c+j))){assert(k<width*120);c[j].horizon=1;next[k].b=c[j];next[k++].v=landing(&base,c+j,&s.target,&slow);}
  }
  if(!k)break;
  if(k>width)qsort(next,k,sizeof(Node),byRisk);
  m=k<width?k:width;memcpy(now_,next,m*sizeof(Node));
 }
 free(now_);free(next);return t;
}
// The piece (from 1) at which every line of play is dead, or -1 if some live or there are too many boards.
static int doomed(Board b,const int *piece,int n,long states){
 Board *a=malloc(states*sizeof(Board)),*c=malloc(states*sizeof(Board));long m=1;a[0]=b;int answer=-1;
 for(int t=0;t<n;t++){
  long k=0;memset(seen,0,room*sizeof *seen);
  for(long i=0;i<m;i++){
   Board o[MAXC];int q=choices(a+i,piece[t],o);
   for(int j=0;j<q;j++)if(!o[j].finished&&fresh(key(o+j))){if(k==states)goto out;o[j].linesCleared=o[j].score=o[j].tetrises=0;c[k++]=o[j];}
  }
  if(!k){answer=t+1;break;}
  Board *x=a;a=c;c=x;m=k;
 }
out:free(a);free(c);return answer;
}
static void openNet(const char *name){
 initTables();initBasis();FILE *f=fopen(name,"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);
}
static void size(long most){room=1;while(room<(size_t)most*2)room*=2;seen=malloc(room*sizeof *seen);assert(seen);}
static Board fromRows(const char *x){
 Board b={0};for(int i=0;i<20;i++){int r;assert(sscanf(x+3*i,"%3x",&r)==1);for(int j=0;j<10;j++)if(r>>(9-j)&1)flip(&b,i,j);}return b;
}
static void hindsight(char **a){
 openNet(a[2]);int width=atoi(a[4]),after_=atoi(a[5]);long states=atol(a[6]);size(states>width*120L?states:width*120L);
 FILE *f=fopen(a[3],"r");assert(f);char line[300],rows[80];static Board kept[KEPT];int seed,left,piece,n=0;long pieces,age;
 assert(fgets(line,sizeof line,f));
 while(fgets(line,sizeof line,f)){
  assert(sscanf(line,"%d,%ld,%ld,%d,%d,%60s",&seed,&pieces,&age,&left,&piece,rows)==6);
  assert(piece==pieceAt(seed,pieces-left));kept[left]=fromRows(rows);n++;
  if(left)continue;
  int saved=-1,dead=-1,p[KEPT+1000];
  for(int x=0;x<n&&saved<0;x++){
   for(int i=0;i<=x+after_;i++)p[i]=pieceAt(seed,pieces-x+i);
   if(beam(kept[x],p,x+1+after_,width)==x+1+after_)saved=x;
   else if(dead==x-1&&doomed(kept[x],p,x+1+after_,states)>0)dead=x;
  }
  printf("%d,%ld,%ld,%d,%d\n",seed,pieces,age,saved,dead);fflush(stdout);n=0;
 }
}
static void flood(char **a){
 openNet(a[2]);int boards=atoi(a[3]),length=atoi(a[4]),width=atoi(a[5]);long states=atol(a[6]);int seed=atoi(a[7]);const char *set=a[8];
 size(states>width*120L?states:width*120L);ENDLESS(rng,seed);LongPieces pick={mix64(seed^0x5eed5eedull)};Board b={0};int *p=malloc(length*sizeof *p);
 for(int g=0;g<boards;g++){
  for(int i=0;i<500;i++){Base base;Cache z;Board o;b.horizon=1;ready(&b,&s.target,&slow,&base,&z);safest(&b,nextLongPiece(&rng),&s.target,&slow,&base,&o);if(o.finished)o=(Board){0};b=o;b.linesCleared=b.score=b.tetrises=0;}
  for(int i=0;i<length;i++){pick.state+=0x9e3779b97f4a7c15ull;p[i]=(int)(strchr("IOJLSZT",set[(mix64(pick.state)>>32)*strlen(set)>>32])-"IOJLSZT");}
  int lived=beam(b,p,length,width);
  printf("%d,%d,%d,%d\n",g,maxHeight(&b),lived,lived==length?-1:doomed(b,p,length,states));fflush(stdout);
 }
}
// One greedy move. Returns the safest landing's log risk (0 if none survives), and the board after in *o.
static float greedy(Board *b,int piece,Board *o){
 Base base;Cache z;b->horizon=1;ready(b,&s.target,&slow,&base,&z);float v=safest(b,piece,&s.target,&slow,&base,o);
 o->linesCleared=o->score=o->tetrises=0;return v;
}
static void levels(char **a,int write){
 openNet(a[2]);int seed=atoi(a[3]);long n=atol(a[4]),above[21]={0},spells[21]={0},deaths_=0;int in[21]={0};
 double level=write?atof(a[5]):0;FILE *f=write?fopen(a[6],"w"):0;ENDLESS(rng,seed);Board b={0},o;int inside=0;
 for(long i=0;i<n;i++){
  int piece=nextLongPiece(&rng);float v=greedy(&b,piece,&o);
  if(write){
   if(v>level&&!inside){inside=1;for(int r=0;r<20;r++)fprintf(f,"%03x",b.rows[r]);fprintf(f,",%d,%ld\n",piece,i+1);}else if(v<=level-1)inside=0;
  }
  for(int x=1;x<=20;x++){if(v>-x){above[x]++;if(!in[x]){in[x]=1;spells[x]++;}}else if(v<=-x-1)in[x]=0;}
  if(o.finished){deaths_++;o=(Board){0};inside=0;memset(in,0,sizeof in);}b=o;
 }
 if(write)fclose(f);
 for(int x=20;x&&!write;x--)printf("%d,%ld,%ld,%ld,%ld\n",-x,n,above[x],spells[x],deaths_);
}
static void replay(char **a){
 openNet(a[2]);FILE *f=fopen(a[3],"r");assert(f);double level=atof(a[4]);int times=atoi(a[5]),search=searchOptions(),seed=atoi(a[6]);
 double up=getenv("UP")?atof(getenv("UP")):INFINITY;FILE *out=getenv("OUT")?fopen(getenv("OUT"),"w"):0;
 char line[200],rows[80];int first,g=0;assert(searchAbove>=level||!search);
 while(fgets(line,sizeof line,f)){
  assert(sscanf(line,"%60[^,],%d",rows,&first)==2);Board start=fromRows(rows);int died=0;long n=0;clock_t t=clock();
  for(int k=0;k<times;k++){
   LongPieces rng={mix64(mix64(seed)+(uint64_t)g*1000003+k)};FOLLOWS(rng,first);Board b=start,o;int piece=first;
   for(;;piece=nextLongPiece(&rng)){
    n++;float v=greedy(&b,piece,&o);if(v<=level-1)break;
    if(v>up&&!o.finished){died++;if(out){for(int r=0;r<20;r++)fprintf(out,"%03x",b.rows[r]);fprintf(out,",%d,%d\n",piece,g);}break;}
    if(search&&v>searchAbove&&!o.finished){Base base;Cache z;ready(&b,&s.target,&slow,&base,&z);o=lookahead(&b,piece,&base,search);o.linesCleared=o.score=o.tetrises=0;}
    if(o.finished){died++;break;}
    b=o;
   }
  }
  printf("%d,%d,%d,%ld,%.3f\n",g++,times,died,n,(double)(clock()-t)/CLOCKS_PER_SEC);fflush(stdout);
 }
}
static double chance_(Board start,double level,int times,int search,uint64_t salt){
 int died=0;if(start.finished)return 1;
 for(int k=0;k<times;k++){
  LongPieces rng={mix64(salt+k)};Board b=start,o;
  for(;;){
   int piece=nextLongPiece(&rng);float v=greedy(&b,piece,&o);if(v<=level-1)break;
   if(search&&v>searchAbove&&!o.finished){Base base;Cache z;ready(&b,&s.target,&slow,&base,&z);o=lookahead(&b,piece,&base,search);o.linesCleared=o.score=o.tetrises=0;}
   if(o.finished){died++;break;}
   b=o;
  }
 }
 return (double)died/times;
}
static void blame(char **a){
 openNet(a[2]);FILE *f=fopen(a[3],"r");assert(f);double level=atof(a[4]);int span=atoi(a[5]),times=atoi(a[6]),search=searchOptions();uint64_t salt=mix64(atoi(a[7]));
 char line[300],rows[80];static Moment m[KEPT+1];int seed,left,piece,n=0;long pieces,age;assert(fgets(line,sizeof line,f)&&span<=KEPT);
 while(fgets(line,sizeof line,f)){
  assert(sscanf(line,"%d,%ld,%ld,%d,%d,%60s",&seed,&pieces,&age,&left,&piece,rows)==6);
  m[left]=(Moment){fromRows(rows),piece};n++;if(left)continue;
  if(n>span)n=span;
  double v=chance_(m[n-1].b,level,times,search,salt+=1000003);
  for(int x=n-1;x>=0;x--){
   Board c[MAXC],*b=&m[x].b,top[5];int q=choices(b,m[x].piece,c),k=0;double w=1,next=1;Base base;Cache z;b->horizon=1;ready(b,&s.target,&slow,&base,&z);
   if(x)top[k++]=m[x-1].b;
   for(int r=0;r<4;r++){
    int best=-1;float low=INFINITY;
    for(int i=0;i<q;i++)if(!c[i].finished){c[i].horizon=1;float y=landing(&base,c+i,&s.target,&slow);if(y<low){low=y;best=i;}}
    if(best<0)break;
    c[best].linesCleared=c[best].score=c[best].tetrises=0;Board d=c[best];c[best].finished=1;
    if(x&&!memcmp(d.rows,top[0].rows,sizeof d.rows))continue;
    top[k++]=d;
   }
   int pick=-1;uint64_t one=salt+=1000003,two=salt+=1000003;
   for(int i=0;i<k;i++){double y=chance_(top[i],level,times,search,one);if(pick<0||y<w){w=y;pick=i;}}
   w=k?chance_(top[pick],level,times,search,two):1;next=!x?1:pick==0?w:chance_(top[0],level,times,search,two);
   printf("%d,%ld,%d,%d,%.4f,%.4f,%.4f\n",seed,pieces,x,m[x].piece,v,w,next);v=next;
  }
  fflush(stdout);n=0;
 }
}
static double worst(const Board *b,int look,int *which){ // the highest risk one piece can force, by the network LOOK pieces ahead
 double high=-1;Base base;Cache z;ready(b,&s.target,&slow,&base,&z);
 for(int q=0;q<7;q++){
  Board c[MAXC];float v[MAXC];int n=choices(b,q,c);double low=1;
  for(int i=0;i<n;i++)if(!c[i].finished){c[i].horizon=1;v[i]=landing(&base,c+i,&s.target,&slow);}
  for(int left=look>1?3:1;left--;){
   int k=-1;for(int i=0;i<n;i++)if(!c[i].finished&&(k<0||v[i]<v[k]))k=i;
   if(k<0)break;
   c[k].linesCleared=c[k].score=c[k].tetrises=0;low=fmin(low,look>1?worst(c+k,look-1,0):exp(v[k]+START));c[k].finished=1;
  }
  if(low>high){high=low;if(which)*which=q;}
 }
 return high;
}
static void worstPieces(char **a){
 openNet(a[2]);int games=atoi(a[3]),look=atoi(a[5]),limit=atoi(a[6]),search=searchOptions();ENDLESS(rng,atoi(a[4]));Board b={0},o;
 for(int g=0;g<games;g++){
  for(int i=0;i<500;i++){greedy(&b,nextLongPiece(&rng),&o);if(o.finished)o=(Board){0};b=o;}
  Board x=b;int t=0,q;printf("%d,%d,",g,maxHeight(&b));char seq[limit+1];
  for(;t<limit;){
   x.horizon=1;worst(&x,look,&q);seq[t++]="IOJLSZT"[q];float v=greedy(&x,q,&o);
   if(search&&v>searchAbove&&!o.finished){Base base;Cache z;ready(&x,&s.target,&slow,&base,&z);o=lookahead(&x,q,&base,search);o.linesCleared=o.score=o.tetrises=0;}
   if(o.finished)break;
   x=o;
  }
  seq[t]=0;printf("%d,%s\n",t,seq);fflush(stdout);
 }
}
enum {Bins=41,Past=1500}; // DISCOUNT^1500 is under a millionth
static void calibrate(char **a){
 openNet(a[2]);int seed=atoi(a[3]);long most=atol(a[4]),age=0;static long count[Bins];static double said[Bins],was[Bins];static int past[Past];
 ENDLESS(rng,seed);Board b={0},o;
 for(long n=0;n<most;n++){
  float v=greedy(&b,nextLongPiece(&rng),&o);
  if(o.finished){double w=1;for(long k=1;k<=age&&k<=Past;k++){w*=DISCOUNT;was[past[(age-k)%Past]]+=w;}age=0;b=(Board){0};continue;}
  int i=(int)ceil(-v);if(i>=Bins)i=Bins-1;count[i]++;said[i]+=exp(v);past[age++%Past]=i;b=o;
 }
 for(int i=0;i<Bins;i++)if(count[i])printf("%d,%ld,%d,%ld,%.6g,%.6g\n",seed,most,-i,count[i],said[i],was[i]);
}
static void show(int x,const uint16_t *r){printf("%d,",x);for(int i=0;i<20;i++)printf("%03x",r[i]);putchar('\n');}
static void near_(char **a){
 openNet(a[2]);FILE *f=fopen(a[3],"r");assert(f);double level=atof(a[4]);int times=atoi(a[5]),first,g=0;uint64_t salt=mix64(atoi(a[6]));char line[200],rows[80];static Path p;Pieces luck={(uint32_t)salt};
 while(fgets(line,sizeof line,f)){
  assert(sscanf(line,"%60[^,],%d",rows,&first)==2);Board start=fromRows(rows);g++;
  for(int k=0;k<times;k++){
   LongPieces rng={mix64(salt+(uint64_t)g*1000003+k)};Board b=start,o;p.age=0;
   for(int piece=first;;piece=nextLongPiece(&rng)){
    walk(&p,&b);float v=greedy(&b,piece,&o);
    if(o.finished){
     int far=p.age<Trail?p.age:Trail;
     for(int c=0;c<Shelves;c++){int lo=shelfEnd[c]+1,hi=shelfEnd[c+1]<far?shelfEnd[c+1]:far;if(hi<lo)break;int d=lo+(int)(uniform(&luck)*(hi-lo+1));show(d,p.at[(p.age-d)%Trail].rows);}
     break;
    }
    if(v<=level-1){if(uniform(&luck)<.02)show(0,p.at[(int)(uniform(&luck)*(p.age<Trail?p.age:Trail))].rows);break;}
    b=o;
   }
  }
 }
}
static void trainerBoards(char **a){
 init(1);state(a[2],0);int n=atoi(a[3]);
 for(int i=0;i<n;i++){gather();for(int k=i%97;k<N;k+=97)show(0,buf[k].b.rows);}
}
static void hunted(char **a){
 init(1);state(a[2],0);setenv("BANK","16",1);setenv("BANK_FROM","adversary",1);openBank(1);fillBank();fprintf(stderr,"%ld pieces\n",bank.hunted);
 for(int k=0;k<Shelves;k++)for(int i=0;i<bank.filled[k];i++)show(shelfEnd[k+1],bank.board[k][i].rows);
}
static void kinds(char **a){
 openNet(a[2]);FILE *f=fopen(a[3],"r");assert(f);int times=atoi(a[4]),x,g=0;uint64_t salt=mix64(atoi(a[5]));char line[200],rows[80];
 while(fgets(line,sizeof line,f)){
  assert(sscanf(line,"%d,%60s",&x,rows)==2);Board start=fromRows(rows);start.horizon=1;g++;int holes=0;double real=0;
  for(int j=0;j<10;j++)holes+=bitLength(start.cols[j])-__builtin_popcount(start.cols[j]);
  for(int k=0;k<times;k++){
   LongPieces rng={mix64(salt+(uint64_t)g*1000003+k)};Board b=start,o;double w=1;
   for(int i=0;i<600;i++){w*=DISCOUNT;greedy(&b,nextLongPiece(&rng),&o);if(o.finished){real+=w;break;}b=o;}
  }
  Cache z;printf("%d,%d,%d,%.3f,%.5f\n",x,maxHeight(&start),holes,forward(&start,&s.target,&slow,&z)+START,real/times);
 }
}
#ifndef NO_MAIN
int main(int argc,char **argv){
 if(argc==7&&!strcmp(argv[1],"hindsight"))hindsight(argv);
 else if(argc==9&&!strcmp(argv[1],"flood"))flood(argv);
 else if(argc==5&&!strcmp(argv[1],"levels"))levels(argv,0);
 else if(argc==7&&!strcmp(argv[1],"spells"))levels(argv,1);
 else if(argc==7&&!strcmp(argv[1],"replay"))replay(argv);
 else if(argc==8&&!strcmp(argv[1],"blame"))blame(argv);
 else if(argc==7&&!strcmp(argv[1],"adversary"))worstPieces(argv);
 else if(argc==5&&!strcmp(argv[1],"calibrate"))calibrate(argv);
 else if(argc==7&&!strcmp(argv[1],"near"))near_(argv);
 else if(argc==4&&!strcmp(argv[1],"trainer"))trainerBoards(argv);
 else if(argc==3&&!strcmp(argv[1],"hunted"))hunted(argv);
 else if(argc==6&&!strcmp(argv[1],"kinds"))kinds(argv);
 else{fprintf(stderr,"see the top of src/doom.c\n");return 2;}
}
#endif
