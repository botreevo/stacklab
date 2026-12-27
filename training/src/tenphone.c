/* src/tentime.c's player as a library, to time it on a phone: no files, no table of 241 MB. Built natively and to WebAssembly by tools/tenphone.sh; the same calls either way.
   The last Tetris with 8 pieces to come or fewer is worked out here instead of looked up, and remembered. Everything else is tentime.c's.
     net(), netSize(), pruneNet(), pruneSize()   where the caller puts the two files of weights (the pruner's without its first 12 bytes), then ready(reflect)
     setting(k)   where to put the k-th of 8 settings as eight or fewer numbers and shapes in text, "5 1.5 .90,3,.90,1 .025 .90,3,.90,1,3,.90,1"; then use(k)
     move(rows, piece, left, most)   the landing's number for the 20 rows at board(), `left` pieces to come with this one. most: the limit on boards looked at, 0 for none
     boards(), solved(), landings(), row(i, y)   boards the network looked at, late boards worked out, how many landings there were, and their rows */
#define TEN_SOLVES 1
#define main tentimeMain
#include "tentime.c"
#undef main
#ifdef __wasm__
#define OUT(name) __attribute__((export_name(#name)))
#else
#define OUT(name)
#endif
enum{SolveBits=19};static struct{uint64_t key;float v;}solves[1<<SolveBits];static int solveCount;
static float tenSolves(const uint16_t*rows,int n){ // one Tetris to make, four rows at most
 uint16_t r[12]={0};int e[12],by[12],at[12];uint64_t k=(uint64_t)n<<40;for(int y=0;y<4;y++){r[y]=rows[19-y];k|=(uint64_t)r[y]<<(10*y);}
 if(n<=1){int gap=~r[0]&1023;return n==1&&gap&&!(gap&gap-1)&&r[1]==r[0]&&r[2]==r[0]&&r[3]==r[0];}
 for(int y=0;y<4;y++)e[y]=~r[y]&1023,by[y]=1<<y|(y?1<<(y-1):0)|(y<3?1<<(y+1):0),at[y]=y;
 if(!wells(e,by,at,1,4))return 0;
 uint64_t h=tenHash(k)>>(64-SolveBits);if(solves[h].key==k)return solves[h].v;
 double s=0;solveCount++;
 for(int q=0;q<7;q++){Low l[256];int m=lands(r,q,4,l);float top=0;for(int j=0;j<m;j++)if(!l[j].made){uint16_t b[20]={0};for(int y=0;y<4;y++)b[19-y]=l[j].r[y];float u=tenSolves(b,n-1);if(u>top)top=u;}s+=top;}
 solves[h].key=k;return solves[h].v=s/7;}
static char words[8][256];static uint16_t given[20];static Board landed[MAXC];static int many;static double sure; // the best landing's chance if the end was counted out, -1 if not
static Set ways[8];
OUT(net)void*net(void){return nets;}
OUT(netSize)int netSize(void){return sizeof(Net);}
OUT(pruneNet)void*pruneNet(void){return&pruner;}
OUT(pruneSize)int pruneSize(void){return sizeof pruner;}
OUT(board)void*board(void){return given;}
OUT(setting)char*setting(int k){return words[k];}
OUT(ready)int ready(int mirrored){
 initTables();initBasis();count=1;reflect[0]=mirrored;build(nets,tab);cacheAt=0;tabulate(nets,tab);
 indexLandings();prunerTrunk_setup(pruner.conv[0],pruner.conv[12],pruner.rows[0],pruner.rows[10*PH],pruner.cols[0],pruner.cols[18*PH],pruner.d1[0],pruner.d1[PJ],pruner.d2[0],pruner.d2[PD]);
#if SWIFT
 prunerSwift();
#endif
 tenDepth=8;countUpTo(16,20000);believeSetup(1.5);held=calloc(1<<HeldBits,sizeof*held);margin=1;replies=3;pruneReplies=8;massReplies=.9f;return 1;}
OUT(use)int use(int k){ // the text to a setting
 Set*x=ways+k;char s[3][99],*w[8];int n=0;static char t[256];strcpy(t,words[k]);for(char*p=strtok(t," ");p&&n<8;p=strtok(0," "))w[n++]=p;memset(x,0,sizeof*x);x->near[0]=x->near[1]=-1;(void)s;
 if(!n)return 0;x->top=atoi(w[0]);if(!x->top)return 1;x->within=atof(w[1]);for(int d=0;d<(n-1)/2;d++){char*p=w[2+2*d];Shape*y=x->s+d;y->mass[0]=strtof(p,&p);for(int i=1;i<=d+1;i++){y->replies[i]=strtol(p+1,&p,10);y->mass[i]=strtof(p+1,&p);y->within[i]=strtof(p+1,&p);}y->id=10+3*k+d;if(d<2&&n>3+2*d)x->near[d]=atof(w[3+2*d]);}
 return n;}
