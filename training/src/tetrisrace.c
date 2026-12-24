/* Players for the app's race, and what it is scored by, to compare counting NES points with counting Tetrises: tools/tetrisrace.py, RESULTS.md "Does the app's race work in Tetrises?"
     tetrisrace play KIND SLIP FIRST GAMES PIECES > file    KIND net: the network in NES= told 340 pieces left, one landing deep, a clear worth its NES points. tetris: the same, but only Tetrises count, 1,200 each. low: keeps the stack low and even and clears whatever it can, as a beginner might.
                                                            On a share SLIP of moves the piece lands one column off or turned wrong. Everyone's piece n is the same in game g. TWIN=1 slips elsewhere, for two alike players.
       a record of 48 bytes a piece: 20 rows (uint16, bit 9 the left column), score, Tetrises (uint16), over, the piece, lines cleared by it, 0
     tetrisrace judge < file > values                       the network in NES= told 100 pieces left, float32 a record, in thousands of points as it comes; 0 when over
   gcc -std=gnu11 -O3 -march=native -ffast-math -w -Isrc src/tetrisrace.c -lm -o tetrisrace */
#define APPLUCK_PARTS
#include "appluck.c"
typedef struct{uint16_t rows[20];uint32_t score;uint16_t tetrises;uint8_t over,piece;}Row;_Static_assert(sizeof(Row)==48,"no holes");
static float low(const Board*b){int h[10],holes=0,rough=0,sum=0;for(int j=0;j<10;j++){h[j]=0;for(int y=0;y<20;y++)if(b->rows[y]>>(9-j)&1){h[j]=20-y;break;}for(int y=20-h[j];y<20;y++)holes+=!(b->rows[y]>>(9-j)&1);sum+=h[j];if(j)rough+=abs(h[j]-h[j-1]);}
 return -.51f*sum-3.6f*holes-1.8f*rough;}
int main(int argc,char**argv){
 initTables();room=1;nesOpen(getenv("NES"));Row o;
 if(argc==2){while(fread(&o,sizeof o,1,stdin)==1){float x=0;if(!o.over){Board b={0};memcpy(b.rows,o.rows,40);x=nes(&b,100);}fwrite(&x,4,1,stdout);}return 0;}
 assert(argc==7);int tetris=!strcmp(argv[2],"tetris"),net=tetris||!strcmp(argv[2],"net");double slip=atof(argv[3]);uint32_t twin=getenv("TWIN")?atoi(getenv("TWIN"))*0x3c6ef372u:0;int first=atoi(argv[4]),N=atoi(argv[6]);
 for(int g=first;g<first+atoi(argv[5]);g++){Pieces r={(uint32_t)g},s={(uint32_t)g*2654435761u^0x51a95e11u^twin};Board b={0};int over=0;
  for(int n=0;n<N;n++){int k=(int)floor(uniform(&r)*7);if(!over){Board a[MAXC];int m=choices(&b,k,a),at=-1;float v=-1e30;
    for(int i=0;i<m;i++){float q=a[i].finished?-1e20:net?(tetris?1200*(a[i].tetrises-b.tetrises):a[i].score-b.score)+1000*nes(a+i,340):low(a+i);if(at<0||q>v)v=q,at=i;}
    if(at<0)over=1;else{Board to=a[at];if(slip>0&&uniform(&s)<slip){Board near[MAXC];int f=nearLandings(&b,k,&to,near);if(f)to=near[(int)(uniform(&s)*f)];}b=to;over=b.finished;}}
   memcpy(o.rows,b.rows,40);o.score=b.score;o.tetrises=b.tetrises;o.over=over;o.piece=k;fwrite(&o,sizeof o,1,stdout);}}
}
