/* Endless with luck paid for in coins: today's player with the app's search, blind to luck, and who deals. The brother of src/luckawarerace.c, for tools/luckaware.sh. Built by tools/endlessapp.sh.

   luckawareendless FIRST RUNS PIECES LEVEL DEALER [PLAYER]     a line a run: run, pieces, Tetrises, top-outs, most coins saved, coins left, coins paid, pieces they changed, then how often the dealer could spare the
     player a piece with no landing that lives (above 0) or give one (below 0), and how often it did. A top-out ends a game and the next starts empty, without coins, till PIECES are played. Run n has the same distances whoever deals
     MODEL, PRICE, HEAD: the player and its word on Tetrises in the next 100 pieces. DEALER today: by Tetrises made and to come after the best landing of each type, and COINS, the table of what saved coins are worth. aware: by LAW, LIB=src/luckaware.c as a library
     PLAYER today, or aware: the network LAW, which knows the luck and has the same search, or twin: another network of that kind, TWIN with LIB2, a copy of the library. It's told no luck
   SAYS=file with aware: every 16 pieces: run, piece, coins saved, the Tetrises it says are to come and those that came, each piece counting a 500th less than the one before, to a top-out. Not the last 2,000 pieces' */
#define main endlessMain
#include "endlessapp.c"
#undef main
#ifndef FAR
#define FAR 500.
#endif
static double look_(const Board*b,int piece){Board c[MAXC];int n=choices(b,piece,c);double best=0;for(int i=0;i<n;i++){double a=0;if(!c[i].finished){float q,l;Cache h,g;double v=valueOf(c+i,&q,&l,&h);a=ofF(&h);Board m=turnedRound(c+i);if(valueOf(&m,&q,&l,&g)>v)a=ofF(&g);}a+=c[i].score>b->score;if(!i||a>best)best=a;}return best;}
static struct {int n,m;double level[40],coins[40],worth[40][40],line[40];} tab;
static void table(const char*name,double level){FILE*f=fopen(name,"r");assert(f&&fscanf(f,"%d %d",&tab.n,&tab.m)==2);for(int i=0;i<tab.n;i++)assert(fscanf(f,"%lf",tab.level+i)==1);for(int i=0;i<tab.m;i++)assert(fscanf(f,"%lf",tab.coins+i)==1);for(int i=0;i<tab.n;i++)for(int j=0;j<tab.m;j++)assert(fscanf(f,"%lf",tab.worth[i]+j)==1);fclose(f);
 int i=0;while(i<tab.n-2&&level>tab.level[i+1])i++;double t=fmin(1,fmax(0,(level-tab.level[i])/(tab.level[i+1]-tab.level[i])));for(int j=0;j<tab.m;j++)tab.line[j]=((1-t)*tab.worth[i][j]+t*tab.worth[i+1][j])/1e4;}
