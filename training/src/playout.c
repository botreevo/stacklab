// playout SEED PLAYOUTS WITHIN model < contested.txt : how good are given landings, by playing on from them?
// A line in: race left piece, then for each landing the points it scores, 1 if it ends the game, and the rows after it, as src/agree.c
// writes them. Every landing of a line meets the same pieces, which depend only on SEED, race, left and the playout's number, so a landing
// judged later meets them too. The player is the model with ADAPT and PRICE. The luck of the pieces is taken out as in src/headroom.c, which
// adds no bias. After 10 pieces and after WITHIN, or at the end of the race if that is sooner, the model's own one-piece value stands in for the rest.
// A line out: race left piece landings, then each landing's PLAYOUTS values after 10 pieces and its PLAYOUTS values after WITHIN, in points
// from before the move. ENDS=file also writes the board each playout stopped at: race left piece landing playout points left luck finished rows,
// where the value of a playout is points - luck + the value of the board with `left` pieces to come.
// With LATER=1 (src/eval.c), in races longer than the plan, the player prices the pieces after its plan at LATER_WORTH each, and the judge at LATER_TRUTH.
// playout value model < ends > values : the same playouts' values with another network's one-piece value at the end, one a line. The luck taken
// out along the way stays the player's own. Build it for that network's shape.
#define main race_main
#include "race.c"
#undef main
#if !PRUNER || !ADAPTIVE
#error "build with -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3"
#endif
#if LATER
static float worthPlayed,worthTrue;
#define WORTH(h,w) (laterWorth=(h)>PLAN?((h)-PLAN)*(w):0)
#else
#define WORTH(h,w)
#endif
#define PLANNED(h) ((h)<PLAN?(h):PLAN)
static float pieceValues(const Board *b,int left,float *f){ // as ahead(b,left,0), keeping each piece's value
 float z[Scores],*scores=0,sum=0;if(b->finished||left<=0){memset(f,0,7*sizeof*f);return 0;}
 if(pruneReplies)prunePass(b,left,scores=z);
 for(int q=0;q<7;q++){Board a[MAXC];float u[MAXC];int o[1];f[q]=ranked(b,q,left-1,a,u,o,1,scores,0)?u[o[0]]:0;sum+=f[q];}
 return sum/7;
}
static Board fromRows(const char *s){Board b={0};assert(strlen(s)==60);for(int i=0;i<20;i++){unsigned v;assert(sscanf(s+3*i,"%3x",&v)==1);for(int j=0;j<10;j++)if(v>>(9-j)&1)flip(&b,i,j);}return b;}
int main(int argc,char **argv){
 if(argc==3&&!strcmp(argv[1],"value")){
  loadNetwork(argv[2]);pruneSetup();int points,left,over;float luck;char rows[64];
  while(scanf("%*d %*d %*d %*d %*d %d %d %f %d %63s",&points,&left,&luck,&over,rows)==5){Board b=fromRows(rows);b.score=0;b.finished=over;float f[7];showGame(&b,left);printf("%.1f\n",points-luck+pieceValues(&b,left,f));}
  return 0;
 }
 assert(argc==5);loadNetwork(argv[4]);pruneSetup();adaptiveSetup();uint32_t seed=atoi(argv[1]);int n=atoi(argv[2]),within=atoi(argv[3]);assert(n>0&&n<=4096&&within>=10);
#if LATER
 worthPlayed=getenv("LATER_WORTH")?atof(getenv("LATER_WORTH")):0;worthTrue=getenv("LATER_TRUTH")?atof(getenv("LATER_TRUTH")):worthPlayed;
#endif
 FILE *ends=getenv("ENDS")?fopen(getenv("ENDS"),"w"):0;static char line[1<<16];static float at10[64][4096],at[64][4096];
 while(fgets(line,sizeof line,stdin)){
  int race,left,piece,at0,used,gain,end,k=0;char rows[64];assert(sscanf(line,"%d %d %d%n",&race,&left,&piece,&at0)==3);
  for(;sscanf(line+at0,"%d %d %63s%n",&gain,&end,rows,&used)==3;at0+=used,k++){
   assert(k<64);Board c=fromRows(rows);c.score=gain;c.finished=end;
   for(int r=0;r<n;r++){
    Pieces q={(uint32_t)mix64((mix64(((uint64_t)seed<<32)+race)^(uint64_t)left<<32)+r+0xabcull)};Board s=c;int h=left-1;float luck=0,f[7];
    for(int t=0;;t++){
     WORTH(h,worthTrue);if(RACE_H>PLAN)showGame(&s,PLANNED(h));float mean=pieceValues(&s,PLANNED(h),f);int stop=s.finished||h<=0||t>=within;
     if(t==10||(stop&&t<10))at10[k][r]=s.score-luck+mean;
     if(stop){at[k][r]=s.score-luck+mean;if(ends){fprintf(ends,"%d %d %d %d %d %d %d %.1f %d ",race,left,piece,k,r,s.score,h,luck,s.finished);for(int y=0;y<20;y++)fprintf(ends,"%03x",s.rows[y]);fputc('\n',ends);}break;}
     int x=nextPiece(&q);luck+=f[x]-mean;showGame(&s,PLANNED(h));WORTH(h,worthPlayed);s=adaptive(s,x,PLANNED(h));h--;
    }
   }
  }
  printf("%d %d %d %d",race,left,piece,k);
  for(int i=0;i<k;i++){for(int r=0;r<n;r++)printf(" %.1f",at10[i][r]);for(int r=0;r<n;r++)printf(" %.1f",at[i][r]);}
  putchar('\n');fflush(stdout);
 }
}
