// leaves MODEL < LANDINGS > OUT : the boards a landing's value comes from when the search looks two pieces ahead, for fitted/searchfit.c.
// LANDINGS are the lines playfit.c reads. For each of the 49 pairs of next pieces: the board after the best replies, as 20 rows, and the
// pieces left there (0 if the game is over or topped out). The landing's value is their mean value plus points. Build as headroom.c.
#ifndef DEEPER // 0: one piece ahead, so 7 boards a landing in place of 49; build fitted/searchfit.c with -DLEAVES=7
#define DEEPER 1
#endif
#define main race_main
#include "race.c"
#undef main
typedef struct {uint16_t rows[20];int16_t left;} Leaf;
static float inner(Board b,int h,Leaf *out){ // as ahead(b,h,0)
 memset(out,0,7*sizeof*out);if(b.finished||h<=0)return 0;
 float sum=0,z[Scores],*scores=0;if(pruneReplies)prunePass(&b,h,scores=z);
 for(int q=0;q<7;q++){Board a[MAXC];float u[MAXC];int o[MAXC];if(!ranked(&b,q,h-1,a,u,o,1,scores,0))continue;
  Board *c=a+o[0];sum+=u[o[0]];if(!c->finished&&h>1){memcpy(out[q].rows,c->rows,40);out[q].left=h-1;}}
 return sum/7;
}
static float outer(Board b,int h,Leaf *out){ // as ahead(b,h,1)
 memset(out,0,49*sizeof*out);if(b.finished||h<=0)return 0;
 float sum=0,z[Scores],*scores=0;if(pruneReplies)prunePass(&b,h,scores=z);
 for(int q=0;q<7;q++){Board a[MAXC];float u[MAXC];int o[MAXC],k=ranked(&b,q,h-1,a,u,o,REPLIES,scores,0);float top=-INFINITY;Leaf l[7];
  for(int i=0;i<k;i++){Board *c=a+o[i];float v=(c->score-b.score)+inner(*c,h-1,l);if(v>top){top=v;memcpy(out+7*q,l,sizeof l);}}
  if(k)sum+=top;}
 return sum/7;
}
int main(int argc,char **argv){
 assert(argc==2);loadNetwork(argv[1]);pruneSetup();adaptiveSetup();static char line[600];double off=0;long n=0;
 while(fgets(line,sizeof line,stdin)){
  int seed,race,at,left,c,points;float own;char r[2][64];
  assert(sscanf(line,"%d,%d,%d,%d,%d,%d,%f,%60[0-9a-f],%60[0-9a-f]",&seed,&race,&at,&left,&c,&points,&own,r[0],r[1])==9);
  Board b[2]={0};for(int k=0;k<2;k++)for(int y=0;y<20;y++){char h[4]={r[k][3*y],r[k][3*y+1],r[k][3*y+2]};int w=strtoul(h,0,16);for(int x=0;x<10;x++)if(w>>(9-x)&1)flip(b+k,y,x);}
  showGame(b,left);Leaf l[DEEPER?49:7];double d=fabs(points+(DEEPER?outer:inner)(b[1],left-1,l)-own);if(d>off)off=d;n++;assert(fwrite(l,sizeof l,1,stdout)==1);
 }
 fprintf(stderr,"%ld landings, largest difference from the stored value %.2f\n",n,off);
}
