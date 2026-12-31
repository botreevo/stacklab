/* What a perfect-ten player doesn't know: every landing of given boards, and boards reached on purpose, played on without search and never given up (PLAN.md, "Hunting blind spots for perfect tens").
     tenblind landings BANK MODEL     built as src/tentime.c. BANK is what its BANK writes (Taken: pieces to come, piece, the player's chance, how likely it was kept, board)
        PICK=file: lines "board,landing", only those are played. BELOW=x: only landings this model rates under x of its best (0: all)
        A line a landing: board, to come, piece, landing, rows after it, Tetrises made, its chance by the model, the kind of board it leaves (kindOf, below), then GROUPS (4) times the mean chance over EACH (4) plays, and the luck in them with 40 or more to come and with fewer
     tenblind detours BANK MODEL      from each board PIECES (2 to 6, by turns) pieces are dealt and known, and the best ends of each kind are looked for: WIDTH_ (300) boards are kept a piece, the kind's own first.
        A line an end: board, to come, pieces, kind, rank, rows, Tetrises made, chance by the model. Kind 0 is the end the model likes best whatever its kind. WAYS (2) ends a kind
     tenblind ends LIST MODEL         plays on from such ends: LIST has the lines of `detours`. The same line again, with the groups after it
   Plays are tenlost.c's playOn: by the model alone until the end can be counted exactly, so no network's opinion of a board is in a result. The same pieces for all landings of a board, and for all ends of a board and number of pieces. SEED (0) moves them. PART=i,n takes every n-th board.
   Landings that end the hunt (a line cleared that isn't in a Tetris, too few pieces left, topped out) have a chance of nothing and are left out. */
#define JUDGE_ONLY
#include "tenlost.c"
static int G=4,E=4;static uint64_t seedOf;
static int full(const Board*b,int y,int c){return (b->rows[y]|1<<(9-c))==1023&&!(b->rows[y]>>(9-c)&1);} // row y lacks only column c
static int cell(const Board*b,int y,int x){return b->rows[y]>>(9-x)&1;}
static int topOf(const Board*b,int x){for(int y=0;y<20;y++)if(cell(b,y,x))return 20-y;return 0;}
enum{Kinds=8};static const char*kindNames[Kinds]={"any","covered well","covered hole","well elsewhere","two open columns","step of four","well filled low","tower"};
/* 1: two or more rows full but for one column, and that column covered above them. 2: any other empty cell with something over it. 3: nothing covered, and the deepest one-wide column isn't at the right edge. 4: two columns each three or more below their neighbours.
   5: a step of four or more between neighbours away from the right edge and the deepest column. 6: a block in the right-hand column with nothing covered. 7: a stack of 13 rows or more */
static int kindOf(const Board*b){
 int t[12],high=0,buried=0,cover=0,deep=0,at=-1,open=0;t[0]=t[11]=99;for(int x=0;x<10;x++){t[x+1]=topOf(b,x);if(t[x+1]>high)high=t[x+1];}
 for(int x=0;x<10;x++){int ready=0;for(int y=20-t[x+1];y<20;y++)if(!cell(b,y,x)){buried++;ready+=full(b,y,x);}if(ready>=2)cover=1;int d=(t[x]<t[x+2]?t[x]:t[x+2])-t[x+1];if(d>=3)open++;if(d>deep)deep=d,at=x;}
 if(cover)return 1;if(buried)return 2;if(high>=13)return 7;if(open>1)return 4;if(t[10])return deep>=3&&at!=9?3:6;if(deep>=3&&at!=9)return 3;
 for(int x=0;x<9;x++)if(x!=at&&x+1!=at&&x+1<9&&abs(t[x+1]-t[x+2])>=4)return 5;
 return 0;}
