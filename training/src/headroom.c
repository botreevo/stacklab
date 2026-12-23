// headroom SEED POSITIONS PLAYOUTS model : how much better could the strongest player's choices be?
// The player (ADAPT, PRICE) plays 340-piece races. Now and then its choice and the next best three landings are each
// played on with the same pieces by a cheaper setting (ADAPT2, PRICE2). The luck of the pieces is taken out: with f(p) the
// best one-piece value for piece p, f(drawn)-mean f is subtracted at every step. Its mean is zero whatever the network
// says, so this lowers the noise without bias. After 0, 3, 10, 30, 100 pieces and at the end of the race, the network's
// one-piece value stands in for the rest.
// One line a playout: position,race,left,height,holes,piece,candidates,candidate (0 = the player's choice),search value,playout, then six values, relative
// to the board's score before the move. GAP=75 leaves out landings valued that far below the choice two pieces ahead; a
// position with none left prints one line with candidates 1. WITHIN=100 stops playouts there; the last value is then the one at 100.
// STEP=34 is the pieces between positions; LAST=60 takes them only from a race's last 60.
// BOARDS=file also writes a line a landing: position,race,left,piece,candidate,search value,points of the move, the board before
// and the board after it, each 20 rows of 3 hex digits from the top, bit 9-x for column x. With PLAYOUTS 0 it writes only those.
// DEEP=file,PRICE,MASS also asks the player's search at that price, pruning to MASS, for its choice at each position. It joins the
// landings if it isn't one already, and the file gets position,race,left,candidate (0: the same as the player's).
// DIFFER=1, with DEEP, takes only positions where that search chooses another landing, which then takes the last rival's place if there are four.
// The rest are passed over: the race goes on, and STEP later another is looked at.
// THIN=3 plays on only one in three of the positions that have fewer than two holes and where no landing compared makes a new one.
// Those hold little of what better choices would win (RESULTS.md, "Where the rest of the headroom is"). The others print nothing.
#define main race_main
#include "race.c"
#undef main
#if !PRUNER || !ADAPTIVE
#error "build with -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3"
#endif
enum {Marks=6,Most=4};
static void forget(void){ // values worked out with other pruning
#if MEMO
 memset(memo,0,sizeof memo);
#endif
}
static const int mark[Marks]={0,3,10,30,100,RACE_H};
static float pieceValues(const Board *b,int left,float *f){ // as ahead(b,left,0), keeping each piece's value
 float z[Scores],*scores=0,sum=0;if(b->finished||left<=0){memset(f,0,7*sizeof*f);return 0;}
 if(pruneReplies)prunePass(b,left,scores=z);
 for(int q=0;q<7;q++){Board a[MAXC];float u[MAXC];int o[1];f[q]=ranked(b,q,left-1,a,u,o,1,scores,0)?u[o[0]]:0;sum+=f[q];}
 return sum/7;
}
static int holesIn(const Board *b){int n=0;for(int j=0;j<10;j++)n+=bitLength(b->cols[j])-__builtin_popcount(b->cols[j]);return n;}
int main(int argc,char **argv){
 int thin=getenv("THIN")?atoi(getenv("THIN")):1;
 assert(argc==5);loadNetwork(argv[4]);pruneSetup();adaptiveSetup();
 __typeof__(fitted) strong=fitted;float strongPrice=price;setenv("ADAPT",getenv("ADAPT2"),1);setenv("PRICE",getenv("PRICE2"),1);
 adaptiveSetup();__typeof__(fitted) cheap=fitted;float cheapPrice=price;
 uint32_t seed=atoi(argv[1]);int want=atoi(argv[2]),playouts=atoi(argv[3]),within=getenv("WITHIN")?atoi(getenv("WITHIN")):RACE_H;int from=getenv("LAST")?RACE_H-atoi(getenv("LAST")):0,step=getenv("STEP")?atoi(getenv("STEP")):34;float gap=getenv("GAP")?atof(getenv("GAP")):INFINITY;
 FILE *boards=getenv("BOARDS")?fopen(getenv("BOARDS"),"w"):0;
 int differ=getenv("DIFFER")&&atoi(getenv("DIFFER"));FILE *deep=0;float deepPrice=0,deepMass=0,mass=massReplies;
 if(getenv("DEEP")){char path[400];assert(sscanf(getenv("DEEP"),"%399[^,],%f,%f",path,&deepPrice,&deepMass)==3);deep=fopen(path,"w");assert(deep);}
 Pieces g={(uint32_t)mix64(seed+0x4ead400dull)};
 for(int position=0,race=0;position<want;race++){
  Pieces p={(uint32_t)mix64(((uint64_t)seed<<32)+race+0x51ull)};Board b={0};int next=from+(int)(uniform(&g)*step);
  for(int h=RACE_H;h>1&&!b.finished&&position<want;h--){
   int piece=nextPiece(&p);showGame(&b,h);fitted=strong;price=strongPrice;Board chosen=adaptive(b,piece,h);
   if(RACE_H-h==next&&!chosen.finished){
    next+=step;Board a[MAXC],c[Most+1]={chosen};float v[MAXC],own[Most+1];int n=choices(&b,piece,a),k=1;
    for(int i=0;i<n;i++)v[i]=a[i].finished?-INFINITY:(a[i].score-b.score)+ahead(a[i],h-1,1);
    own[0]=(chosen.score-b.score)+ahead(chosen,h-1,1);
    for(int i=0;i<n;i++)if(!memcmp(a[i].rows,chosen.rows,sizeof chosen.rows))v[i]=-INFINITY;
    while(k<Most){int m=0;for(int i=0;i<n;i++)if(v[i]>v[m])m=i;if(!(v[m]>own[0]-gap))break;c[k]=a[m];own[k++]=v[m];v[m]=-INFINITY;}
    if(deep){
     price=deepPrice;massReplies=deepMass;forget();Board d=adaptive(b,piece,h);price=strongPrice;massReplies=mass;forget();int j=0;
     while(j<k&&memcmp(c[j].rows,d.rows,sizeof d.rows))j++;
     if(differ&&!j){b=chosen;continue;}
     if(j==k){if(differ&&k==Most)j=--k;c[k]=d;own[k++]=d.finished?-1e6f:(d.score-b.score)+ahead(d,h-1,1);}
     fprintf(deep,"%d,%d,%d,%d\n",position,race,h,j);fflush(deep);
    }
    int hi=maxHeight(&b),holes=holesIn(&b),risky=holes>1;for(int i=0;i<k;i++)risky|=holesIn(c+i)>holes;
    int skip=k>1&&!risky&&mix64(((uint64_t)seed<<32)+position+0x7417ull)%thin!=0;
    if(boards)for(int i=0;i<k;i++){
     fprintf(boards,"%d,%d,%d,%d,%d,%.1f,%d,",position,race,h,piece,i,own[i],c[i].score-b.score);
     for(int y=0;y<20;y++)fprintf(boards,"%03x",b.rows[y]);
     fputc(',',boards);for(int y=0;y<20;y++)fprintf(boards,"%03x",c[i].rows[y]);
     fputc('\n',boards);
    }
    fitted=cheap;price=cheapPrice;
    if(k==1)printf("%d,%d,%d,%d,%d,%d,1,0,%.1f,0,,,,,,\n",position,race,h,hi,holes,piece,own[0]);
    else if(!skip)for(int r=0;r<playouts;r++)for(int i=0;i<k;i++){
     Pieces q={(uint32_t)mix64(((uint64_t)(seed*4096u+position)<<32)+r+0xabcull)};Board s=c[i];int left=h-1,at=0;
     float luck=0,f[7],out[Marks];
     for(int t=0;;t++){
      float mean=pieceValues(&s,left,f);int end=s.finished||left<=0||t>=within;
      while(at<Marks&&(t==mark[at]||end))out[at++]=(s.score-b.score)-luck+mean;
      if(end)break;
      int x=nextPiece(&q);luck+=f[x]-mean;showGame(&s,left);s=adaptive(s,x,left);left--;
     }
     printf("%d,%d,%d,%d,%d,%d,%d,%d,%.1f,%d",position,race,h,hi,holes,piece,k,i,own[i],r);for(int m=0;m<Marks;m++)printf(",%.1f",out[m]);putchar('\n');
    }
    fflush(stdout);position++;
   }
   b=chosen;
  }
 }
}
