/* Games of a match in one of the TurboStack app's rooms, each player on their own luck and all on one set of random draws (shared below, app-luck/luck.js in words).
   A game doesn't depend on who else plays, so players and levels are played one at a time and paired up afterwards.
     roomluck PLAYER SLIP PULL FIRST GAMES PIECES > file     PLAYER as in appluck.c, slips on that share of moves. DATA as there. JUDGE=next uses nes-value with the curve for the luck and the race score, not Zen #38. LATE=1 takes the odds from the board one move earlier
   Out, for each game: PIECES+1 int32: pieces landed, then after each the score as the room counts it, score + the judge's forecast - its forecast of an empty board, in points; then PIECES bytes, the pieces dealt
   (7 past the end). A stack over 15 rows or no room for the piece ends a game, with nothing to come.
     roomluck even SEED N      today's pieces and the shared ones at even odds, side by side
   gcc -std=gnu11 -O3 -march=native -ffast-math -w -Isrc src/roomluck.c -lm -o roomluck */
#define APPLUCK_PARTS
#include "appluck.c"
static uint32_t mix(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^x>>16;}
// The piece for one turn (from 0), given today's piece for it and the player's own odds. Seven waits, the piece with the shortest wait for its odds. Today's piece has the shortest wait of all, a seventh
// of an exponential, and each other one waits another exponential more: exactly how seven exponentials fall when that one is smallest
static int shared(uint32_t seed,int turn,int today,const double*p){
 double w[7];uint32_t h=mix(seed^mix(turn+0x3c6ef372u));for(int i=0;i<7;i++)w[i]=-log((mix(h+(uint32_t)i*0x9e3779b9u)+.5)/4294967296.);
 double first=w[today]/7,low=first/p[today];int k=today;for(int i=0;i<7;i++)if(i!=today){double e=(first+w[i])/p[i];if(e<low)low=e,k=i;}
 return k;}
int main(int argc,char**argv){
 initTables();zenOpen();distOpen();room=1;
 if(argc==4&&!strcmp(argv[1],"even")){Pieces r={(uint32_t)atoi(argv[2])};double p[7];for(int i=0;i<7;i++)p[i]=1./7;for(int n=0;n<atoi(argv[3]);n++){int t=(int)floor(uniform(&r)*7);printf("%d %d\n",t,shared(atoi(argv[2]),n,t,p));}return 0;}
 assert(argc==7);const char*by=getenv("JUDGE")?getenv("JUDGE"):"roll";Judge J=judge(by),P=judge(argv[1]);double slip=atof(argv[2]),pull=atof(argv[3]);int first=atoi(argv[4]),games=atoi(argv[5]),N=atoi(argv[6]),late=!!getenv("LATE");
 int same=P.zen==J.zen;static Look l,o;Board none={0};float empty=worth(J,&none);int32_t*out=malloc(4*N+4);uint8_t*dealt=malloc(N);
 for(int g=first;g<first+games;g++){
  Pieces r={(uint32_t)g},s={(uint32_t)g*2654435761u^0x51a95e11u};Board b={0};memset(dealt,7,N);double before[7];int n=0;
  for(int i=0;i<=N;i++)out[i]=0;
  while(n<N){
   int today=(int)floor(uniform(&r)*7);double p[7],top=-1e30;if(pull||same)look(J,&b,&l);
   if(pull){double now[7];for(int i=0;i<7;i++)now[i]=l.best[i]-b.score;if(!n||!late)memcpy(before,now,sizeof now);
    for(int i=0;i<7;i++)if(pull*before[i]>top)top=pull*before[i];double sum=0;for(int i=0;i<7;i++)sum+=p[i]=exp((pull*before[i]-top)/3700);for(int i=0;i<7;i++)p[i]/=sum;memcpy(before,now,sizeof now);
    today=shared(g,n,today,p);}
   int k=today,m;Board*a;static Board own[256];int at=0;dealt[n]=k;
   if(same)a=l.a[k],m=l.count[k],at=l.at[k];else{a=own;m=choices(&b,k,own);float v=-1e30;for(int i=0;i<m;i++){float q=worth(P,own+i);if(q>v)v=q,at=i;}}
   if(!m){b.finished=1;out[n]=out[n?n:0];break;}
   Board to=a[at];if(slip>0&&uniform(&s)<slip){Board near[MAXC];int f=nearLandings(&b,k,&to,near);if(f)to=near[(int)(uniform(&s)*f)];}
   b=to;n++;out[n]=lrintf(worth(J,&b)-empty);if(b.finished)break;}
  if(b.finished){for(int i=n;i<N;i++)out[i+1]=lrintf(b.score-empty);if(n)out[n]=lrintf(b.score-empty);}
  out[0]=b.finished?n:N+1;fwrite(out,4,N+1,stdout);fwrite(dealt,1,N,stdout);}
}
