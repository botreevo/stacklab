// leaflabels MODEL < LEAVES > OUT : what the search thinks of the boards at the end of its look, from src/leaves.c.
// For each board, four floats: the network's own value, then values backed up from one, two and three pieces ahead (0s where the game is over).
// DEPTH=n stops at n pieces ahead and repeats that value. Build as headroom.c, with MEMO=18 for speed.
#define main race_main
#include "race.c"
#undef main
typedef struct {uint16_t rows[20];int16_t left;} Leaf;
int main(int argc,char **argv){
 assert(argc==2);loadNetwork(argv[1]);pruneSetup();adaptiveSetup();Leaf l;int depth=getenv("DEPTH")?atoi(getenv("DEPTH")):3;
 while(fread(&l,sizeof l,1,stdin)==1){
  float v[4]={0};
  if(l.left>0){
   Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(l.rows[y]>>(9-x)&1)flip(&b,y,x);
   showGame(&b,l.left);v[0]=value(b,l.left);for(int d=1;d<4;d++)v[d]=d<=depth?ahead(b,l.left,d-1):v[d-1];
  }
  assert(fwrite(v,sizeof v,1,stdout)==1);
 }
}
