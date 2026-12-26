/* Labels for a pruner that suits the perfect-ten search (PLAN.md, "a pruner taught on the new line's landings"), trained and judged by src/prunetrain.c built with -DWORTH=1.
     tenprunedata SEED SECONDS MODEL > RECORDS     built with src/tentime.c's flags for the network's family; m: before the model for a well on the left
   Boards that the search asks the pruner about, in the network's own games without search: after a landing of the piece in hand (one of the best 5 within 1.5 in the log of the chance), after a reply to
   that (one of 3 within 1), and after a reply to that. One move in 20 is a slip to one of the best 3. A game stops at a chance of 1e-6. Boards whose chance is known by table aren't asked about, so aren't here.
   A move is used with a chance of its board's chance over SHARE (.002), at least .03 and at most 1, and count is a thousand times the board's own chance over that: what's at stake there.
   record: struct in prunetrain.c. g is the % of the piece's best chance that a landing loses, -1 for no such landing. worth is that best over the mean of the seven. kind: 0 no gap of two or more beside the well, 1 one that's open,
   2 one with a roof (src/tenroofs.c's shape, either edge). roofs: bit q if piece q's best landing makes a roof where there was none. */
#define ONLYVAL 1
#include "eval.c"
#include "goalsearch.h"
#include <time.h>
typedef struct{uint16_t rows[20],lines,left;_Float16 g[LANDINGS],worth[7],count;uint16_t kind,roofs;}Rec;
static int roofOver(const Board*b,int*gap){int roof=0;*gap=0;for(int e=0;e<2;e++){int k=0,top=-1;for(int y=0;y<20;y++)if(b->rows[y]==(e?0x0FF:0x3FC)){if(top<0)top=y;k++;}if(k>*gap)*gap=k;if(k>1)for(int y=0;y<top;y++)if(b->rows[y]&(e?0x100:2))roof=1;}return roof;}
static int among(const float*u,int m,int most,float within,Pieces*r){ // one of the best by lot, or -1
 int at[8],k=0;for(;k<most&&k<m;k++){int i=-1;for(int j=0;j<m;j++){int used=0;for(int c=0;c<k;c++)used|=at[c]==j;if(!used&&(i<0||u[j]>u[i]))i=j;}if(u[i]<=0||(k&&u[i]<u[at[0]]*expf(-within)))break;at[k]=i;}
 return k?at[(int)(uniform(r)*k)]:-1;}
static int label(const Board*b,int n,float count,Pieces*r,Board*next){ // writes a record; next is a good reply to a random piece
 float known;if(b->finished||tenKnown(b,n,&known))return 0;
 Rec d={.left=n};memcpy(d.rows,b->rows,40);int cells=4*n,gap,go=0,dealt=uniform(r)*7;for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);d.lines=(cells-60)/10>1?(cells-60)/10:1;
 int roof=roofOver(b,&gap);d.kind=roof?2:gap>1;for(int i=0;i<LANDINGS;i++)d.g[i]=-1;float top[7]={0},sum=0;
 for(int q=0;q<7;q++){int g[MAXC],t[MAXC],c[MAXC],h[10],best=0,m=placements(b,q,g,t,c,h);static Board a[MAXC];float u[MAXC];if(!m)continue;
  for(int j=0;j<m;j++){a[j]=after(b,g[j],t[j],c[j]);u[j]=value(a[j],n-1);if(u[j]>u[best])best=j;}
  top[q]=u[best];sum+=top[q];if(top[q]<=0){for(int j=0;j<m;j++)d.g[landing(h,q,g[j],t[j],c[j])]=0;continue;}
  for(int j=0;j<m;j++){int s=landing(h,q,g[j],t[j],c[j]);float x=100*(1-u[j]/top[q]);if(d.g[s]<0||x<d.g[s])d.g[s]=x;}
  if(!roof&&roofOver(a+best,&gap))d.roofs|=1<<q;
  if(q==dealt){int j=among(u,m,3,1,r);if(j>=0)*next=a[j],go=1;}}
 if(sum<=0)return 0;for(int q=0;q<7;q++)d.worth[q]=7*top[q]/sum;d.count=fminf(60000,count*sum/7/TENPAY);fwrite(&d,sizeof d,1,stdout);return go;}
int main(int argc,char**argv){
 assert(argc==4);char*f[3]={0,0,argv[3]};setup(3,f);tenSetup();indexLandings();Pieces r={mix64(atoll(argv[1])+0x9b1e)};time_t end=time(0)+atoi(argv[2]);long games=0,moves=0;float stake=getenv("SHARE")?atof(getenv("SHARE")):.002;
 while(time(0)<end){Board b={0};games++;
  for(int h=RACE_H;h>1&&!b.finished;h--){static Board a[MAXC];float u[MAXC];int m=choices(&b,nextPiece(&r),a),best=0;if(!m)break;for(int j=0;j<m;j++){u[j]=value(a[j],h-1);if(u[j]>u[best])best=j;}
   float v=u[best]/TENPAY;if(v<1e-6f)break;float take=fminf(1,fmaxf(.03f,v/stake));
   if(uniform(&r)<take/3){moves++;int j=among(u,m,5,1.5,&r);Board c=a[j],d,e;float count=1000/take;if(label(&c,h-1,count,&r,&d)&&h>3&&label(&d,h-2,count,&r,&e)&&h>4)label(&e,h-3,count,&r,&d);}
   b=a[uniform(&r)<.05?among(u,m,3,1,&r):best];float known;if(tenKnown(&b,h-1,&known))break;}}
 fprintf(stderr,"%ld games, %ld moves used\n",games,moves);}
