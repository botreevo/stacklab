/* What counting out the end is worth to the perfect-ten player when two or three Tetrises are left to make, from boards with 9 pieces to come:
     tencount MODEL ROUNDS LOOK LIMIT NAME...     boards from NAME.claims and NAME.boards (src/tenplay.c, SAYS=8), those with 9 to come and a chance of 0.2% or more by the network
   Each board is played on 7 x ROUNDS times, each first piece equally often, by two players on the same pieces: as now (the network, with the search if LOOK > 0, one Tetris to make known exactly),
   and one that counts out every landing from 9 pieces left, if that takes LIMIT boards or fewer and the network gives the best landing 0.2% or more. After that it plays perfectly.
   A line a board: the network's chance, both players' mean chances (the ending in, x 12.25), its Tetrises to make, how many of the seven first pieces were counted out, seconds spent counting. */
#define main exactMain
#include "tenexact.c"
#undef main
static double spent;
static double timed(const Board*a,int m,int n){struct timespec s,t;clock_gettime(CLOCK_MONOTONIC,&s);double x=counted(a,m,n,0);clock_gettime(CLOCK_MONOTONIC,&t);spent+=t.tv_sec-s.tv_sec+1e-9*(t.tv_nsec-s.tv_nsec);return x;}
static struct{uint64_t k;double v;}said[1<<16];static int tried; // what counting said on this board's games, by board and piece
static double asked(const Board*b,int p,const Board*a,int m,int n){uint64_t k=p*8ull+n;for(int y=0;y<20;y++)k=mix64(k^b->rows[y]);k|=1;int i=k>>48;while(said[i].k&&said[i].k!=k)i=(i+1)&65535;if(!said[i].k){assert(++tried<50000);said[i].k=k;said[i].v=timed(a,m,n);}return said[i].v;}
static double first[7]; // the same for each first piece
static double on(Board b,int n,int piece,Pieces r,int look,int counts){float v;int start=1;
 while(!tenKnown(&b,n,&v)){if(n<=3)return exact(&b,n);
  int p=start?piece:nextPiece(&r);Board a[MAXC];float u[MAXC];int m=choices(&b,p,a),best=0;n--;for(int j=0;j<m;j++){u[j]=value(a[j],n);if(u[j]>u[best])best=j;}if(!m||u[best]<=0)return 0;
  if(counts&&12.25*u[best]/TENPAY>=.002){double x=asked(&b,p,a,m,n);if(start)first[p]=x;if(x>=0)return x;}start=0;
  float top=-1,least=u[best]*expf(-margin);int pick=best,close=0;for(int j=0;j<m;j++)close+=u[j]>=least;
  if(look&&close>1)for(int k=0;k<look&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY||(k&&u[i]<least))break;u[i]=-INFINITY;float w=reply(a+i,n,replies>0);if(w>top){top=w;pick=i;}}
  b=a[pick];if(b.finished)return 0;}
 return n>2?v:exact(&b,n);}
int main(int argc,char**argv){
 assert(argc>5);char*f[]={0,0,argv[1]};setup(3,f);tenSetup();searchSetup();if(getenv("DEPTH"))tenDepth=atoi(getenv("DEPTH"));int rounds=atoi(argv[2]),look=atoi(argv[3]);countUpTo(16,atoi(argv[4]));
 int enough=getenv("BOARDS_EACH")?atoi(getenv("BOARDS_EACH")):1<<30;
 for(int i=5,id=0;i<argc;i++){char name[300];snprintf(name,300,"%s.claims",argv[i]);FILE*c=fopen(name,"rb");snprintf(name,300,"%s.boards",argv[i]);FILE*g=fopen(name,"rb");assert(c&&g);float s[3];uint16_t w[20];int some=0;
  while(some<enough&&fread(s,12,1,c)==1){assert(fread(w,40,1,g)==1);id++;if(s[0]!=9)continue;Board b={0};int cells=36;for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(w[y]>>(9-x)&1)flip(&b,y,x),cells++;b.tetrises=10-cells/40;double v=12.25*value(b,9)/TENPAY;if(v<.002)continue;some++;
   double a=0,d=0;spent=0;for(int q=0;q<7;q++)first[q]=-2;memset(said,0,sizeof said);tried=0;for(int k=0;k<rounds;k++)for(int q=0;q<7;q++){Pieces r={mix64(i*1000003ull+id*7919ull+k*7+q)};a+=on(b,9,q,r,look,0);d+=on(b,9,q,r,look,1);}
   int known=0;for(int q=0;q<7;q++)known+=first[q]>=0;printf("%s,%d,%.5g,%.5g,%.5g,%d,%d,%.2f\n",argv[i],id,v,12.25*a/7/rounds,12.25*d/7/rounds,cells/40,known,spent);fflush(stdout);}
  fclose(c);fclose(g);}
}
