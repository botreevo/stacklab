/* Races to ten Tetrises with luck paid for in coins: who plays, who deals, and is the dealer's word true? For tools/luckaware.sh. The rule of the coins is in src/luckaware.c.

   luckawarerace FIRST GAMES MOST LEVEL PLAYER DEALER     a line a race: race, pieces, Tetrises made, top-outs, the most coins saved, coins left, coins paid, pieces they changed, then two cases where
     the right deal is plain: how often the dealer could decide the race with the coins it had (above 0 give a piece that makes the tenth Tetris where the one coming can't, below 0 take it away), and how often it did;
     and the same for a top-out (above 0 spare the player a piece with no landing that lives, below 0 give one)
     A top-out starts over with all ten to make, coins kept, and the pieces go on counting. A race ends at the tenth Tetris or after MOST pieces. Race n has the same distances whoever plays or deals
     PLAYER today: the race network with the app's search (totens.c; MODEL, RULE), blind to luck. LOOK=n landings looked at a piece further (3)
            aware, aware0: the network that knows the luck, with the same search, or the best landing at once
            twin: another network of the same kind, TWIN=file with LIB2, a copy of the library under its own name. It's told no luck and plays as aware does
     DEALER today: by pieces still needed after the best landing of each type (the race network's second output, HONEST), 14.5 to a Tetris, and a table of what saved coins are worth (COINS, see table)
            aware: by the network that knows the luck and nothing else
            by-NAME: by yet another network, LAWD=file with LIBD, a copy of its own library
   QUIET=1: the player is told no luck, for networks that only know level 0
   LAW=file  that network, LIB=src/luckaware.c as a library. WAYS=0: a board is asked about as it lies, not both ways round
   SAYS=file with DEALER aware: a line every 16 pieces: race, piece, to go, coins saved, the pieces it says are to come and those that came, both with each piece counted a 500th less than the one before */
#define main totensMain
#include "totens.c"
#undef main
#include <dlfcn.h>
static double also[74];
static double shownAt(const Board*b,int go,float*y){Cache c;Board x=*b;x.horizon=told[go];*y=cached(&x,&s.target,&c);double v=also[63+go];for(int i=0;i<64;i++)v+=c.sum[i]*also[i];return fmax(1,v);}
static double needs(const Board*b,int go){Board m=flipped(*b);float y,z;double v=shownAt(b,go,&y),w=shownAt(&m,go,&z);return z>y?w:v;}
// Less the pieces still needed after the best landing, in Tetrises. A piece that can't live counts as an empty board or as the worst of the seven, whichever is worse
static void worthsToday(const Board*b,int go,double*w){double again=needs(&(Board){0},Goal),low=-again;
 for(int p=0;p<7;p++){Board c[MAXC],x=*b;x.score=x.linesCleared=x.tetrises=x.finished=0;x.horizon=100;int n=choices(&x,p,c);double few=INFINITY;for(int i=0;i<n;i++)if(!c[i].finished){int k=go-(c[i].tetrises>0);few=fmin(few,k?needs(c+i,k):0);}w[p]=-few;if(n&&few<INFINITY)low=fmin(low,w[p]);}
 for(int p=0;p<7;p++){if(w[p]==-INFINITY)w[p]=low;w[p]/=14.5;}}
// The table: how many levels and amounts, the levels, the amounts, then a line a level with what each amount is worth, in ten-thousandths of a Tetris
static struct {int n,m;double level[40],coins[40],worth[40][40],line[40];} tab;
static void table(const char*name,double level){FILE*f=fopen(name,"r");assert(f&&fscanf(f,"%d %d",&tab.n,&tab.m)==2);for(int i=0;i<tab.n;i++)assert(fscanf(f,"%lf",tab.level+i)==1);for(int i=0;i<tab.m;i++)assert(fscanf(f,"%lf",tab.coins+i)==1);for(int i=0;i<tab.n;i++)for(int j=0;j<tab.m;j++)assert(fscanf(f,"%lf",tab.worth[i]+j)==1);fclose(f);
 int i=0;while(i<tab.n-2&&level>tab.level[i+1])i++;double t=fmin(1,fmax(0,(level-tab.level[i])/(tab.level[i+1]-tab.level[i])));for(int j=0;j<tab.m;j++)tab.line[j]=((1-t)*tab.worth[i][j]+t*tab.worth[i+1][j])/1e4;}
