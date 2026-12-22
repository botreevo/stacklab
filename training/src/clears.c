#define ONLYVAL 1
#include "eval.c"
/* usage: clears BLOCK model.bin [...]
   The continuous play of eval.c, same streams and pieces, split by stack height before the move:
   height,pieces,points,deaths,singles,doubles,triples,tetrises */
int main(int argc,char **argv){
 if(argc<3){fprintf(stderr,"usage: %s block model.bin [model.bin ...]\n",argv[0]);return 2;}
 setup(argc,argv);
 enum {P=8, replacement=72689201, start=93172210};
 int j=atoi(argv[1]);assert(j>=0 && j<1000000);
 Pieces rng[P],rep={replacement+j};Board board[P]={0};long seen[21][8]={0};
 for(int i=0;i<P;i++)rng[i].state=start+j*P+i;
 for(int t=-1000;t<2500;t++){
  int good[P],n=0;
  for(int i=0;i<P;i++){
   Board b=board[i],a=play(b,nextPiece(rng+i),PLAY_H);
   if(t>=0){
    long *z=seen[maxHeight(&b)];int lines=a.linesCleared-b.linesCleared;
    assert(lines>=0 && lines<=4 && a.score-b.score==LINE_SCORES[lines]);
    z[1]++;z[2]+=a.score-b.score;z[3]+=a.finished;if(lines)z[3+lines]++;
   }
   board[i]=a;if(!a.finished)good[n++]=i;
  }
  assert(n);
  for(int i=0;i<P;i++)if(board[i].finished)board[i]=board[good[(int)(uniform(&rep)*n)]];
 }
 for(int h=0;h<=20;h++){printf("%d",h);for(int k=1;k<8;k++)printf(",%ld",seen[h][k]);puts("");}
}
