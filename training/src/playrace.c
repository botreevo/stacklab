// playrace FIRST LAST MODEL : races (blocks as race.c) by a player that plays its close calls out while it plays (PLAN.md, "How many Tetrises are left to win by judging moves better?")
// ADAPT, PRICE: the ordinary player. Its choice and up to three rivals within MARGIN points of it, two pieces ahead, are each played on
// up to K times with the same pieces by the cheaper player (ADAPT2, PRICE2) for WITHIN pieces, luck out as in headroom.c. The race's own pieces to come aren't used.
// What a landing is worth: the playouts' mean and the search's gap (at most 0, as the deeper search chose the other), weighted by how far each is usually off:
// SPREAD points for the search, NOISE for one playout. After each 16 playouts a landing more than DROP errors behind the best is dropped.
// Prints race.c's lines with, at the end, moves with a rival, moves changed, playouts, and seconds. TIMES and RACES as race.c. K=0 is the ordinary player.
#define main race_main
#include "race.c"
#undef main
#if !PRUNER || !ADAPTIVE || !TETRIS_ONLY
#error "build with -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1"
#endif
enum {Most=4,Batch=16};
static float env(const char *n,float d){return getenv(n)?atof(getenv(n)):d;}
static float pieceValues(const Board *b,int left,float *f){ // as in headroom.c
 float z[Scores],*scores=0,sum=0;if(b->finished||left<=0){memset(f,0,7*sizeof*f);return 0;}
 if(pruneReplies)prunePass(b,left,scores=z);
 for(int q=0;q<7;q++){Board a[MAXC];float u[MAXC];int o[1];f[q]=ranked(b,q,left-1,a,u,o,1,scores,0)?u[o[0]]:0;sum+=f[q];}
 return sum/7;
}
int main(int argc,char **argv){
 assert(argc==4);loadNetwork(argv[3]);pruneSetup();adaptiveSetup();
 __typeof__(fitted) strong=fitted;float strongPrice=price;setenv("ADAPT",getenv("ADAPT2"),1);setenv("PRICE",getenv("PRICE2"),1);
 adaptiveSetup();__typeof__(fitted) cheap=fitted;float cheapPrice=price;
 int K=env("K",64),within=env("WITHIN",10);float margin=env("MARGIN",35),spread=env("SPREAD",27),noise=env("NOISE",195),drop=env("DROP",2);
 FILE *times=getenv("TIMES")?fopen(getenv("TIMES"),"w"):0;if(times)fprintf(times,"block,race,left,piece,height,us,points,rows\n");
 int from=0,to=255;if(getenv("RACES"))assert(sscanf(getenv("RACES"),"%d-%d",&from,&to)==2&&from>=0&&to<256);
 printf("block,race,points,topped,tetrises,lines,pieces,nes,close,changed,playouts,seconds\n");
 for(int j=atoi(argv[1]);j<=atoi(argv[2]);j++)for(int i=from;i<=to;i++){
  Pieces r={47319980+j*256+i};Board b={0};int h=RACE_H,nes=0,close=0,changed=0;long played=0;static const int rule[5]={0,40,100,300,1200};clock_t start=clock();
  for(;h>0&&!b.finished;h--){
   int piece=nextPiece(&r);Board before=b;showGame(&b,h);fitted=strong;price=strongPrice;Board chosen=decide(b,piece,h);
   if(K&&h>1&&!chosen.finished){
    Board a[MAXC],c[Most]={chosen};float v[MAXC],gap[Most]={0};int n=choices(&b,piece,a),k=1;
    float own=(chosen.score-b.score)+ahead(chosen,h-1,1);
    for(int x=0;x<n;x++)v[x]=a[x].finished||!memcmp(a[x].rows,chosen.rows,sizeof chosen.rows)?-INFINITY:(a[x].score-b.score)+ahead(a[x],h-1,1)-own;
    while(k<Most&&n){int m=0;for(int x=0;x<n;x++)if(v[x]>v[m])m=x;if(!(v[m]>-margin))break;c[k]=a[m];gap[k++]=fminf(v[m],0);v[m]=-INFINITY;}
    if(k>1){
     close++;fitted=cheap;price=cheapPrice;double sum[Most]={0};int in[Most]={1,1,1,1},alive=k,best=0;
     for(int t=0;t<K&&alive>1;){
      for(int e=t+Batch;t<e;t++)for(int x=0;x<k;x++)if(in[x]){
       Pieces q={(uint32_t)mix64(((uint64_t)(uint32_t)(47319980+j*256+i)<<32)+h*65536ull+t+0x9b1a7ull)};Board s=c[x];int left=h-1;float luck=0,f[7];played++;
       for(int u=0;;u++){
        float mean=pieceValues(&s,left,f);if(s.finished||left<=0||u>=within){sum[x]+=(s.score-b.score)-luck+mean;break;}
        int y=nextPiece(&q);luck+=f[y]-mean;showGame(&s,left);s=adaptive(s,y,left);left--;
       }
      }
      float w=spread*spread/(spread*spread+noise*noise/t),off=spread*sqrtf(1-w),worth[Most];best=-1;
      for(int x=0;x<k;x++)if(in[x]){worth[x]=w*sum[x]/t+(1-w)*gap[x];if(best<0||worth[x]>worth[best])best=x;}
      for(int x=0;x<k;x++)if(in[x]&&worth[x]<worth[best]-drop*off){in[x]=0;alive--;}
     }
     if(best){changed++;chosen=c[best];}
    }
   }
   b=chosen;nes+=rule[b.linesCleared-before.linesCleared];
   if(times){
    fprintf(times,"%d,%d,%d,%d,%d,0,%d,",j,i,h,piece,maxHeight(&before),b.score-before.score);
    for(int y=20-maxHeight(&before);y<20;y++)fprintf(times,"%03x",before.rows[y]);
    fputc('\n',times);
   }
  }
  printf("%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%ld,%.1f\n",j,i,b.score,b.finished,b.tetrises,b.linesCleared,RACE_H-h,nes,close,changed,played,(double)(clock()-start)/CLOCKS_PER_SEC);fflush(stdout);
 }
}
