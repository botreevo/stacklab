// retime MODEL < TIMES : microseconds a move for a player to choose at every board of recorded races (race.c's TIMES), in their order, remembering
// values from board to board as in a race. Players timed on the same boards can be compared closely. Build as race.c, in the same shape.
#define main race_main
#include "race.c"
#undef main
int main(int argc,char **argv){
 assert(argc==2);loadNetwork(argv[1]);pruneSetup();adaptiveSetup();static char line[400];long moves=0,same=0;clock_t used=0;Board last={0};
 while(fgets(line,sizeof line,stdin)){
  int left,piece,at=0;if(sscanf(line,"%*d,%*d,%d,%d,%*d,%*f,%*d,%n",&left,&piece,&at)!=2||!at)continue;
  char *r=line+at;r[strcspn(r,"\n")]=0;int n=strlen(r)/3;Board b={0};
  for(int i=0;i<n;i++){unsigned v;assert(sscanf(r+3*i,"%3x",&v)==1);for(int j=0;j<10;j++)if(v>>j&1)flip(&b,20-n+i,9-j);}
  same+=!memcmp(b.rows,last.rows,sizeof b.rows);clock_t t=clock();last=decide(b,piece,left);used+=clock()-t;moves++;
 }
 printf("%.2f us a move, %ld moves, %.1f%% as recorded, %.1f networks and %.2f pruner passes a move\n",1e6*used/CLOCKS_PER_SEC/moves,moves,100.*same/moves,(double)networkCalls/moves,(double)passes/moves);
}
