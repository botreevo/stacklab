/* weakplay MODEL HEAD WORTH SKILL GOAL AFTER FIRST GAMES : src/goals.c's network weakened move by move, whole games. Each landing's odds are in proportion to
   exp(SKILL x worth). WORTH: 0 the chance of the goal after it, 1 the logarithm of that chance's odds. SKILL inf: best play. The chances still assume best
   play afterwards, so this only stands in for a network trained for weaker players (PLAN.md, "Players of any skill").
   AFTER: what it goes for once the goal is lost. 0: the most with at least an even chance, or one. 1: the goal with the most Tetrises on average, by HEAD
   (tools/ending_head.py). 2: the next goal down that is still possible. Once the goal is made it wants one more. The ending is the plain one.
   A line a game: game,final,topped,pieces,lines,lost (the piece at which the goal was lost, 0 if never),least (its lowest chance when it wasn't lost by then), then for moves
   while the goal is open, by the best landing's chance in ten bands: moves, and the chance given away.
   BOARDS=file: a line for each such move, for tools/weak_picture.py: game, pieces to come, piece, then for each landing :chance,odds,odds,rows,Tetris. The odds
   are those of a player by the chance and of one by the logarithm of its odds, at the skills in PAIR=a,b. Rows are 20 x 3 hex digits, before the landings the board's. */
#define main goals_main
#include "goals.c"
#undef main
static float extra[21][K][D+1];
static int turn(const Board *b,int h,int after,int goal,const float *p){
 int k=1;
 if(after==0){while(k<K&&p[k]>=.5f)k++;return k;}
 if(after==2){k=goal-b->tetrises;if(k<1)k=1;while(k>1&&p[k-1]<=0)k--;return k;}
 float q[K],sums[D],top=-1;sums[0]=NAN;hiddenTo=sums;int most=chances(b,h,q);hiddenTo=0;if(!most||sums[0]!=sums[0])return 1;
 for(int j=1;j<=most;j++){float e=0;for(int m=0;m<most;m++){float z=extra[j][m][D];for(int i=0;i<D;i++)z+=extra[j][m][i]*sums[i];e+=squash(z);}if(e>top)top=e,k=j;}
 return k;
}
static double weigh(int form,double S,double z,double top){return top<=0?1:form?(z<=0?0:top>=1?z>=1:pow(z/top*(1-top)/(1-z),S)):exp(S*(z-top));}
static void hex(FILE *f,const Board *b){for(int y=0;y<20;y++){unsigned v=0;for(int x=0;x<10;x++)v|=(b->rows[y]>>(9-x)&1u)<<x;fprintf(f,"%03x",v);}}
int main(int argc,char **argv){
 assert(argc==9);int form=atoi(argv[3]),goal=atoi(argv[5]),after=atoi(argv[6]),first=atoi(argv[7]),count=atoi(argv[8]);double S=strtod(argv[4],0);
 initTables();initBasis();tableSetup();model(argv[1]);build(&s.target,&slow);FILE *f=fopen(argv[2],"rb");assert(f&&fread(extra,sizeof extra,1,f)==1);fclose(f);
 double pair[2]={100,9.5};if(getenv("PAIR"))assert(sscanf(getenv("PAIR"),"%lf,%lf",pair,pair+1)==2);FILE *out=getenv("BOARDS")?fopen(getenv("BOARDS"),"w"):0;printf("game,final,topped,pieces,lines,lost,least");for(int i=0;i<10;i++)printf(",moves%d,given%d",i,i);putchar('\n');
 for(int g=first;g<first+count;g++){
  Pieces r={mix64(g+0x7e4ull)},u={mix64(g+0x9911ull)};Board b={0};int pieces=0,lost=0;double moves[10]={0},given[10]={0},least=1;
  for(int h=CAP;h>0;h--){
   int q=nextPiece(&r);if(h==1)q=0;float p[K];chances(&b,h,p);int k=goal-b.tetrises,open=k>0&&!lost;if(k<1)k=1;
   Board a[MAXC];double z[MAXC],w[MAXC];int m=choices(&b,q,a);if(!m){b.finished=1;break;}
   again:;double top=0;int best=0;
   for(int j=0;j<m;j++){float v[K];afterLanding(&b,a+j,h,v);z[j]=v[k-1];if(z[j]>top)top=z[j],best=j;}
   if(open&&top<=0){lost=pieces+1;open=0;}
   if(lost&&top<=0&&k>1){k=1;goto again;}
   if(lost&&b.tetrises<goal){int t=turn(&b,h,after,goal,p);if(t!=k){k=t;top=0;best=0;for(int j=0;j<m;j++){float v[K];afterLanding(&b,a+j,h,v);z[j]=v[k-1];if(z[j]>top)top=z[j],best=j;}}}
   int pick=best;
   if(S<INFINITY){double sum=0;for(int j=0;j<m;j++)sum+=w[j]=weigh(form,S,z[j],top);double x=uniform(&u)*sum;for(pick=0;pick<m-1&&(x-=w[pick])>0;pick++);}
   if(open){int d=(int)(top*10);if(d>9)d=9;moves[d]++;given[d]+=top-z[pick];if(top<least)least=top;}
   if(open&&out){
    double A[MAXC],B[MAXC],sa=0,sb=0;for(int j=0;j<m;j++){sa+=A[j]=weigh(0,pair[0],z[j],top);sb+=B[j]=weigh(1,pair[1],z[j],top);}
    fprintf(out,"%d,%d,%c,",g,h,"IOJLSZT"[q]);hex(out,&b);for(int j=0;j<m;j++){fprintf(out,":%.5g,%.4g,%.4g,",z[j],A[j]/sa,B[j]/sb);hex(out,a+j);fprintf(out,",%d",a[j].tetrises-b.tetrises);}putc('\n',out);}
   b=a[pick];pieces++;if(b.finished)break;
  }
  printf("%d,%d,%d,%d,%d,%d,%.4g",g,b.tetrises,b.finished,pieces,b.linesCleared,lost,least);for(int i=0;i<10;i++)printf(",%g,%.5g",moves[i],given[i]);putchar('\n');
 }
 return out&&fclose(out);
}
