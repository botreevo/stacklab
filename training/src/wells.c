#define ONLYVAL 1
#include "eval.c"
/* usage: wells 0 model.bin [...]
   Continuous play, 24,000 pieces. Prints Tetrises per well column 0-9, mean column heights,
   then how many consecutive Tetrises on a board changed column, out of how many. */
int main(int argc,char**argv){
 setup(argc,argv); /* argv[1] ignored as block, models from argv[2] */
 enum{P=8};Pieces rng[P],rep={777};Board board[P]={0};long well[10]={0},sw=0,pairs=0;int last[8];for(int i=0;i<8;i++)last[i]=-1;double hsum[10]={0};long hn=0;
 for(int i=0;i<P;i++)rng[i].state=5550000+i;
 for(int t=-300;t<3000;t++){
  int good[P],n=0;
  for(int i=0;i<P;i++){
   Board b=board[i],a=play(b,nextPiece(rng+i),PLAY_H);
   if(t>=0){
    if(a.score-b.score==1200){int c[10]={0};for(int r=0;r<20;r++)if(__builtin_popcount(b.rows[r])==9)for(int j=0;j<10;j++)if(!getCell(&b,r,j))c[j]++;
     int bj=0;for(int j=1;j<10;j++)if(c[j]>c[bj])bj=j;well[bj]++;if(last[i]>=0){pairs++;sw+=last[i]!=bj;}last[i]=bj;}
    for(int j=0;j<10;j++)hsum[j]+=bitLength(b.cols[j]);hn++;
   }
   board[i]=a;if(!a.finished)good[n++]=i;
  }
  for(int i=0;i<P;i++)if(board[i].finished)board[i]=board[good[(int)(uniform(&rep)*n)]];
 }
 for(int j=0;j<10;j++)printf("%ld%c",well[j],j<9?',':',');
 for(int j=0;j<10;j++)printf("%.2f,",hsum[j]/hn);printf("%ld,%ld\n",sw,pairs);
}