static double kept(int c){int i=0;while(i<tab.m-2&&c>tab.coins[i+1])i++;return tab.line[i]+(tab.line[i+1]-tab.line[i])*(c-tab.coins[i])/(tab.coins[i+1]-tab.coins[i]);}
static void prices(const double*far,int*pay){int near=0;for(int p=1;p<7;p++)if(far[p]<far[near])near=p;for(int p=0;p<7;p++)pay[p]=p==near?0:(int)fmax(1,fmin(6000,ceil(log(far[p]/far[near])/log(1.006)-1e-9)));}
int main(int c,char**v){
 assert(c==6||c==7);const char*who=c==7?v[6]:"today";const int twin=!strcmp(who,"twin"),mine=twin||!strcmp(who,"aware");int(*lawMove)(const uint16_t*,int,int,double,int,int,uint16_t*)=0;initTables();initBasis();FILE*f=fopen(getenv("MODEL"),"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);setPrice(atof(getenv("PRICE")));refresh();deeper();keepBest=3;f=fopen(getenv("HEAD"),"rb");assert(f&&fread(head,4,D+1,f)==D+1);fclose(f);
 int first=atoi(v[1]),runs=atoi(v[2]),most=atoi(v[3]),aware=!strcmp(v[5],"aware");double level=atof(v[4]);int way=level<0?-1:1,each=(int)floor(fabs(level));double(*lawSays)(const uint16_t*,int,double,int)=0;int(*lawDeal)(const uint16_t*,int,double,int,const double*,int*)=0;
 if(aware||(mine&&!twin)){void*h=dlopen(getenv("LIB"),RTLD_NOW|RTLD_LOCAL);if(!h)fprintf(stderr,"%s\n",dlerror());assert(h);lawSays=dlsym(h,"lawSays");lawDeal=dlsym(h,"lawDeal");lawMove=dlsym(h,"lawMove");((void(*)(const char*,int))dlsym(h,"lawOpen"))(getenv("LAW"),1);}if(!aware&&each)table(getenv("COINS"),level);
 if(twin){void*h=dlopen(getenv("LIB2"),RTLD_NOW|RTLD_LOCAL);if(!h)fprintf(stderr,"%s\n",dlerror());assert(h);lawMove=dlsym(h,"lawMove");((void(*)(const char*,int))dlsym(h,"lawOpen"))(getenv("TWIN"),1);}
 FILE*out=getenv("SAYS")?fopen(getenv("SAYS"),"w"):0;static struct{int saved;double says;}said[1<<16];static char came[1<<20];assert(most<=1<<20);
 for(int g=first;g<first+runs;g++){Board b=clean((Board){0});int made=0,outs=0,saved=0,top=0,paid=0,changed=0,could=0,did=0;
  for(int n=0;n<most;n++){
   if(out&&n%16==0){said[n/16].saved=saved;said[n/16].says=lawSays(b.rows,10,level,saved);}
   double far[7];for(int p=0;p<7;p++)far[p]=-log(((mix64(((uint64_t)g<<32)+n*8ull+p)>>11)+.5)*0x1p-53);
   int pay[7],piece=0,left=0;prices(far,pay);for(int p=0;p<7;p++)if(!pay[p])piece=p;int near=piece,have=saved+each;
   if(each){if(aware)piece=lawDeal(b.rows,10,level,saved,far,&left);else{double best=-INFINITY;for(int p=0;p<7;p++)if(pay[p]<=have&&pay[p]<6000){double u=way*look_(&b,p)+kept(have-pay[p]);if(u>best+1e-12||(u>best-1e-12&&pay[p]<pay[piece]))best=u,piece=p;}left=have-pay[piece];}assert(left==have-pay[piece]&&left>=0);
    int o[7],want=0;for(int p=0;p<7;p++){Board a[MAXC];int m=choices(&b,p,a),live=0;for(int i=0;i<m;i++)live|=!a[i].finished;o[p]=live==(way>0);}if(!o[near]){for(int p=0;p<7;p++)want|=pay[p]<=have&&pay[p]<6000&&o[p];could+=want;did+=want&&o[piece];}}
   paid+=pay[piece];changed+=piece!=near;saved=left;if(saved>top)top=saved;
   Board a;if(mine){uint16_t to[20];a=(Board){0};int r=lawMove(b.rows,piece,10,twin?0:level,twin?0:saved,3,to);if(r<0)a.finished=1;else for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(to[y]>>(9-x)&1)flip(&a,y,x);a=clean(a);}else moveOn(&b,piece,&a);int cells=0;for(int y=0;y<20;y++)cells+=__builtin_popcount(a.rows[y])-__builtin_popcount(b.rows[y]);
   came[n]=0;if(a.finished){outs++;came[n]=2;saved=0;b=clean((Board){0});}else{if(cells==-36)made++,came[n]=1;b=a;}}
  if(out){double after=0;for(int n=most-1;n>=0;n--){after=came[n]==2?0:(1-1/FAR)*after*1+(came[n]==1);if(n%16==0&&n<most-2000)fprintf(out,"%d,%d,%d,%.3f,%.3f\n",g,n,said[n/16].saved,said[n/16].says,after);}}
  printf("%d,%d,%d,%d,%d,%d,%d,%d,0,0,%d,%d\n",g,most,made,outs,top,saved,paid,changed,could,did);fflush(stdout);}
}
