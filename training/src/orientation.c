/* How differently does a network value a board and its mirror image? The game treats the two alike except on the few
   boards where some piece has a landing that its reflection lacks (tests/sides.c). Those are left out.
   usage: orientation GAMES model.bin [model.bin ...]          one CSV line per model, points as in the game
   Plays greedy games of PLAY_H pieces with each network as it is, on development pieces of its own, and at every
   decision compares the network with its exact mirror image:
     gap            value of the board minus value of its reflection: mean, its standard error over games, and spread
     moves_differ   share of decisions in which the two choose different resulting boards, in percent
     cost           what the mirror image's choice loses by the network's own values, mean over all decisions
     cost_changed   the same over only the decisions that differ
     cost_mirror    what the network's own choice loses by the mirror image's values, mean over all decisions
     left, right    share of boards whose lowest column is at that edge, in percent
   Build like race, with the network's shape and PLAY_H, for example
     gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 \
      -DSPATIAL=1 -DDELTA=2 -DPLAY_H=340 src/orientation.c -lm -o orientation */
#define ONLYVAL
#include "eval.c"
static float both(Board b,int h,float *mirror){
 Cache c;if(b.finished||!h)return *mirror=0;
 b.horizon=h;Board m=flipped(b);*mirror=1000*network(&m,0,&c);return 1000*network(&b,0,&c);
}
static int same(const Board *a,const Board *b){return a->finished==b->finished&&a->score==b->score&&!memcmp(a->rows,b->rows,sizeof a->rows);}
static int inside(const Board *a,const Board *set,int n){for(int i=0;i<n;i++)if(same(a,set+i))return 1;return 0;}
// Does every piece make the same boards from b as, mirrored back, from its reflection?
static int fair(const Board *b){
 static const int other[7]={0,1,3,2,5,4,6};static Board x[MAXC],y[MAXC];Board m=flipped(*b);
 for(int p=0;p<7;p++){
  int n=choices(b,p,x),k=choices(&m,other[p],y);for(int i=0;i<k;i++)y[i]=flipped(y[i]);
  for(int i=0;i<n;i++)if(!inside(x+i,y,k))return 0;
  for(int i=0;i<k;i++)if(!inside(y+i,x,n))return 0;
 }
 return 1;
}
int main(int argc,char **argv){
 if(argc<3){fprintf(stderr,"usage: %s GAMES model.bin [model.bin ...]\n",argv[0]);return 2;}
 int games=atoi(argv[1]);
 puts("model,games,boards,left_out,gap,gap_se,gap_spread,moves_differ,cost,cost_changed,cost_mirror,left,right");
 for(int f=2;f<argc;f++){
  char *args[]={"","0",argv[f]};setup(3,args);
  long turns=0,used=0,differ=0,left=0,right=0;double sum=0,squares=0,cost=0,costMirror=0,*mean=calloc(games,sizeof *mean);int *seen=calloc(games,sizeof *seen);
  for(int g=0;g<games;g++){
   Pieces rng={1000003u*g+17};Board b={0};
   for(int h=PLAY_H;h>0&&!b.finished;h--){
    Board a[MAXC];int n=choices(&b,nextPiece(&rng),a),i=0,j=0;if(!n)break;
    float u[MAXC],w[MAXC];
    for(int k=0;k<n;k++){float m;u[k]=a[k].score-b.score+both(a[k],h-1,&m);w[k]=a[k].score-b.score+m;if(u[k]>u[i])i=k;if(w[k]>w[j])j=k;}
    int low=0;for(int k=1;k<10;k++)if(bitLength(b.cols[k])<bitLength(b.cols[low]))low=k;
    turns++;left+=low==0;right+=low==9;
    if(fair(&b)){
     float m,d=both(b,h,&m);d-=m;used++;sum+=d;squares+=(double)d*d;mean[g]+=d;seen[g]++;
     if(!same(a+i,a+j)){differ++;cost+=u[i]-u[j];costMirror+=w[j]-w[i];}
    }
    b=a[i];
   }
  }
  double gap=sum/used,se=0;for(int g=0;g<games;g++){double d=mean[g]-gap*seen[g];se+=d*d;} // a ratio of sums, clustered by game
  printf("%s,%d,%ld,%ld,%.1f,%.1f,%.1f,%.2f,%.2f,%.1f,%.2f,%.0f,%.0f\n",argv[f],games,used,turns-used,gap,sqrt(se*games/(games-1.))/used,sqrt(squares/used-gap*gap),
   100.*differ/used,cost/used,differ?cost/differ:0,costMirror/used,100.*left/turns,100.*right/turns);fflush(stdout);
  free(mean);free(seen);
 }
}