static double kept(int c){int i=0;while(i<tab.m-2&&c>tab.coins[i+1])i++;return tab.line[i]+(tab.line[i+1]-tab.line[i])*(c-tab.coins[i])/(tab.coins[i+1]-tab.coins[i]);}
static void prices(const double*far,int*pay){int near=0;for(int p=1;p<7;p++)if(far[p]<far[near])near=p;for(int p=0;p<7;p++)pay[p]=p==near?0:(int)fmax(1,fmin(6000,ceil(log(far[p]/far[near])/log(1.006)-1e-9)));}
#ifndef FAR
#define FAR 500.
#endif
static const double keep_=1-1/FAR;
typedef struct {int piece,go,saved;double says;} Said;
// Of each piece: 1 if a landing makes a Tetris, 2 if none lives
static void plain(const Board*b,int*o){for(int p=0;p<7;p++){Board c[MAXC],x=*b;x.score=x.linesCleared=x.tetrises=x.finished=0;x.horizon=100;int n=choices(&x,p,c),t=0,live=0;for(int i=0;i<n;i++)t|=c[i].tetrises>0,live|=!c[i].finished;o[p]=(t?1:0)|(live?0:2);}}
int main(int c,char**v){
 assert(c==7);initTables();initBasis();int first=atoi(v[1]),games=atoi(v[2]),most=atoi(v[3]),mine=!strncmp(v[5],"aware",5)||!strcmp(v[5],"twin"),wide=getenv("LOOK")?atoi(getenv("LOOK")):3,other=!strncmp(v[6],"by-",3),aware=!strcmp(v[6],"aware")||other;double level=atof(v[4]);if(!strcmp(v[5],"aware0"))wide=0;
 char t[900];snprintf(t,sizeof t,"%s:%s",getenv("MODEL"),getenv("RULE"));player(t);assert(racer);both=safe=1;ahead=wide;extra=150;emptyWorth();FILE*f=fopen(getenv("HONEST"),"rb");assert(f&&fread(also,8,74,f)==74);fclose(f);if(!aware&&level)table(getenv("COINS"),level);
 double(*lawSays)(const uint16_t*,int,double,int)=0;int(*lawDeal)(const uint16_t*,int,double,int,const double*,int*)=0,(*lawMove)(const uint16_t*,int,int,double,int,int,uint16_t*)=0;
 if(mine||aware){void*h=dlopen(getenv("LIB"),RTLD_NOW|RTLD_LOCAL);if(!h)fprintf(stderr,"%s\n",dlerror());assert(h);lawSays=dlsym(h,"lawSays");lawDeal=dlsym(h,"lawDeal");lawMove=dlsym(h,"lawMove");((void(*)(const char*,int))dlsym(h,"lawOpen"))(getenv("LAW"),getenv("WAYS")?atoi(getenv("WAYS")):1);}
 if(other){void*h=dlopen(getenv("LIBD"),RTLD_NOW|RTLD_LOCAL);if(!h)fprintf(stderr,"%s\n",dlerror());assert(h);lawSays=dlsym(h,"lawSays");lawDeal=dlsym(h,"lawDeal");((void(*)(const char*,int))dlsym(h,"lawOpen"))(getenv("LAWD"),getenv("WAYS")?atoi(getenv("WAYS")):1);}
 const int twin=!strcmp(v[5],"twin");if(twin){void*h=dlopen(getenv("LIB2"),RTLD_NOW|RTLD_LOCAL);if(!h)fprintf(stderr,"%s\n",dlerror());assert(h);lawMove=dlsym(h,"lawMove");((void(*)(const char*,int))dlsym(h,"lawOpen"))(getenv("TWIN"),1);}
 const int quiet=twin||getenv("QUIET");FILE*out=getenv("SAYS")?fopen(getenv("SAYS"),"w"):0;static Said said[1<<16];static double cost[1<<20];assert(most<1<<20);int way=level<0?-1:1,each_=(int)floor(fabs(level));double fall=(1-pow(keep_,150))/(1-keep_);
 for(int g=first;g<first+games;g++){
  Board b={0};int go=Goal,n=0,made=0,outs=0,saved=0,top=0,paid=0,changed=0,m=0,could[2]={0},did[2]={0};
  while(go&&n<most){
   if(out&&n%16==0&&m<1<<16)said[m++]=(Said){n,go,saved,lawSays(b.rows,go,level,saved)};
   double far[7];for(int p=0;p<7;p++)far[p]=-log(((mix64(((uint64_t)g<<32)+n*8ull+p)>>11)+.5)*0x1p-53);
   int pay[7],piece=0,left=0;prices(far,pay);for(int p=0;p<7;p++)if(!pay[p])piece=p;int near=piece,have=saved+each_;
   if(each_){if(aware)piece=lawDeal(b.rows,go,level,saved,far,&left);else{double w[7],best=-INFINITY;worthsToday(&b,go,w);for(int p=0;p<7;p++)if(pay[p]<=have&&pay[p]<6000){double u=way*w[p]+kept(have-pay[p]);if(u>best+1e-12||(u>best-1e-12&&pay[p]<pay[piece]))best=u,piece=p;}left=have-pay[piece];}assert(left==have-pay[piece]&&left>=0);}
   if(each_){int o[7];plain(&b,o);for(int z=go==1?0:1;z<2;z++){int bit=z+1,good=(z==0)==(way>0),want=0;if(!!(o[near]&bit)==good)continue;for(int p=0;p<7;p++)want|=pay[p]<=have&&pay[p]<6000&&!!(o[p]&bit)==good;if(want)could[z]++,did[z]+=!!(o[piece]&bit)==good;}}
   paid+=pay[piece];changed+=piece!=near;saved=left;if(saved>top)top=saved;
   Board a={0};int dead,tetris;
   if(mine){uint16_t to[20];int r=lawMove(b.rows,piece,go,quiet?0:level,quiet?0:saved,wide,to);dead=r<0;tetris=r>0;if(!dead)for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(to[y]>>(9-x)&1)flip(&a,y,x);}
   else{best(&b,piece,go,0,&a);dead=a.finished;tetris=!dead&&a.tetrises>0;}
   cost[n]=1+(dead?keep_*fall:0);n++;
   if(dead){outs++;go=Goal;b=(Board){0};}else{made+=tetris;go-=tetris;a.score=a.linesCleared=a.tetrises=a.finished=0;b=a;}
  }
  if(out&&(!go||n>=2000)){double after=0;int i=m-1;for(int k=n-1;k>=0;k--){after=cost[k]+keep_*after;if(i>=0&&said[i].piece==k){if(!go||n-k>=1500)fprintf(out,"%d,%d,%d,%d,%.2f,%.2f\n",g,k,said[i].go,said[i].saved,said[i].says,after);i--;}}}
  printf("%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",g,n,made,outs,top,saved,paid,changed,could[0],did[0],could[1],did[1]);fflush(stdout);
 }
}
