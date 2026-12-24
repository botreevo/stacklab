/* Step 1's player (goals.c) weakened by dropping units of its network while it plays.
     dropplay FIRST GAMES GOAL SHARE MODEL     a line a game: game,goal,made,won,final,topped,changed,moves. won: the goal was made. made: Tetrises when that was decided. final: at the end
   SHARE of the units, 0 to 1, give nothing. 0 is the player as it was, and a unit dropped at one gone is dropped at every larger one.
   In the environment:
     UNITS=hidden   the 64 hidden units and the 64 of the layer after them (the default); features: the 592 row and column features before them; both
     DRAW=move      which ones are drawn again for every piece, the same for all its landings (the default); landing: for every board looked at; game: once a game;
          player    once, by PLAYER=n
     RESCALE=1      what's left is multiplied by 1/(1-SHARE), so sums keep their size on average
     EXACT=0        without what step 1's player knows for certain (the last piece, the ending table, goals out of reach): the network judges every landing that doesn't end the game
     SHOW=file      boards before each piece of the first game: piece, rows, then rows after the landing chosen and after full strength's choice. SHOW_ALL=1: of every game
     BOARDS=file    boards before their piece is seen, the first and one in five after that: a Seen each. For the network that predicts this player
     ONLY=file      plays only the games named there, uint32 in rising order
     MIX=1          each game has its own share, evenly from 0 to SHARE. GOAL 0: its own goal too, evenly from 1 to 10
   changed, with CHANGED=1 or SHOW: moves on which it lands elsewhere than the whole network would. Once its goal is made it goes for one more. Once it can't be made any more, by the
   pieces left and the cells, it goes for the most that still can be (Andrew, 23 December). */
