/* The last pieces of the perfect-ten game counted out in full, to judge what a time limit costs (tools/tenlast.js):
     tenlast MODEL LEFT POSITIONS NAME...     boards from NAME.claims and NAME.boards (src/tenplay.c) with LEFT pieces left, the one in play included, one to three Tetrises to make and one random piece. Each is taken
   with a chance of 10 times the network's, at most 1. A JSON object a line: the state, `take`, and `landings`, [rows, the chance after it, the game's ending in], and `pick`, where src/tenplay.c puts it with
   COUNT=20000 and search, and `counted`. Set TEN_TABLE to one that goes back LEFT-1 pieces. Built and set as src/tenplay.c. */
#define TENPLAY_MAIN
#include "tenplay.c"
static void rowsOf(const Board*b){printf("[");for(int y=0;y<20;y++)printf("%s%d",y?",":"",b->rows[y]);printf("]");}
int main(int argc,char**argv){
 assert(argc>4);char*f[]={0,0,argv[1]};setup(3,f);tenSetup();searchSetup();int left=atoi(argv[2]),many=atoi(argv[3]),n=left-1,id=0;
 for(int i=4;i<argc&&many;i++){char name[300];snprintf(name,300,"%s.claims",argv[i]);FILE*c=fopen(name,"rb");snprintf(name,300,"%s.boards",argv[i]);FILE*g=fopen(name,"rb");assert(c&&g);float s[3];uint16_t w[20];
  while(many&&fread(s,12,1,c)==1){assert(fread(w,40,1,g)==1);if((int)s[0]!=left)continue;id++;Board b={0};int cells=4*left;for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(w[y]>>(9-x)&1)flip(&b,y,x),cells++;
   b.tetrises=10-cells/40;tenDepth=8;double v=12.25*value(b,left)/TENPAY,take=fmin(1,10*v);uint64_t z=mix64(id*77ull+left);if(cells>120||(z>>11)*0x1p-53>=take)continue;
   static Board a[MAXC];float u[MAXC],t[MAXC];int q=mix64(z)%7,m=choices(&b,q,a);if(!m)continue;many--;
   // tenplay's own choice
   int best=0;for(int j=0;j<m;j++){u[j]=value(a[j],n);if(u[j]>u[best])best=j;}countUpTo(16,20000);memcpy(t,u,sizeof t);double all=counted(a,m,n,t);
   if(all>0){for(int j=best=0;j<m;j++)if(t[j]>t[best])best=j;}else if(all<0){float top=-1,least=u[best]*expf(-margin);int pick=best,close=0;for(int j=0;j<m;j++)close+=u[j]>=least;
    if(close>1&&u[best]>0)for(int k=0;k<3&&k<m;k++){int e=0;for(int j=1;j<m;j++)if(u[j]>u[e])e=j;if(u[e]==-INFINITY||(k&&u[e]<least))break;u[e]=-INFINITY;float r=reply(a+e,n,replies>0);if(r>top){top=r;pick=e;}}best=pick;}
   countUpTo(26,48000000);countAfresh();tenDepth=n;printf("{\"board\":");rowsOf(&b);printf(",\"left\":%d,\"tetrises\":%d,\"piece\":%d,\"take\":%.6g,\"counted\":%d,\"landings\":[",left,b.tetrises,q,take,all>=0);int k=0,at=-1;
   for(int j=0;j<m;j++){double x=a[j].finished?0:12.25*tally(a+j,n);assert(!over);if(x<=0&&j!=best)continue;if(j==best)at=k;printf("%s[",k++?",":"");rowsOf(a+j);printf(",%.7g]",x);}printf("],\"pick\":%d}\n",at);fflush(stdout);}
  fclose(c);fclose(g);}
}
