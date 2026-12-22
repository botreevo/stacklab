// PRUNE_VIEW=1 must give each landing the score that the pruner gives its reflection on the reflected board.
#define main raceMain
#include "../src/race.c"
#undef main
int main(int argc,char **argv){
 assert(argc==2);initTables();assert(prunerLoad(argv[1]));turnLandings();
 static const int other[7]={0,1,3,2,5,4,6};Pieces rng={3};Board b={0};long same=0,boards=0;
 for(int i=0;i<LANDINGS;i++)if(turnedLanding[i])assert(turnedLanding[turnedLanding[i]]==i);
 for(int t=0;t<4000;t++){
  Board m=flipped(b);float a[Scores],z[Scores];showGame(&b,100);pruneView=1;prunePass(&b,100,a);pruneView=0;prunePass(&m,100,z);boards++;
  for(int p=0;p<7;p++){
   int g[MAXC],r[MAXC],c[MAXC],h[10],G[MAXC],R[MAXC],C2[MAXC],H2[10],n=placements(&b,p,g,r,c,h),k=placements(&m,other[p],G,R,C2,H2);
   for(int i=0;i<n;i++){Board x=after(&b,g[i],r[i],c[i]);float best=INFINITY; // the same board can come from two landings
    int found=0;for(int j=0;j<k;j++){Board y=flipped(after(&m,G[j],R[j],C2[j]));if(memcmp(x.rows,y.rows,sizeof x.rows))continue;
     found=1;float d=fabsf(a[landing(h,p,g[i],r[i],c[i])]-z[landing(H2,other[p],G[j],R[j],C2[j])]);if(d<best)best=d;}
    if(found){assert(best==0);same++;}}
  }
  Board x[MAXC];int n=choices(&b,nextPiece(&rng),x);if(!n){b=(Board){0};continue;}b=x[(int)(uniform(&rng)*n)];if(b.finished)b=(Board){0};
 }
 printf("%ld landings on %ld boards: the turned pruner's scores match\n",same,boards);
}
