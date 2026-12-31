/* RARE=1 in the build: some training games go looking for boards that training has seldom met (PLAN.md, "Boards the network rarely meets").
   A count is kept of how often training meets each kind of board: the outline of its stack in five pairs of columns, its well, how high it is and how many cells
   are covered. Old counts fade by half every 1,000 updates. In a seeking spell of 1 to RareLong pieces the move is the landing whose board is of the rarest kind:
   nine times in ten among those worth at most a Tetris less than the best (five at most), else among the better half of the list. Then ordinary play goes on from there.
   What a board is worth is always learnt from its own best landings, so the seeking moves themselves are never taught as good.
   RARE_SHARE (environment, .1) is the share of the moves outside the bank that seek, about. */
enum {RareKinds=3125*11*4*5,RareLong=20};
static struct {float met[RareKinds];int spell[Streams];Pieces dice;} rare;static double rareShare=.1;static long rareMoves,rareNew; // since the last line of the log
static int rareKind(const Board *b){
 int h[10],covered=0,sum=0,at=0,well=10,deep=2;
 for(int i=0;i<10;i++){h[i]=bitLength(b->cols[i]);sum+=h[i];covered+=h[i]-__builtin_popcount(b->cols[i]);}
 for(int i=0;i<10;i++){int l=i?h[i-1]:20,r=i<9?h[i+1]:20,d=(l<r?l:r)-h[i];if(d>deep){deep=d;well=i;}}
 for(int i=0;i<5;i++){int d=5*(h[2*i]+h[2*i+1])-sum;at=at*5+(d<-30?0:d<-10?1:d<=10?2:d<=30?3:4);} // ten times how far the pair is from the mean
 int level=sum/40;return ((at*11+well)*4+(covered>3?3:covered>1?2:covered))*5+(level>4?4:level);
}
static void rareFade(void){for(int i=0;i<RareKinds;i++)rare.met[i]*=.5f;}
static Board rareMove(const Board *b,int piece,int j,Board own){ // where the game of stream j really goes: own, the best, or somewhere rare
 int kind=rareKind(b);if(rare.met[kind]<1)rareNew++;rare.met[kind]++;
 double u=uniform(&rare.dice);
 if(j<bankStreams||spoil[j]){rare.spell[j]=0;return own;}
 if(!rare.spell[j]){if(u*(RareLong+1)/2*(1-rareShare)<rareShare)rare.spell[j]=1+(int)(uniform(&rare.dice)*RareLong);else return own;}
 rare.spell[j]--;rareMoves++;
 Board c[MAXC];double v[MAXC];int n=choices(b,piece,c),order[MAXC],k=0,far=uniform(&rare.dice)<.1;Base base;Cache scratch;ready(b,&s.target,&slow,&base,&scratch);
 for(int i=0;i<n;i++)if(!c[i].finished){
  Pair p;p.points=bothAt(&base,c+i,&s.target,&slow,&p.risk);v[i]=c[i].score-b->score+1000.*p.points-price*exp(p.risk);
  int at=k++;while(at&&v[order[at-1]]<v[i]){order[at]=order[at-1];at--;}order[at]=i;
 }
 if(!k)return own;
 int most=far?(k+1)/2:k<5?k:5,best=0;double least=INFINITY;
 for(int i=0;i<most&&(far||v[order[i]]>v[order[0]]-1200);i++){float m=rare.met[rareKind(c+order[i])];if(m<least){least=m;best=i;}}
 return c[order[best]];
}
