/* Checks and uses src/tenproof.h (PLAN.md, "Proving that a board can't make ten"). Built as src/tentime.c, MODEL as there.
     tenproof back WALKS SEED MODEL        boards that can surely be won: WALKS walks from the empty board at the end back to 100 to come, or as far as they go (src/tenback.c's steps, each led forward again by the game's own landings). Each is asked about with up to 10 Tetrises to make: after its finish the board is empty, and ten more pieces can make each further one. Every one must be not lost. Prints any that's called lost
     tenproof free N SEED COUNT MODEL      boards from such walks with 2 to N to come, up to three blocks moved: the rule against every way to play them, counted with no rule at all
     tenproof read MODEL LIMIT < LINES     to come, then twenty rows from the top: to come, Tetrises, holes, then for each of the rules 4, 5 and 7 its verdict (1 lost, 2 gave up), steps and microseconds, and with up to three Tetrises whether some pieces win (-1: more than LIMIT million boards)
   A hole: an empty cell that can't be reached from above through empty cells side to side */
#define TENBACK_PARTS
#include "tenback.c"
#include "tenproof.h"
static int holesOf(const uint16_t*r){int e[21]={0},open[21]={0},high=0,n=0;for(int y=0;y<20;y++){e[y]=~r[19-y]&1023;if(r[19-y])high=y+1;}e[20]=open[20]=1023;for(int y=high;y<20;y++)open[y]=1023;
 for(int more=1;more;){more=0;for(int y=high-1;y>=0;y--){int t=open[y]|(open[y+1]&e[y])|(y?open[y-1]&e[y]:0);for(int b=0;b!=t;){b=t;t|=(t<<1|t>>1)&e[y];}if(t!=open[y])open[y]=t,more=1;}}for(int y=0;y<high;y++)n+=__builtin_popcount(e[y]&~open[y]);return n;}
static void show(const uint16_t*r,int n){printf("%d",n);for(int y=0;y<20;y++)printf(" %d",r[y]);puts("");}
static long tried;static int wins(const Board*b,int n){Board a[MAXC];if(!n)return b->tetrises==10;tried++;if(tried>20000000)return -1;for(int p=0;p<7;p++){int m=choices(b,p,a);for(int j=0;j<m;j++)if(!a[j].finished){int c=4*(n-1);for(int y=0;y<20;y++)c+=__builtin_popcount(a[j].rows[y]);if(c!=40*(10-a[j].tetrises)||maxHeight(a+j)>4*(10-a[j].tetrises))continue;int w=wins(a+j,n-1);if(w)return w;}}return 0;}
int main(int argc,char**argv){assert(argc>3);char*f[]={0,0,argv[argc-1]};int reading=!strcmp(argv[1],"read");if(reading)f[2]=argv[2];setup(3,f);tenSetup();searchSetup();
 if(!strcmp(argv[1],"back")){int walks=atoi(argv[2]);dice.state=mix64(atoi(argv[3]));long all=0,holed=0,bad[8]={0},gave=0,by[11][2]={{0}},most=0;double steps=0;int deep=0;
  for(int g=0;g<walks;g++){static Board path[101];Board b={0},o;b.tetrises=10;path[0]=b;int stuck=0;for(int n=0;n<100;n++){int high=maxHeight(&b);fours=high<6?4:high<10?10:40;if(!wayBack(&b,&o)){if(++stuck>40)break;n=n>12?n-12:0;b=path[n--];continue;}path[n+1]=b=o;int h=holesOf(b.rows)>0;all++;holed+=h;if(n+1>deep)deep=n+1;
    int more=below(b.tetrises+1),to=n+1+10*more;by[10-b.tetrises+more][h]++;for(int k=0;k<3;k++){proofParts=(int[]){4,5,7}[k];int l=provenLost(b.rows,to);if(l){if(!bad[k]++||bad[k]<4){printf("CALLED LOST by %d: ",proofParts);show(b.rows,to);}}if(k==2){gave+=proofGaveUp;steps+=proofSteps;if(proofSteps>most)most=proofSteps;}}}}
  printf("%ld boards that can be won, %ld with a hole, furthest %d to come before the added ones; called lost by the rules 4, 5, 7: %ld %ld %ld; gave up %ld; steps a board %.1f, most %ld\n",all,holed,deep,bad[0],bad[1],bad[2],gave,steps/all,most);printf("Tetrises to make: boards, with a hole\n");for(int m=1;m<11;m++)printf("%d: %ld %ld\n",m,by[m][0]+by[m][1],by[m][1]);return bad[2]>0;}
 if(reading){int n;countUpTo(26,(uint64_t)(atof(argv[3])*1e6));
  while(scanf("%d",&n)==1){Board b={0};int cells=4*n;for(int y=0;y<20;y++){int r;assert(scanf("%d",&r)==1);for(int x=0;x<10;x++)if(r>>(9-x)&1)flip(&b,y,x),cells++;}int m=cells/40;b.tetrises=10-m;printf("%d,%d,%d",n,m,holesOf(b.rows));
   for(int k=0;k<3;k++){proofParts=(int[]){4,5,7}[k];struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);int l=provenLost(b.rows,n);clock_gettime(CLOCK_MONOTONIC,&t1);printf(",%d,%ld,%.1f",l?1:proofGaveUp?2:0,proofSteps,1e6*(t1.tv_sec-t0.tv_sec)+1e-3*(t1.tv_nsec-t0.tv_nsec));}
   if(used||over)countAfresh();double v=m>3||cells%40||maxHeight(&b)>4*m?-2:tally(&b,n);printf(",%d\n",m>3?-2:over?-1:v>0);fflush(stdout);}
  return 0;}
 if(!strcmp(argv[1],"free")){int most=atoi(argv[2]);dice.state=mix64(atoi(argv[3]));long c[2][2]={{0}},skip=0;int want=atoi(argv[4]);
  for(int g=0;g<want;){int n=2+below(most-1),k=0;Board b={0},o;b.tetrises=10;while(k<n&&wayBack(&b,&o))b=o,k++;if(k<n||b.tetrises==10)continue;int m=10-b.tetrises;for(int t=below(4);t>0;){int x=below(10),y=below(4*m),u=below(10),v=y+below(5)-2;if(v<0||v>=4*m||!getCell(&b,19-y,x)||getCell(&b,19-v,u))continue;flip(&b,19-y,x);flip(&b,19-v,u);t--;} // a board that can be won, then up to three of its blocks moved
   int full=0;for(int y=0;y<20;y++)full|=b.rows[y]==1023;if(full)continue;g++;tried=0;int w=wins(&b,n);if(w<0){skip++;continue;}int l=provenLost(b.rows,n);c[w][l]++;if(w&&l){printf("CALLED LOST: ");show(b.rows,n);}}
  printf("can't be won: %ld called lost, %ld not. Can be won: %ld called lost, %ld not. Skipped %ld\n",c[0][1],c[0][0],c[1][1],c[1][0],skip);return c[1][1]>0;}
 return 1;}
