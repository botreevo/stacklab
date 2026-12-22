// CENTRED=1 pays 300 for a Tetris outside the middle two columns and 1,200 inside them, and changes no other score.
#include "zen.c"
int main(void){
 initTables();
 for(int well=0;well<10;well++)for(int lift=0;lift<3;lift++){
  Board b={0};
  for(int i=0;i<4+lift;i++)for(int j=0;j<10;j++)if(i<lift?j!=(well+5)%10:j!=well)flip(&b,19-i,j); // rows with a gap elsewhere under the well
  Board a[MAXC];int n=choices(&b,0,a),tetrises=0;
  for(int k=0;k<n;k++){
   int got=a[k].score-b.score;
   if(a[k].tetrises){tetrises++;assert(got==(well==4||well==5?1200:300));}
   else assert(got==LINE_SCORES[a[k].linesCleared]);
  }
  assert(tetrises==1);
 }
 // whole games: the score is the plain one less 900 for each Tetris outside the middle
 Pieces r={12345};long plain=0,paid=0,middle=0,edge=0;
 for(int g=0;g<3000;g++){
  Board b={0};int well=g%10;
  for(int i=0;i<5;i++)for(int j=0;j<10;j++)if(j!=well)flip(&b,19-i,j);
  for(int t=0;t<30&&!b.finished;t++){
   Board a[MAXC];int n=choices(&b,nextPiece(&r),a),best=0;if(!n)break;
   best=(int)(uniform(&r)*n);for(int k=0;k<n;k++)if(a[k].tetrises>b.tetrises)best=k; // random, but takes every Tetris
   Board c=a[best];int lines=c.linesCleared-b.linesCleared,column=-1;
   if(lines==4)for(int j=0;j<10;j++){int open=1;for(int i=0;i<20;i++)if(__builtin_popcount(b.rows[i])==9&&!getCell(&b,i,j))open++;if(open>4)column=j;}
   plain+=LINE_SCORES[lines];paid+=c.score-b.score;if(lines==4){if(column==4||column==5)middle++;else edge++;}
   b=c;
  }
 }
 assert(middle>20&&edge>20&&plain-paid==900*edge);
 printf("centred scoring passed: %ld middle Tetrises, %ld others\n",middle,edge);
}