OUT(move)int move(int k,int p,int h,int most){
 Board b={0};for(int y=0;y<20;y++){b.rows[y]=given[y];for(int j=0;j<10;j++)if(given[y]>>(9-j)&1)b.cols[j]|=1u<<(19-y);}
 float u[MAXC];int m=many=choices(&b,p,landed),best=0;Board*a=landed;looked=cut=solveCount=0;sure=-1;lookMost=most;era++;if(!m)return-1;
 for(int j=0;j<m;j++){u[j]=value(a[j],h-1);if(u[j]>u[best])best=j;}
 double all=sure=counted(a,m,h-1,u);if(all>=0){for(int j=best=0;j<m;j++)if(u[j]>u[best])best=j;return best;}
 Set*x=ways+k;if(!x->top)return best;
 if(h<=10){massReplies=.9f;float high=-1,least=u[best]*expf(-margin);int pick=best,close=0;for(int j=0;j<m;j++)close+=u[j]>=least;
  if(close>1&&u[best]>0)for(int c=0;c<3&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY||(c&&u[i]<least))break;u[i]=-INFINITY;float v=reply(a+i,h-1,1);if(v>high){high=v;pick=i;}}return pick;}
 if(u[best]<=1e-6f*TENPAY)return best;
 memcpy(shape,x->s,sizeof shape);return searched(a,u,m,h-1,x->top,x->within,x->near);}
OUT(boards)int boards(void){return looked;}
OUT(solved)int solved(void){return solveCount;}
OUT(counts)int counts(void){return used;}
OUT(landings)int landings(void){return many;}
OUT(stopped)int stopped(void){return cut;}
OUT(row)int landedRow(int i,int y){return landed[i].rows[y];}
OUT(claim)float claim(int h){Board b={0};for(int y=0;y<20;y++){b.rows[y]=given[y];for(int j=0;j<10;j++)if(given[y]>>(9-j)&1)b.cols[j]|=1u<<(19-y);}return value(b,h)/TENPAY;}
#ifdef PHONE_MAIN /* The same moves natively:
   tenphone NET PRUNER REFLECT MOVES LATE EARLY [MOST]      a line a move, landing,boards,solved,counted,ms. LATE and EARLY are settings: with 50 pieces or fewer to come, this one included, and before
   tenphone NET PRUNER REFLECT play:FIRST:GAMES:MOVES LATE EARLY [MOST]    plays src/tentime.c's games (game,left,made,chance), and writes every move's board to MOVES: 20 rows, piece, pieces to come, game (uint16; the game's last 16 bits), 0 */
int main(int argc,char**argv){
 assert(argc>6);FILE*f=fopen(argv[1],"rb");assert(f&&fread(net(),netSize(),1,f)==1);fclose(f);f=fopen(argv[2],"rb");assert(f&&!fseek(f,12,SEEK_SET)&&fread(pruneNet(),pruneSize(),1,f)==1);fclose(f);ready(atoi(argv[3]));
 for(int k=0;k<2;k++)strcpy(setting(k),argv[5+k]),use(k);int cap=argc>7?atoi(argv[7]):0;uint16_t q[24]={0};
 if(!strncmp(argv[4],"play:",5)){int first,games;char name[300];assert(sscanf(argv[4],"play:%d:%d:%299s",&first,&games,name)==3);f=fopen(name,"wb");assert(f);
  for(int g=first;g<first+games;g++){Pieces r={mix64(g+0x7e4ull)};Board b={0};int at=-1,made=0;double chance=0;
   for(int h=100;h>1&&!b.finished&&at<0;h--){int p=nextPiece(&r);memcpy(q,b.rows,40);memcpy(given,q,40);q[20]=p;q[21]=h;q[22]=g;fwrite(q,48,1,f);int j=move(h>50?1:0,p,h,cap);if(j<0){at=h-1;made=b.tetrises;break;}
    int t=b.tetrises,cells=0,now=0;for(int y=0;y<20;y++)cells+=__builtin_popcount(b.rows[y]),now+=__builtin_popcount(landed[j].rows[y]);int lost=landed[j].finished;b=landed[j];b.tetrises=t+(now<cells);if(lost){at=h-1;made=b.tetrises;break;}
    if(sure>=0){at=h-1;made=b.tetrises;chance=sure;break;}
    float known;if(tenKnown(&b,h-1,&known)||h<=4){at=h-1;made=b.tetrises;chance=known;}}
   printf("%d,%d,%d,%.7g\n",g,at,made,chance);}
  fclose(f);return 0;}
 f=fopen(argv[4],"rb");assert(f);
 while(fread(q,48,1,f)==1){memcpy(given,q,40);struct timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);int j=move(q[21]>50?1:0,q[20],q[21],cap);clock_gettime(CLOCK_MONOTONIC,&b);printf("%d,%ld,%d,%d,%.3f\n",j,looked,solveCount,(int)used,1e3*(b.tv_sec-a.tv_sec)+1e-6*(b.tv_nsec-a.tv_nsec));}
}
#endif
