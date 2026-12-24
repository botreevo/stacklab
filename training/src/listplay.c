/* Plays a weakened player through a list of games, whichever player it is, for tools/predictor.py. Built as looks.c is, with -DDROP=1.
     listplay play MODEL < LIST > RESULTS   LIST, a line a game: id seed setting share goal target left made rows. rows: 60 hex digits, or - for an empty board.
          share: how much is dropped, or with OPINION=LIBRARY:NETWORK the other network's say. setting: the same on the predictor's own scale, only written down.
          target 0: it goes for GOAL, then one more, or for the most still possible once GOAL isn't. With PREDICTOR=LIBRARY:NETWORK (predict.c), n: before every piece it
          goes for whatever gives the best chance of n in all; -n: it chooses that way on the first board and keeps to it.
          RESULTS, a line a game: id,final,topped,first aim,chance of n said on the first board
          BOARDS=file: a Seen for the first board and one in five after it, or for the first only when EVERY=0
     listplay say MODEL FILE > CHANCES      the full-strength player's ten chances for each Seen of FILE: 1 or more, ... 10 or more, going for just that. float32 */
#ifndef DROP
#define DROP 1
#endif
#define LOOKS_PARTS
#include "looks.c"
static void (*forecast)(const uint16_t*,int,float,int,float*);
static int possible(const Board *b,int left){int c=4*left;for(int y=0;y<20;y++)c+=__builtin_popcount(b->rows[y]);return c/40<left?c/40:left;}
static int bestAim(const Board *b,int left,float setting,int more,float *chance){ // of `more` or more. Only aims the player can have: 1 to the most possible
 int most=possible(b,left),best=1;*chance=-1;if(more<=0){*chance=1;return 1;}if(more>most){*chance=0;return most?most:1;}
 for(int k=1;k<=most&&k<=K;k++){float p[K+1],c=0;forecast(b->rows,left,setting,k,p);for(int i=more;i<=K;i++)c+=p[i];if(c>*chance)*chance=c,best=k;}
 return best;
}
int main(int argc,char **argv){
 assert(argc>=3);units=Features;exactly=!strcmp(argv[1],"say");initTables();initBasis();tableSetup();model(argv[2]);build(&s.target,&slow);
 if(exactly){FILE *f=fopen(argv[3],"rb");assert(f);Seen z;whole=1;while(fread(&z,sizeof z,1,f)==1){Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(z.rows[y]>>(9-x)&1)flip(&b,y,x);float p[K]={0};says(&b,z.left,p);assert(fwrite(p,sizeof p,1,stdout)==1);}return fclose(stdout);}
 char *o=getenv("OPINION"),*p=getenv("PREDICTOR");if(o)openOpinion(strdup(o));
 if(p){p=strdup(p);char *net=strchr(p,':');assert(net);*net++=0;void *l=dlopen(p,RTLD_NOW|RTLD_LOCAL);if(!l){fprintf(stderr,"%s\n",dlerror());exit(1);}((void(*)(const char*))dlsym(l,"forecastOpen"))(net);forecast=(void(*)(const uint16_t*,int,float,int,float*))dlsym(l,"forecast");}
 FILE *boards=getenv("BOARDS")?fopen(getenv("BOARDS"),"wb"):0;int every=getenv("EVERY")?atoi(getenv("EVERY")):5;
 unsigned id;int g,goal,target,left,made;float setting,share;char u[80];
 while(scanf("%u %d %f %f %d %d %d %d %79s",&id,&g,&setting,&share,&goal,&target,&left,&made,u)==9){
  Board b={0};b.tetrises=made;if(*u!='-')for(int y=0;y<20;y++){unsigned v;sscanf(u+3*y,"%3x",&v);for(int x=0;x<10;x++)if(v>>(9-x)&1)flip(&b,y,x);}
  assert((!target||forecast)&&left<=CAP);static Seen seen[CAP];int kept=0,decided=0,first=0;float said=0;Pieces r={mix64(g+0x7e4ull)};if(o)say=share;else gone=share;whole=o||share==0;
  if(target<0)goal=made+bestAim(&b,left,setting,-target-made,&said);
  for(int h=left;h>0;h--){
   float c;aimed=goal;int k=target>0?bestAim(&b,h,setting,target-b.tetrises,&c):aim(&b,h,b.tetrises);if(h==left){first=k;if(target>0)said=c;}
   if(!decided&&(b.tetrises>=goal||goal-b.tetrises>possible(&b,h)))decided=h;
   if(boards&&(h==left||(every&&(h+g)%every==0))){Seen *z=seen+kept++;*z=(Seen){.left=h,.made=b.tetrises,.goal=goal,.aim=k,.game=id,.dropped=setting};memcpy(z->rows,b.rows,sizeof z->rows);}
   int q=nextPiece(&r);if(h==1)q=0;Board a[MAXC];int m=choices(&b,q,a);if(!m){b.finished=1;break;}
   if(!o)draw(mix64(((uint64_t)g<<8|h)+0x51a95e11ull));b=a[o?mixed(&b,a,m,h,k,NULL):choose(&b,a,m,h,k)];if(b.finished)break;
  }
  if(boards){for(int i=0;i<kept;i++)seen[i].final=b.tetrises,seen[i].topped=b.finished,seen[i].decided=decided;assert(fwrite(seen,sizeof *seen,kept,boards)==(size_t)kept);}
  printf("%u,%d,%d,%d,%.4f\n",id,b.tetrises,b.finished,first,said);
 }
 if(boards)assert(!fclose(boards));
}