#define main goalsMain
#include "goals.c"
#undef main
enum{Hidden,Features,Both};static int units,exactly=1;static float gone,gain=1;static uint64_t drawn;
static float keepX[F],keepH[D],keepB[D];
static void draw(uint64_t seed){ // each unit's number depends only on the seed, so shares nest
 for(int i=0;i<F;i++)keepX[i]=units!=Hidden&&i<Spatial?(mix64(seed+0x9e3779b97f4a7c15ull*(i+1))>>40)/16777216.f<gone?0:gain:1;
 for(int i=0;i<D;i++){keepH[i]=units!=Features?(mix64(seed+0x9e3779b97f4a7c15ull*(i+5001))>>40)/16777216.f<gone?0:gain:1;keepB[i]=units!=Features?(mix64(seed+0x9e3779b97f4a7c15ull*(i+6001))>>40)/16777216.f<gone?0:gain:1;}
}
static int whole; // 1: nothing dropped
static void outputs(const Board *b,int n,float *p,int most){
 Board y=*b;y.horizon=n;float x[F],h[D],e[D],z[K];const Net *t=&s.target;
 for(int r=0;r<18;r++){float v[R];memcpy(v,t->rows[10*H],sizeof v);for(int c=0;c<10;c++){const float *a=cache.row[c][window(b,r,c)];for(int i=0;i<R;i++)v[i]+=a[i];}activate(R,v,x+r*R);}
 for(int c=0;c<10;c++){float v[C];memcpy(v,t->cols[18*H],sizeof v);for(int r=0;r<18;r++){const float *a=cache.col[r][window(b,r,c)];for(int i=0;i<C;i++)v[i]+=a[i];}activate(C,v,x+18*R+c*C);}
 SETTINGS(&y,x+Spatial);if(!whole&&units!=Hidden)for(int i=0;i<Spatial;i++)x[i]*=keepX[i];
 memset(h,0,sizeof h);mul(F,D,1,x,(const float*)(t->dense+0),h);activate(D,h,h);if(!whole)for(int i=0;i<D;i++)h[i]*=keepH[i];
 memcpy(e,t->residual[D],sizeof e);mul(D,D,1,h,(const float*)(t->residual+0),e);activate(D,e,e);if(!whole)for(int i=0;i<D;i++)e[i]*=keepB[i];
 for(int i=0;i<D;i++)e[i]+=h[i];memcpy(z,head.target.w[D],sizeof z);mul(D,K,1,e,(const float*)(head.target.w+0),z);for(int k=0;k<most;k++)p[k]=exactly?squash(z[k]):z[k]; // without what's exact, sums: they don't run out of digits
}
static void says(const Board *b,int n,float *p){
 if(exactly){int m=known(b,n,p);if(m)outputs(b,n,p,m);return;}
 for(int k=0;k<K;k++)p[k]=-1e9;if(!b->finished&&n>0)outputs(b,n,p,K);
}
static int perLanding;static uint64_t looks;
static int choose(const Board *b,const Board *a,int m,int n,int k){
 int best=0;float top=-INFINITY;
 for(int j=0;j<m;j++){float p[K];int t=a[j].tetrises>b->tetrises;if(perLanding&&!whole)draw(mix64(drawn+ ++looks));
  float v=t&&k==1?exactly?1:1e9:(says(a+j,n-1,p),p[k-1-t]);if(v>top)top=v,best=j;}
 return best;
}
typedef struct {uint16_t rows[20];uint8_t left,made,final,topped,goal,aim,decided,none;float dropped;uint32_t game;} Seen; // aim: how many more it goes for, 1 to 10. decided: pieces left when the goal was made or lost, 0 if never
_Static_assert(sizeof(Seen)==56,"no holes");
#ifndef DROP_PARTS
int main(int argc,char **argv){
 assert(argc==6);int first=atoi(argv[1]),games=atoi(argv[2]),want=atoi(argv[3]),anyGoal=!want;gone=atof(argv[4]);float reach=getenv("MIX")?gone:0;if(anyGoal)want=1;assert(gone>=0&&gone<=1&&want>0&&want<=K);
 const char *u=getenv("UNITS"),*d=getenv("DRAW");units=!u||!strcmp(u,"hidden")?Hidden:!strcmp(u,"features")?Features:Both;int by=!d||!strcmp(d,"move")?0:!strcmp(d,"landing")?1:!strcmp(d,"game")?2:3;assert(by<3||!strcmp(d,"player"));
 if(getenv("RESCALE")&&atoi(getenv("RESCALE"))&&gone<1)gain=1/(1-gone);if(getenv("EXACT"))exactly=atoi(getenv("EXACT"));perLanding=by==1;int compare=getenv("CHANGED")||getenv("SHOW");
 initTables();initBasis();tableSetup();model(argv[5]);build(&s.target,&slow);FILE *boards=getenv("BOARDS")?fopen(getenv("BOARDS"),"wb"):0,*show=getenv("SHOW")?fopen(getenv("SHOW"),"w"):0;
 if(by==3)draw(mix64(0xd209ull+atoi(getenv("PLAYER"))));
 FILE *only=getenv("ONLY")?fopen(getenv("ONLY"),"rb"):0;assert(only||!getenv("ONLY"));uint32_t next=0;
 for(int g=first;g<first+games;g++){
  if(only){while(next<(uint32_t)g)if(fread(&next,4,1,only)!=1)next=UINT32_MAX;if(next!=(uint32_t)g)continue;}
  static Seen seen[CAP];int kept=0,decided=0;
  if(reach){gone=reach*((mix64(g+0x5a4eull)>>40)+.5f)/16777216;if(getenv("RESCALE")&&atoi(getenv("RESCALE")))gain=1/(1-gone);}
  if(anyGoal)want=1+(int)((mix64(g+0x90a1ull)>>32)%K);
  Pieces r={mix64(g+0x7e4ull)};Board b={0};int over=0,won=0,made=0,changed=0,moves=0;if(by==2)draw(mix64(0x6a3eull+g));
  for(int h=CAP;h>0;h--){
   drawn=mix64(((uint64_t)g<<8|h)+0x51a95e11ull);if(by<2)draw(drawn);
   int k=want-b.tetrises,most=4*h;for(int y=0;y<20;y++)most+=__builtin_popcount(b.rows[y]);most=most/40<h?most/40:h; // the most that can still be made: 40 cells each, and a piece each
   if(!over&&k<=0){over=won=1;made=want;}
   if(!over&&k>most){over=1;made=b.tetrises;}
   if(over&&!decided)decided=h;
   if(boards&&(h==CAP||(h+g)%5==0)){Seen *z=seen+kept++;*z=(Seen){.left=h,.made=b.tetrises,.goal=want,.aim=!over?k:won||!most?1:most,.game=g,.dropped=gone};memcpy(z->rows,b.rows,sizeof z->rows);}
   int q=nextPiece(&r);if(h==1)q=0;Board a[MAXC];int m=choices(&b,q,a);if(!m){b.finished=1;break;}
   if(over)k=won||!most?1:most;
   int c=choose(&b,a,m,h,k);
   if(exactly&&!over){float p[K];int t=a[c].tetrises>b.tetrises;if(!(t&&k==1)){says(a+c,h-1,p);if(p[k-1-t]==0){over=1;made=b.tetrises;k=k>1?k-1:1;c=choose(&b,a,m,h,k);}}}
   int f=c;if(compare){whole=1;f=choose(&b,a,m,h,k);whole=0;}changed+=f!=c;moves++;
   if(show&&(g==first||getenv("SHOW_ALL"))){fprintf(show,"%d %d ",h,q);for(int i=0;i<20;i++)fprintf(show,"%03x",b.rows[i]);fputc(' ',show);for(int i=0;i<20;i++)fprintf(show,"%03x",a[c].rows[i]);fputc(' ',show);for(int i=0;i<20;i++)fprintf(show,"%03x",a[f].rows[i]);fputc('\n',show);}
   b=a[c];if(b.finished)break;
  }
  if(!over){won=b.tetrises>=want;made=won?want:b.tetrises;}
  if(boards){for(int i=0;i<kept;i++)seen[i].final=b.tetrises,seen[i].topped=b.finished,seen[i].decided=decided;assert(fwrite(seen,sizeof *seen,kept,boards)==(size_t)kept);}
  printf("%d,%d,%d,%d,%d,%d,%d,%d\n",g,want,made,won,b.tetrises,b.finished,changed,moves);
 }
}
#endif
