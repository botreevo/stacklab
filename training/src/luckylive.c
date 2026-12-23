/* Luck in endless play: every piece is dealt as the first of a fresh stretch of H = 340 pieces with luck z.

   luckylive MODEL SEED PIECES Z SIGMA LIFE     PRICE as in both.c; build with the TETRIS_ONLY the network was trained with

   A stretch's outcome is its Tetrises and what the board left behind is worth, with a death at the bottom, ranked among the
   player's stretches at even odds. The dealer is the player's own network, so nothing has to be learned:
     the chance of dying within H from piece i, r, is the network's risk (which looks about 100 pieces ahead) with the rest of H at
     the player's usual LIFE; p is that chance on an average board, 1 - exp(-H/LIFE);
     alive, the outcome moves by what the piece is worth in Tetrises, v, against the SIGMA it usually varies by.
   Piece i is dealt in proportion to (1-r) A exp(z (v - average v) / SIGMA) + r k, where k = Phi(Phi^-1(p) - z) / p is what luck z
   multiplies the chance of a death by, and A does the same for staying alive. The player should then die k times as often. Z = 0 is
   even odds whatever SIGMA is. If the network foresees only part of that, SIGMA should be the square of the first number on stderr over
   the true spread, or the luck dealt falls short. PIECES are dealt in all, and the life under way at the end is unfinished.

   DEATHS=k in the environment replaces that k, and DEATHS=1 with a SIGMA is luck in Tetrises alone.

   A line for each stretch of up to H pieces, cut short by a death: life,pieces,tetrises,value gained by the board,luck,died,
   lowest odds of any piece,highest,nats. Values and luck are in Tetrises; luck is the sum of v - average v over the pieces dealt. An average v is over the pieces
   in proportion to 1 - r.
   On stderr, for SIGMA and the risk's honesty at even odds: root of H x the average variance of v over the seven, and the average risk. */
#define TESTING
#include "both.c"
#undef TESTING
#ifndef TETRIS_ONLY
#error "build with -DTETRIS_ONLY=1"
#endif
enum {Stretch=340};
static double normal(double x){return .5*erfc(-x/M_SQRT2);}
static double rank(double p){double a=-12,b=12;for(int i=0;i<80;i++){double m=(a+b)/2;if(normal(m)<p)a=m;else b=m;}return (a+b)/2;}
int main(int argc,char **argv){
 assert(argc==7);initTables();initBasis();readNet(argv[1],&s.target);build(&s.target,&slow);setPrice(atof(getenv("PRICE")));refresh();
 uint32_t seed=strtoul(argv[2],0,10);long most=atol(argv[3]);double z=atof(argv[4]),sigma=atof(argv[5]),life=atof(argv[6]),p=1-exp(-Stretch/life),k=getenv("DEATHS")?atof(getenv("DEATHS")):normal(rank(p)-z)/p,A=(1-k*p)/(1-p),rest=1-exp(-(Stretch-1/(1-DISCOUNT))/life);
 const double tetris=LINE_SCORES[4]*.001;assert(life>Stretch&&sigma>0&&tetris>0);
 Pieces dice={seed*2654435761u^0x7f4a7c15u};Board b={0};long lives=0,n=0;double variance=0,risk=0;
 int pieces=0,made=0;double luck=0,low=1,high=0,nats=0,start=0;float unused;Base first;Cache scratch;b.horizon=1;ready(&b,&s.target,&slow,&first,&scratch);
 const double empty=bothAt(&first,&b,&s.target,&slow,&unused)/tetris;double value=empty; // what the board is worth
 for(;n<most;n++){
  Board next[7];double v[7],r[7],odds[7],mean=0,all=0,square=0,safe=0;b.horizon=1;Base base;Cache c;ready(&b,&s.target,&slow,&base,&c);
  for(int i=0;i<7;i++){Pair x=pick(&b,i,&s.target,&slow,&base,next+i);v[i]=x.points/tetris;r[i]=next[i].finished?1:exp(x.risk);risk+=r[i]/7;safe+=1-r[i];mean+=(1-r[i])*v[i];}
  if(safe>0)mean/=safe;
  for(int i=0;i<7;i++){double d=v[i]-mean,all340=r[i]+(1-r[i])*rest;square+=(1-r[i])*d*d/7;all+=odds[i]=(1-all340)*A*exp(z*d/sigma)+all340*k;}
  variance+=square;int q=0;double at=uniform(&dice);for(int i=0;i<7;i++){odds[i]/=all;low=fmin(low,odds[i]);high=fmax(high,odds[i]);nats+=odds[i]>0?odds[i]*log(7*odds[i]):0;}
  while(q<6&&(at-=odds[q])>=0)q++;
  if(!pieces)start=value;
  luck+=v[q]-mean;pieces++;int died=next[q].finished;int four=!died&&next[q].linesCleared==4;made+=four;if(!died)value=v[q]-four;
  if(died||pieces==Stretch){
   printf("%ld,%d,%d,%.4f,%.4f,%d,%.5f,%.5f,%.4f\n",lives,pieces,made,value-start,luck,died,low,high,nats);
   pieces=made=0;luck=nats=0;low=1;high=0;
  }
  if(died){lives++;b=(Board){0};value=empty;}else{b=next[q];b.linesCleared=b.score=b.tetrises=0;}
 }
 fprintf(stderr,"z %g k %.4f sigma %.4f mean risk %.3e lives ended %ld pieces %ld\n",z,k,sqrt(Stretch*variance/n),risk/n,lives,n);
}
