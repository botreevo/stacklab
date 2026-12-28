/* Boards our networks may never have seen: worked out backwards from finished perfect tens (PLAN.md, "good boards our networks never see?"). Built as src/tentime.c, MODEL as there. Boards are src/tentime.c's FROM.
     tenback pool OUT COUNT SEED MODEL              from the empty board at the end back to 10 to come, each step one of six ways back in proportion to its exact chance. Kept by lot, as that over CAP (.003), at most 1. The empty board, half of them otherwise, is left out. No network is asked
     tenback grow IN OUT COUNT LOW HIGH A SEED MODEL    each from a board of IN drawn evenly, back to LOW to HIGH to come, any number alike. A step picks one of six ways back in proportion to the network's chance to the power A; A=0 asks no network
     tenback look FILE MODEL                        a line a board: to come, the network's chance, the exact one with 10 to come where it can be counted (else -1), the shape (below), the twenty rows
     tenback next FILE MODEL                        for boards of ours (a random piece each): every landing's chance over the best one's, and its shape
   A way back takes a piece out of the board, or puts in four rows full but for one column. It counts only if the game's own landings lead from there to the board again, so every board here has a finish.
   Each board has its lower edge on the right, as the player keeps it: others are left out. pos is the board's number from POS (0) up; landing is 100 A, or -1 from pool. */
#define main tentimeMain
#include "tentime.c"
#undef main
typedef struct{int32_t pos,landing,n;Board b;}Spot;
static Pieces dice;static int below(int n){return (int)(uniform(&dice)*n);}
static void columns(Board*b){memset(b->cols,0,sizeof b->cols);for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(b->rows[y]>>(9-x)&1)b->cols[x]|=1u<<(19-y);}
static int leads(const Board*from,int p,const Board*to){static Board a[MAXC];int m=choices(from,p,a);for(int j=0;j<m;j++)if(!a[j].finished&&a[j].tetrises==to->tetrises&&!memcmp(a[j].rows,to->rows,sizeof to->rows))return 1;return 0;}
static int cellsOf(const Board*b){int c=0;for(int y=0;y<20;y++)c+=__builtin_popcount(b->rows[y]);return c;}
// one way back at random, 0 if none was found. A Tetris comes one time in ten, and when nothing can be taken out
static int fours=10; // a Tetris one time in so many
static int wayBack(const Board*b,Board*o){
 int high=maxHeight(b),four=!cellsOf(b)||below(fours)==0;
 for(int tries=0;tries<2000;tries++){
  if(b->tetrises>0&&high<=CEILING-4&&((four&&tries<20)||tries>1900)){int k=below(high+1),c=below(10);*o=*b;for(int y=0;y<20;y++){int up=19-y;o->rows[y]=up<k?b->rows[y]:up<k+4?1023^1<<(9-c):y+4<20?b->rows[y+4]:0;}o->tetrises--;columns(o);if(maxHeight(o)<=CEILING&&leads(o,0,b))return 1;continue;}
  int p=below(7),r=below(FIRST[p*4+3]+1),row=below(high+3)+17-high,col=below(12)-2,ok=1;*o=*b;
  for(int i=0;i<4&&ok;i++){int y=row+CELLS[(p*4+r)*8+2*i],x=col+CELLS[(p*4+r)*8+2*i+1];ok=y>=0&&y<20&&x>=0&&x<10&&getCell(b,y,x);if(ok)flip(o,y,x);}
  if(ok&&leads(o,p,b))return 1;
 }return 0;}
static int turned(const Board*b){return bitLength(b->cols[9])<=bitLength(b->cols[0]);}
static double worth(const Board*b,int n){float v=value(*b,n);return believed[0]&&n<=RACE_H&&v>believed[n]?0:v/TENPAY;}
// The shape: covered empty cells, those covered beside an open edge column (an overhang, as WIDE in src/tenroofs.c), the lowest column, how much lower it is than the lower of its neighbours, columns 3 or more under both neighbours, the highest and the mean column, steps between neighbours, rows full but for one, changes along the rows, empty cells under four rows that wait for one upright I
static const char*shapeNames="holes,overhang,low,depth,wells,high,mean,rough,ready,changes,slab";
static void shape10(const Board*b,char*s){int h[10],holes=0,over=0,low=0,wells=0,high=0,sum=0,rough=0,ready=0,changes=0;for(int x=0;x<10;x++){h[x]=bitLength(b->cols[x]);holes+=h[x]-__builtin_popcount(b->cols[x]);sum+=h[x];if(h[x]>high)high=h[x];if(h[x]<=h[low])low=x;if(x)rough+=abs(h[x]-h[x-1]);}
 for(int x=0;x<10;x++){int l=x?h[x-1]:99,r=x<9?h[x+1]:99;wells+=(l<r?l:r)-h[x]>=3;}int l=low?h[low-1]:99,r=low<9?h[low+1]:99,d=(l<r?l:r)-h[low];
 for(int e=0;e<2;e++){int in=e?0x100:2,out=e?0x200:1,well=1,roof=0;for(int y=0;y<20;y++){well&=!(b->rows[y]&out);if(b->rows[y]&in)roof=1;else if(roof&&well)over++;}}
 for(int y=0;y<20;y++)if(b->rows[y]){ready+=__builtin_popcount(b->rows[y])==9;int w=b->rows[y]<<1|0x801;changes+=__builtin_popcount((w^w>>1)&0x7ff);}
 int slab=0;for(int y=0;y<16;y++){int g=1023^b->rows[y];if(__builtin_popcount(g)!=1||b->rows[y+1]!=b->rows[y]||b->rows[y+2]!=b->rows[y]||b->rows[y+3]!=b->rows[y])continue;int k=0;for(int z=y+4;z<20;z++)k+=__builtin_popcount(1023&~b->rows[z]&~g);if(k>slab)slab=k;}
 sprintf(s,"%d,%d,%d,%d,%d,%d,%.1f,%d,%d,%d,%d",holes,over,low+1,d,wells,high,sum/10.,rough,ready,changes,slab);}
