/* Where the ten player's search lands on given boards, to compare with playouts of their best landings (src/tenheadroom.c).
     tenspick LOOK MODEL BOARDS    a line a board: number, the board after the landing as tenheadroom's ROWS=1 writes it. Built and set as src/tenplay.c */
#define TENPLAY_MAIN
#include "tenplay.c"
typedef struct {uint16_t rows[20];uint8_t left,piece,made,pad;uint32_t game;float seen;} Spot;
int main(int argc,char **argv){
 assert(argc==4);char *own[]={argv[0],argv[0],argv[2]};setup(3,own);tenSetup();searchSetup();int look=atoi(argv[1]);FILE *f=fopen(argv[3],"rb");assert(f);Spot t;
 for(int n=0;fread(&t,sizeof t,1,f)==1;n++){
  Board b={0},a[MAXC];for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(t.rows[y]>>(9-x)&1)flip(&b,y,9-x);
  memset(&b,0,sizeof b);for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(t.rows[y]>>x&1)flip(&b,y,9-x);
  for(int y=0;y<20;y++)assert(b.rows[y]==t.rows[y]);b.tetrises=t.made;
  float u[MAXC];int m=choices(&b,t.piece,a),best=0;for(int j=0;j<m;j++){u[j]=value(a[j],t.left-1);if(u[j]>u[best])best=j;}
  float top=-1,least=u[best]*expf(-margin);int pick=best,close=0;for(int j=0;j<m;j++)close+=u[j]>=least;
  if(close>1&&u[best]>0)for(int k=0;k<look&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY||(k&&u[i]<least))break;u[i]=-INFINITY;float v=reply(a+i,t.left-1,replies>0);if(v>top){top=v;pick=i;}}
  printf("%d,",n);for(int y=0;y<20;y++)printf("%03x",a[pick].rows[y]);puts("");
 }
}
