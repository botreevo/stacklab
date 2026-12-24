/* What the weakened player of dropplay.c does wrong, by the whole network's chances. Boards are 60 hex digits, 20 rows from the top. No exact endings.
     dropjudge MODEL land DRAWS SHARE...   lines "left aim piece rows": for every line and share: line number, share, how often it lands as the whole network would, that landing's chance of its aim,
                                           the chance lost on average, then every landing it chose in DRAWS draws, commonest first, as times:chance:rows
     dropjudge MODEL cost                  lines "left piece rows rowsAfter": for every move: left, Tetrises lost against the whole network's best landing, 1 if it was that landing, holes made,
                                           1 if the landing was found, 1 if it ended the game, the fewest holes any landing would have made. A landing's Tetrises: those it makes and the sum of the chances of 1 to 10 more
   Built as dropplay.c is. */
#define DROP_PARTS
#include "dropplay.c"
static Board from(const char *hex){Board b={0};for(int y=0;y<20;y++){unsigned v;sscanf(hex+3*y,"%3x",&v);for(int x=0;x<10;x++)if(v>>(9-x)&1)flip(&b,y,x);}return b;}
static int holes(const Board *b){int n=0;for(int x=0;x<10;x++){int seen=0;for(int y=0;y<20;y++){if(b->rows[y]>>(9-x)&1)seen=1;else n+=seen;}}return n;}
static float tetrises(const Board *a,int n){if(a->finished)return 0;float p[K],v=a->tetrises;if(n>0){says(a,n,p);for(int k=0;k<K;k++)v+=squash(p[k]);}return v;}
int main(int argc,char **argv){
 units=Features;exactly=0;whole=1;initTables();initBasis();tableSetup();model(argv[1]);build(&s.target,&slow);int left,k,q,id=0;char u[80],w[80];Board a[MAXC];
 if(!strcmp(argv[2],"cost"))while(scanf("%d %d %79s %79s",&left,&q,u,w)==4){
  Board b=from(u),c=from(w);int m=choices(&b,q,a),found=0,ended=0,least=99;float top=-1,its=0;
  for(int j=0;j<m;j++){float v=tetrises(a+j,left-1);if(v>top)top=v;if(!a[j].finished&&holes(a+j)-holes(&b)<least)least=holes(a+j)-holes(&b);if(!found&&!memcmp(a[j].rows,c.rows,sizeof c.rows))found=1,ended=a[j].finished,its=v;}
  printf("%d %.5f %d %d %d %d %d\n",left,top-its,found&&its>=top,ended?0:holes(&c)-holes(&b),found,ended,least);
 }else for(int draws=atoi(argv[3]);scanf("%d %d %d %79s",&left,&k,&q,u)==4;id++){
  Board b=from(u);int m=choices(&b,q,a),f=choose(&b,a,m,left,k);float chance[MAXC];
  for(int j=0;j<m;j++){float p[K];int t=a[j].tetrises>0;if(a[j].finished)chance[j]=0;else if(t&&k==1)chance[j]=1;else says(a+j,left-1,p),chance[j]=squash(p[k-1-t]);}
  whole=0;for(int i=4;i<argc;i++){gone=atof(argv[i]);int n[MAXC]={0};double lost=0;
   for(int d=0;d<draws;d++)draw(mix64(0xa5cull+d)),n[choose(&b,a,m,left,k)]++;
   for(int j=0;j<m;j++)lost+=n[j]*(chance[f]-chance[j])/draws;
   printf("%d %s %.4f %.4f %.4f",id,argv[i],(double)n[f]/draws,chance[f],lost);
   for(;;){int c=0;for(int j=1;j<m;j++)if(n[j]>n[c])c=j;if(!n[c])break;printf(" %d:%.4f:",n[c],chance[c]);for(int y=0;y<20;y++)printf("%03x",a[c].rows[y]);n[c]=0;}puts("");}
  whole=1;
 }
}