#ifndef TENBACK_PARTS // src/tenproof.c has its own
int main(int argc,char**argv){
 assert(argc>3);char*mine[3]={0,0,argv[argc-1]};setup(3,mine);tenSetup();searchSetup();tenDepth=10;countUpTo(13,3000);if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));char s[200];int pos=getenv("POS")?atoi(getenv("POS")):0;
 if(!strcmp(argv[1],"look")||!strcmp(argv[1],"next")){int next=argv[1][0]=='n';FILE*f=fopen(argv[2],"rb");assert(f);Spot x;printf(next?"board,to_come,best,ratio,%s\n":"board,to_come,claim,exact,%s,rows\n",shapeNames);
  for(int k=0;fread(&x,sizeof x,1,f)==1;k++){if(!next){shape10(&x.b,s);double v=-1;if(x.n<=10&&maxHeight(&x.b)<=12){countAfresh();v=tally(&x.b,x.n);if(over)v=-1;}int d=tenDepth;tenDepth=8;printf("%d,%d,%.6g,%.6g,%s,",k,x.n,worth(&x.b,x.n),v,s);tenDepth=d;for(int y=0;y<20;y++)printf("%03x",x.b.rows[y]);puts("");continue;}
   dice.state=mix64(k+0x91e7ull);Board a[MAXC];double u[MAXC],top=0;int m=choices(&x.b,below(7),a);for(int j=0;j<m;j++){u[j]=worth(a+j,x.n-1);if(u[j]>top)top=u[j];}if(top>0)for(int j=0;j<m;j++)if(u[j]>0){shape10(a+j,s);printf("%d,%d,%.6g,%.6g,%s\n",k,x.n-1,top,u[j]/top,s);}}
  return 0;}
 if(!strcmp(argv[1],"pool")){assert(argc==6);FILE*o=fopen(argv[2],"wb");assert(o);int want=atoi(argv[3]);long tried=0,none=0,hard=0;double cap=getenv("CAP")?atof(getenv("CAP")):.003;dice.state=mix64(atoll(argv[4])+0xbacbull);
  for(int k=0;k<want;){tried++;Board b={0};b.tetrises=10;int n=0;while(n<10){Board c[6];double w[6],sum=0;int m=0;for(int i=0;i<6;i++)if(wayBack(&b,c+m)){countAfresh();w[m]=maxHeight(c+m)>12?0:tally(c+m,n+1);if(over)w[m]=0,hard++;sum+=w[m++];}if(sum<=0)break;double u=uniform(&dice)*sum;int i=0;while(i<m-1&&(u-=w[i])>=0)i++;b=c[i];n++;}if(n<10){none++;continue;}if(!turned(&b)||maxHeight(&b)>12)continue;countAfresh();double v=tally(&b,10);if(over){hard++;continue;}if(uniform(&dice)*cap>=v||!cellsOf(&b))continue;Spot x={pos+k,-1,10,b};assert(fwrite(&x,sizeof x,1,o)==1);k++;}
  fprintf(stderr,"%ld tried, %ld stuck, %ld too much to count, %d kept\n",tried,none,hard,want);return fclose(o);}
 assert(!strcmp(argv[1],"grow")&&argc==10);FILE*f=fopen(argv[2],"rb"),*o=fopen(argv[3],"wb");assert(f&&o);int want=atoi(argv[4]),low=atoi(argv[5]),high=atoi(argv[6]);double A=atof(argv[7]);dice.state=mix64(atoll(argv[8])+0x9405ull);fseek(f,0,SEEK_END);long have=ftell(f)/sizeof(Spot),stuck=0,left=0;Spot x;
 for(int k=0;k<want;){assert(!fseek(f,(long)(uniform(&dice)*have)*sizeof x,SEEK_SET)&&fread(&x,sizeof x,1,f)==1);int to=low+below(high-low+1),n=x.n;Board b=x.b;assert(to>=n);
  while(n<to){Board a[6];double w[6],sum=0;int m=0;for(int i=0;i<(A>0?6:1);i++)if(wayBack(&b,a+m)){w[m]=A>0?pow(worth(a+m,n+1)+1e-12,A):1;sum+=w[m++];}if(!m)break;double u=uniform(&dice)*sum;int i=0;while(i<m-1&&(u-=w[i])>=0)i++;b=a[i];n++;}
  if(n<to){stuck++;continue;}if(!turned(&b)){left++;continue;}x=(Spot){pos+k,(int)(100*A),n,b};assert(fwrite(&x,sizeof x,1,o)==1);k++;}
 fprintf(stderr,"%d made, %ld stuck, %ld with the lower edge on the left\n",want,stuck,left);return fclose(o);}
#endif
