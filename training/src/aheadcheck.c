/* Is nes-value, told 100 pieces left, a good forecast of the next 100 pieces for the app's rooms and luck, beside Zen #38?
     aheadcheck boards FIRST STARTS > file      boards of four kinds, what each network forecasts and the points a strong player really makes
     aheadcheck games PLAYER SLIP FIRST GAMES PIECES > file     PLAYER nes or as in appluck.c. For each piece of a game: points, both forecasts, height
   The strong player is nes-value told 340 pieces left, as in a match, one landing deep. It doesn't top out if another landing is there. env: DATA as in appluck.c, NES=the weights
   boards: 60 bytes, kind (0 its own games, 1 with 2-30% slips, 2 sloppier with a stack of 10 or more, 3 junk), forecasts in points and the points that came. games: PIECES records of 4 int32, after the end: points, 0, 0, -1
   gcc -std=gnu11 -O3 -march=native -ffast-math -w -Isrc src/aheadcheck.c -lm -o aheadcheck */
#define APPLUCK_PARTS
#include "appluck.c"
#include "nesvalue.h"
typedef struct{uint16_t rows[20];float zen,nes,came;uint32_t start;uint8_t kind,step,height,out;}Row;_Static_assert(sizeof(Row)==60,"no holes");
static int tall(const Board*b){for(int y=0;y<20;y++)if(b->rows[y])return 20-y;return 0;}
static int best(const Board*b,const Board*a,int m){int k=0;float v=-1e30;for(int i=0;i<m;i++)if(!a[i].finished){float q=a[i].score-b->score+1000*nes(a+i,340);if(q>v)v=q,k=i;}return k;}
static Board fresh(Board b){b.score=b.tetrises=b.linesCleared=b.finished=0;return b;}
static int step(Board*b,Pieces*r,double slip,int*pts){Board a[MAXC];int m=choices(b,(int)(uniform(r)*7),a);if(!m)return 0;int k=slip&&uniform(r)<slip?(int)(uniform(r)*m):best(b,a,m);if(pts)*pts+=a[k].score-b->score;if(a[k].finished)return 0;*b=fresh(a[k]);return 1;}
static Board begin(int kind,Pieces*r){
 Board b={0};if(kind==3){int top=1+(int)(uniform(r)*15);double full=.45+.5*uniform(r);for(int x=0;x<10;x++){int h=top-(int)(uniform(r)*uniform(r)*(top+1));for(int y=20-h;y<20;y++)if(y==20-h||uniform(r)<full)b.rows[y]|=512>>x;}
   for(int y=0;y<20;y++)if(b.rows[y]==1023)b.rows[y]&=~(1<<(int)(uniform(r)*10));return b;}
 for(;;){double slip=kind?kind==2?.1+.5*uniform(r):.02+.28*uniform(r):0;b=(Board){0};int n=10+(int)(uniform(r)*(kind==2?120:200)),alive=1;
  for(int i=0;i<n&&alive;i++){Board last=b;alive=step(&b,r,slip,0);if(alive&&kind==2&&tall(&b)>=10&&uniform(r)<.25)return b;if(!alive&&kind==1&&uniform(r)<.3)return last;}
  if(alive&&kind<2)return b;}}
int main(int argc,char**argv){
 initTables();zenOpen();distOpen();nesOpen(getenv("NES")?getenv("NES"):"app/nes-value.weights");room=1;Board none={0};
 if(argc==2){printf("empty: zen %.2f, nes with 340 left %.2f, 320 %.2f, 100 %.2f\n",zen(&none,100),1000*nes(&none,340),1000*nes(&none,320),1000*nes(&none,100));return 0;}
 if(!strcmp(argv[1],"boards")){int first=atoi(argv[2]);for(int s=first;s<first+atoi(argv[3]);s++){
   Pieces r={(uint32_t)s*2654435761u^0x5ca1ab1eu};for(int i=0;i<4;i++)uniform(&r);double u=uniform(&r);int kind=u<.35?0:u<.6?1:u<.8?2:3;Board b=begin(kind,&r);
   enum{JOIN=5};Row o[JOIN];int pts[121]={0},n=0,t=0,alive=1; // boards 0, 5, 10, 15 and 20 pieces on
   for(;t<120&&alive;t++){if(t<=20&&t%5==0){o[n]=(Row){.zen=zen(&b,100),.nes=1000*nes(&b,100),.start=s,.kind=kind,.step=t,.height=tall(&b)};memcpy(o[n++].rows,b.rows,40);}
    int p=0;alive=step(&b,&r,0,&p);pts[t+1]=pts[t]+p;}
   for(int k=0;k<n;k++){int from=o[k].step,to=from+100<t?from+100:t;o[k].came=pts[to]-pts[from];o[k].out=!alive&&t<=from+100;}fwrite(o,sizeof*o,n,stdout);}return 0;}
 int own=!strcmp(argv[2],"nes");Judge P=own?(Judge){0}:judge(argv[2]);double slip=atof(argv[3]);int first=atoi(argv[4]),N=atoi(argv[6]);
 for(int g=first;g<first+atoi(argv[5]);g++){Pieces r={(uint32_t)g},s={(uint32_t)g*2654435761u^0x51a95e11u};Board b={0};int over=0;
  for(int n=0;n<N;n++){int out[4]={b.score,0,0,-1};if(!over){Board a[MAXC];int k=(int)floor(uniform(&r)*7),m=choices(&b,k,a),at=0;if(!m)over=1;else{
     if(own)at=best(&b,a,m);else{float v=-1e30;for(int i=0;i<m;i++){float q=worth(P,a+i);if(q>v)v=q,at=i;}}
     Board to=a[at];if(slip>0&&uniform(&s)<slip){Board near[MAXC];int f=nearLandings(&b,k,&to,near);if(f)to=near[(int)(uniform(&s)*f)];}b=to;over=b.finished;}
    out[0]=b.score;if(!over)out[1]=lrintf(zen(&b,100)),out[2]=lrintf(1000*nes(&b,100)),out[3]=tall(&b);}
   fwrite(out,4,4,stdout);}}
}