static int alive(const Board*b,int n){int c=0;for(int y=0;y<20;y++)c+=__builtin_popcount(b->rows[y]);return !b->finished&&b->linesCleared==4*b->tetrises&&(b->tetrises>=10||c+4*n>=40*(10-b->tetrises));}
static void rowsOut(const Board*b){for(int y=0;y<20;y++)printf("%03x",b->rows[y]);}
static void groups(Board b,int n,uint64_t deal){for(int h=0;h<G;h++){double S[3]={0};for(int r=0;r<E;r++){double l[2],x=playOn(b,n,(Pieces){mix64(mix64(deal*0x9E3779B97F4A7C15ull+seedOf)+h*1000+r)},l);S[0]+=x/E;S[1]+=l[0]/E;S[2]+=l[1]/E;}printf(",%.4g,%.3g,%.3g",S[0],S[1],S[2]);}}
typedef struct{Board b;float v;int kind;}End;
static int better(const void*x,const void*y){float a=((const End*)x)->v,b=((const End*)y)->v;return a<b?1:a>b?-1:0;}
static int same(const Board*a,const Board*b){return !memcmp(a->rows,b->rows,sizeof a->rows)&&a->tetrises==b->tetrises;}
int main(int argc,char**argv){
 assert(argc==4);char*mine[3]={0,0,argv[3]};setup(3,mine);tenSetup();searchSetup();tenDepth=10;countUpTo(17,getenv("LIMIT")?atol(getenv("LIMIT")):20000);if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));
 int part=0,parts=1;if(getenv("PART"))sscanf(getenv("PART"),"%d,%d",&part,&parts);if(getenv("GROUPS"))G=atoi(getenv("GROUPS"));if(getenv("EACH"))E=atoi(getenv("EACH"));if(getenv("SEED"))seedOf=mix64(atol(getenv("SEED"))+0xb11dull);
 float below=getenv("BELOW")?atof(getenv("BELOW")):0;FILE*f=fopen(argv[2],"rb");assert(f);Taken t;static Board a[MAXC];float u[MAXC];
 if(!strcmp(argv[1],"ends")){
  char line[300],rows[80],kind[40];while(fgets(line,300,f)){int k,h,len,rank,made;float v;assert(sscanf(line,"%d,%d,%d,%39[^,],%d,%60[^,],%d,%f",&k,&h,&len,kind,&rank,rows,&made,&v)==8);if(k%parts!=part)continue;
   Board b={0};b.horizon=RACE_H;for(int y=0;y<20;y++){unsigned r;assert(sscanf(rows+3*y,"%3x",&r)==1);for(int x=0;x<10;x++)if(r>>(9-x)&1)flip(&b,y,x);}b.tetrises=made;b.linesCleared=4*made;
   line[strcspn(line,"\n")]=0;printf("%s,%.4g",line,value(b,h)/TENPAY);groups(b,h,k*8ull+len);puts("");fflush(stdout);}
  return 0;}
 int detours=!strcmp(argv[1],"detours");assert(detours||!strcmp(argv[1],"landings"));
 static unsigned char*want;int wants=0;if(getenv("PICK")){FILE*g=fopen(getenv("PICK"),"r");assert(g);int k,j;want=calloc(1<<20,64);assert(want);while(fscanf(g,"%d,%d",&k,&j)==2)want[k*64+j]=1;wants=1;fclose(g);}
 int width=getenv("WIDTH_")?atoi(getenv("WIDTH_")):300,ways=getenv("WAYS")?atoi(getenv("WAYS")):2;static End now[70000],next[70000];
 for(int k=0;fread(&t,sizeof t,1,f)==1;k++){
  if(k%parts!=part)continue;
  if(!detours){int m=choices(&t.b,t.p,a);float top=0;for(int j=0;j<m;j++){u[j]=alive(a+j,t.h-1)?value(a[j],t.h-1)/TENPAY:0;if(u[j]>top)top=u[j];}
   for(int j=0;j<m;j++){assert(j<64||!wants);if(!alive(a+j,t.h-1)||(wants&&!want[k*64+j])||(below>0&&u[j]>=below*top))continue;printf("%d,%d,%d,%d,",k,t.h,t.p,j);rowsOut(a+j);printf(",%d,%.4g,%d",a[j].tetrises,u[j],kindOf(a+j));groups(a[j],t.h-1,k);puts("");}
   fflush(stdout);continue;}
  int len=2+k/parts%5;if(t.h-len<12)continue;Pieces r={mix64(k*77ull+0xde70ull+seedOf)};int n=1;now[0].b=t.b;now[0].v=0;
  for(int i=0;i<len;i++){int p=i?nextPiece(&r):t.p,c=0;for(int e=0;e<n;e++){int m=choices(&now[e].b,p,a);for(int j=0;j<m&&c<70000;j++)if(alive(a+j,t.h-1-i)){next[c].b=a[j];next[c].v=value(a[j],t.h-1-i);next[c].kind=kindOf(a+j);c++;}}
   qsort(next,c,sizeof*next,better);int kept[Kinds]={0};n=0;for(int e=0;e<c;e++){int q=next[e].kind;if(kept[q]>=width/Kinds&&e>=width/2)continue;int twice=0;for(int z=n-1;z>=0&&z>=n-40&&!twice;z--)twice=same(&now[z].b,&next[e].b);if(twice)continue;kept[q]++;now[n++]=next[e];if(n==width*2)break;}
   if(!n)break;}
  int left=t.h-len;for(int q=0;q<Kinds;q++){int w=0;for(int e=0;e<n&&w<ways;e++)if(!q||now[e].kind==q){printf("%d,%d,%d,%s,%d,",k,left,len,kindNames[q],w++);rowsOut(&now[e].b);printf(",%d,%.4g\n",now[e].b.tetrises,now[e].v/TENPAY);if(!q&&w)break;}}
  fflush(stdout);
 }
 return 0;}
