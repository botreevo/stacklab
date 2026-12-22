// Which landings does a board have that its mirror image lacks? Plays greedy 340-piece games with a network and, at
// every decision, lists the boards each piece can make from the board and, mirrored back, from its reflection.
// usage: sides GAMES model.bin
#define ONLYVAL
#include "eval.c"
static int same(const Board *a,const Board *b){return !memcmp(a->rows,b->rows,sizeof a->rows)&&a->score==b->score&&a->finished==b->finished;}
int main(int argc,char **argv){
 assert(argc==3);setup(argc,argv);int games=atoi(argv[1]);
 static const int other[7]={0,1,3,2,5,4,6};const char *name="IOJLSZT";
 long well[10]={0},turns=0,all[7]={0},here[7]={0},there[7]={0},boards[7]={0},best[7]={0},gridHere[7][4]={0},gridThere[7][4]={0};double gain[7]={0},lose[7]={0};long any=0;
 for(int g=0;g<games;g++){
  Pieces rng={(uint32_t)(1000003u*g+17)};Board b={0};
  for(int left=340;left>1&&!b.finished;left--){
   b.score=b.linesCleared=b.tetrises=0;Board m=flipped(b);turns++;int differs=0;{int low=0;for(int j=1;j<10;j++)if(bitLength(b.cols[j])<bitLength(b.cols[low]))low=j;well[low]++;}
   for(int p=0;p<7;p++){
    static Board x[MAXC],y[MAXC];int pg[MAXC],pr[MAXC],pc[MAXC],h[10],qg[MAXC];
    int n=placements(&b,p,pg,pr,pc,h);for(int i=0;i<n;i++)x[i]=after(&b,pg[i],pr[i],pc[i]);
    int k=placements(&m,other[p],qg,pr,pc,h);for(int i=0;i<k;i++)y[i]=flipped(after(&m,qg[i],pr[i],pc[i]));
    double both=-INFINITY,mine=-INFINITY,its=-INFINITY;int a=0,c=0;all[p]+=n;
    for(int i=0;i<n;i++){int f=0;for(int j=0;j<k&&!f;j++)f=same(x+i,y+j);double v=x[i].score+value(x[i],left-1);
     if(f){if(v>both)both=v;}else{a++;if(v>mine)mine=v;for(int r=0;r<4;r++)if(GRIDS[p*4+r]==pg[i]){gridHere[p][r]++;break;}}}
    for(int j=0;j<k;j++){int f=0;for(int i=0;i<n&&!f;i++)f=same(x+i,y+j);if(f)continue;c++;double v=y[j].score+value(y[j],left-1);if(v>its)its=v;
     for(int r=0;r<4;r++)if(GRIDS[other[p]*4+r]==qg[j]){gridThere[p][r]++;break;}}
    here[p]+=a;there[p]+=c;boards[p]+=a||c;differs|=a||c;
    if(mine>both&&both>-INFINITY){best[p]++;gain[p]+=mine-both;}
    if(its>both&&both>-INFINITY)lose[p]+=its-both;
   }
   any+=differs;b=play(b,nextPiece(&rng),left);
  }
 }
 printf("lowest column, share of boards:");for(int j=0;j<10;j++)printf(" %.0f%%",100.*well[j]/turns);puts("");
 printf("%ld boards; %.1f%% have a difference for at least one piece\npiece,landings a board,only here,only on the reflection,boards that differ %%,best move is only here %%,points gained a decision,points missed a decision,only here by rotation 0 1 2 3,only there by its rotation 0 1 2 3\n",turns,100.*any/turns);
 for(int p=0;p<7;p++){printf("%c,%.2f,%.4f,%.4f,%.2f,%.3f,%.3f,%.3f,",name[p],(double)all[p]/turns,(double)here[p]/turns,(double)there[p]/turns,100.*boards[p]/turns,100.*best[p]/turns,gain[p]/turns,lose[p]/turns);
  for(int r=0;r<4;r++)printf("%ld ",gridHere[p][r]);printf(",");for(int r=0;r<4;r++)printf("%ld ",gridThere[p][r]);puts("");}
}
