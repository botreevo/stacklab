/* Which side do stored games keep their well on, and do they change their mind? (PLAN.md, "If small mistakes aren't it".) Built as src/tentime.c. The replay is src/tenkinds.c's.
     tensides MODEL FILE...     MODEL as the games were played, b: before it for both ways round.
   A line a game: game,chance (exact, at the end),first (pieces placed when a side was first taken: that edge column empty and the other not; 0 never),side (1 left, 2 right),last (the side at the end),changes (how often the taken side became the other, with over 12 to come),
     and the same of the network's own word, which only a b: model has: flips (how often the way round it rates higher changed), followed (0 if the replay lost its way on a live board).
   Mirrored landings tie exactly for a b: model, and the first is taken, as the player does; a wrong one would lose the game a few pieces on. */
#define main tentimeMain
#include "tentime.c"
#undef main
int main(int argc,char**argv){
 char*f[3]={0,0,argv[1]};setup(3,f);tenSetup();int all=0,lost=0;puts("game,chance,first,side,last,changes,flips,followed");
 for(int i=2;i<argc;i++){char name[600],line[400];sprintf(name,"%s.csv",argv[i]);FILE*c=fopen(name,"r");sprintf(name,"%s.trace",argv[i]);FILE*t=fopen(name,"rb");assert(c&&t&&fgets(line,400,c));
  while(fgets(line,400,c)){int g,left,made;double chance;assert(sscanf(line,"%d,%d,%d,%lf",&g,&left,&made,&chance)==4);float x[101][4];int n=0;while(fread(x[n],16,1,t)==1&&x[n][0]>0)n++;assert(n<101);Pieces r={mix64(g+0x7e4ull)};Board b;memset(&b,0,sizeof b);all++;
   int first=0,side=0,last=0,changes=0,flips=0,way=0,ok=1;
   for(int k=0;k+1<n;k++){int h=x[k][0],p=nextPiece(&r);static Board a[MAXC];int m=choices(&b,p,a),at=-1,same=0;float near=9;if(h<13)break;
    for(int j=0;j<m;j++){float v=value(a[j],h-1)/TENPAY,d=fabsf(v-x[k+1][1])/(x[k+1][1]+1e-30f);if(d<near)near=d,at=j,same=1;else if(d==near)same++;}
    if(at<0||near>2e-5f||(same>1&&reflect[0]!=2)){ok=x[k+1][1]<1e-6f;lost+=!ok;break;}b=a[at];int l=0,w=0;for(int y=0;y<20;y++)l|=getCell(&b,y,0),w|=getCell(&b,y,9);
    int now=!l&&w?1:l&&!w?2:0;if(now){if(!first)first=101-h,side=now;else changes+=now!=last;last=now;}
    if(reflect[0]==2){Cache z;Board q=flipped(b);b.horizon=q.horizon=h-1;float u=network(&b,0,&z),v=network(&q,0,&z);int to=u>v?1:2;flips+=way&&to!=way;way=to;}}
   printf("%d,%.6g,%d,%d,%d,%d,%d,%d\n",g,chance,first,side,last,changes,flips,ok);}
  fclose(c);fclose(t);}
 fprintf(stderr,"%d games, %d lost their way on a live board\n",all,lost);}
