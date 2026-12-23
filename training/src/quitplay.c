/* Restarts allowed: src/goals.c's player with a price on every piece still to be played, without training for it.
   quitplay MODEL WORTH GOAL FIRST GAMES    built as goals.c with KNOWNI=1.
   A board is worth the network's chance of the goal, plus WORTH's correction: a fitted sum over the D last hidden sums, the chance p, its square root and 1
   (tools/quit_worth.py), which stands for the pieces it still costs and the hits lost by giving up. The landing with the most worth is played, and the game
   is given up when nothing is worth more than 0. WORTH=none: by the chance alone, never given up.
   FIT=name in the environment, for tools/quit_worth.py: games are played on where they'd be given up, name.f32 and name.h are as TRACK and HIDDEN of
   src/goals.c with STOP=1, and name.v adds 100 float32 a game, the worth beside each chance.
   SCALE=x: landings are chosen with x times the correction. Giving up always uses all of it.
   A line a game: game,hit,pieces,quit,given,changed. given: over the moves, how much worth the landing with the best chance has less than the one played. */
#define main goals_main
#include "goals.c"
#undef main
static float fix[K+1][D+3];static float cost,scale=1; // by how many are still wanted
static float worth(const Board *b,int n,int k,float *p){ // k more wanted
 float q[K],h[D];if(b->finished){*p=0;return -1;}
 hiddenTo=h;int most=chances(b,n,q);hiddenTo=0;*p=q[k-1];if(most<k)return *p-(*p>0?cost*n:0);
 const float *w=fix[k];float v=*p+w[D]**p+w[D+1]*sqrtf(*p)+w[D+2];for(int i=0;i<D;i++)v+=w[i]*h[i];return v;
}
int main(int argc,char **argv){
 assert(argc==6);int plain=!strcmp(argv[2],"none"),want=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);initTables();initBasis();tableSetup();model(argv[1]);build(&s.target,&slow);
 if(!plain){FILE *f=fopen(argv[2],"rb");assert(f&&fread(&cost,4,1,f)==1&&fread(fix,sizeof fix,1,f)==1&&fgetc(f)==EOF);fclose(f);}
 if(getenv("SCALE"))scale=strtof(getenv("SCALE"),0);
 const char *fit=getenv("FIT");FILE *out[3]={0};if(fit){assert(!plain);for(int i=0;i<3;i++){char o[500];snprintf(o,sizeof o,"%s.%s",fit,(const char*[]){"f32","v","h"}[i]);assert((out[i]=fopen(o,"wb")));}}
 typedef struct {uint32_t game;uint8_t left,made,goal,over,final,open,spare[2];float h[D];} Hidden;Hidden z;
 puts("game,hit,pieces,quit,given,changed");
 for(int g=first;g<first+count;g++){
  Pieces r={mix64(g+0x7e4ull)};Board b={0};int pieces=0,quit=0,changed=0;float track[102],value[100];for(int i=0;i<100;i++)track[i]=value[i]=-1;double given=0;
  for(int h=CAP;h>0;h--){
   int k=want-b.tetrises;float p;if(h<CAP||fit){float v=plain?0:worth(&b,h,k,&p);if(plain){float q[K];chances(&b,h,q);p=q[k-1];}if(p<=0)break;if(fit){track[CAP-h]=p;value[CAP-h]=v;if(h%5==g%5&&h<CAP){float q[K];z=(Hidden){.game=g,.left=h,.made=b.tetrises,.goal=want};hiddenTo=z.h;z.open=chances(&b,h,q);hiddenTo=0;fwrite(&z,sizeof z,1,out[2]);}}if(!plain&&v<=0&&h<CAP){quit=1;if(!fit)break;}}
   int q=nextPiece(&r);if(h==1)q=0;Board a[MAXC];int m=choices(&b,q,a);if(!m){b.finished=1;pieces++;break;}
   float best=-INFINITY,top=-1,of=0;int pick=0,by=0;
   for(int j=0;j<m;j++){int left=k-(a[j].tetrises>b.tetrises);float c,v;if(!left)c=v=1;else if(plain){float u[K];chances(a+j,h-1,u);c=v=a[j].finished?0:u[left-1];}else{v=worth(a+j,h-1,left,&c);if(scale!=1&&c>0)v=c+scale*(v-c);}if(v>best)best=v,pick=j;if(c>top)top=c,by=j,of=v;}
   if(pick!=by&&best>0){changed++;given+=best-(of>0?of:0);} // below 0 the game is given up next, whichever was played
   b=a[pick];pieces++;if(b.tetrises>=want||b.finished)break;
  }
  if(fit){track[100]=pieces;track[101]=b.tetrises>=want;fwrite(track,4,102,out[0]);fwrite(value,4,100,out[1]);}
  printf("%d,%d,%d,%d,%.5g,%d\n",g,b.tetrises>=want,pieces,quit,given,changed);
 }
 for(int i=0;i<3;i++)if(out[i])assert(!fclose(out[i]));
}
