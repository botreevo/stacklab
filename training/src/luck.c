/* How lucky was each race? For every piece of a recorded race, what this network expects once the piece is known, less the
   average over the seven pieces it could have been. The sum over a race averages 0 whoever played it and however poor the
   network, because the pieces are dealt evenly whatever the board. So a score less luck averages the same as the score, with
   less noise. tools/luck.py does the sums.

   luck GAMES|- MODEL        GAMES is what race.c writes with TIMES=file, or - for the same on standard input

   A line for each race: block,race,points,tetrises,topped,luck,deeper. luck is in points, by the network's plain values: a piece is
   worth its best landing. With LOOK=1 deeper is the same with that landing judged again by one piece of search, else 0.
   Build it in the network's shape and scoring, as race.c. With TETRIS_ONLY=1 a Tetris is still 1200. */
#define main race_main
#include "race.c"
#undef main
static double worth(const Board *b,int p,int left,int look,double *deeper){
 Board a[MAXC];float u[MAXC];int order[1];
 if(!ranked(b,p,left-1,a,u,order,1,0,1)){*deeper=0;return 0;}
 Board *c=a+order[0];*deeper=look&&left>1?(c->score-b->score)+ahead(*c,left-1,0):u[order[0]];return u[order[0]];
}
int main(int argc,char **argv){
 assert(argc==3);loadNetwork(argv[2]);int look=getenv("LOOK")&&atoi(getenv("LOOK"));
#if PRUNER
 pruneSetup();
#endif
 FILE *f=strcmp(argv[1],"-")?fopen(argv[1],"r"):stdin;assert(f);static char line[400];
 int B=-1,R=-1,points=0,tetrises=0,played=0,last=0;double sum=0,far=0;long pieces=0;clock_t start=clock();
 puts("block,race,points,tetrises,topped,luck,deeper");
 for(;;){
  int block=-1,race=-1,left,piece,height,got,at;double us;
  int more=fgets(line,sizeof line,f)!=0;if(more&&!strncmp(line,"block",5))continue;
  if(more)assert(sscanf(line,"%d,%d,%d,%d,%d,%lf,%d,%n",&block,&race,&left,&piece,&height,&us,&got,&at)==7);
  if(!more||block!=B||race!=R){
   // It topped out if pieces were left, or the last piece had nowhere to go: race.c's own file says which. Here, pieces left.
   if(B>=0)printf("%d,%d,%d,%d,%d,%.2f,%.2f\n",B,R,points,tetrises,last>1,sum,far);
   if(!more)break;B=block;R=race;points=tetrises=played=0;sum=far=0;
  }
  Board b={0};for(int y=20-height,k=at;y<20;y++,k+=3){int r;assert(sscanf(line+k,"%3x",&r)==1);for(int j=0;j<10;j++)if(r>>(9-j)&1)flip(&b,y,j);}
  double w[7],d[7],mean=0,deep=0;
#if GENERATOR || PRUNER || WITHGEN
  showGame(&b,left);
#endif
  for(int p=0;p<7;p++){w[p]=worth(&b,p,left<PLAN?left:PLAN,look,d+p);mean+=w[p]/7;deep+=d[p]/7;}
  sum+=w[piece]-mean;if(look)far+=d[piece]-deep;
  points+=got;tetrises+=got==1200;played++;last=left;pieces++; // the only landing that pays 1200 is a Tetris
 }
 fprintf(stderr,"%.1f us a piece, %ld pieces\n",1e6*(clock()-start)/CLOCKS_PER_SEC/pieces,pieces);
}
