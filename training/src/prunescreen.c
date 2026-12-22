// prunescreen MODEL records : held-out quality and time of a pruner. Regret is against the teacher's best landing.
#include "board.h"
#include <time.h>
#include "pruner.h"
typedef struct {uint16_t rows[20],lines,left;_Float16 g[380];} Rec;
static void columns(const Rec *d,uint32_t *c){memset(c,0,40);for(int j=0;j<10;j++)for(int y=0;y<20;y++)c[j]|=(uint32_t)(d->rows[y]>>(9-j)&1)<<(19-y);}
static void one(const Rec *d,float *z){uint32_t c[10];columns(d,c);prunerPass(c,d->rows,d->lines,z);}
static int cmp(const void *a,const void *b){float x=*(float*)a,y=*(float*)b;return (x>y)-(x<y);}
static long gone,all;
int main(int c,char **v){
 initTables();if(!prunerLoad(v[1]))return 1;
 FILE *f=fopen(v[2],"rb");Rec *d=malloc(sizeof(Rec)*60000);int n=fread(d,sizeof(Rec),60000,f);
 float (*z)[380]=malloc(n*sizeof *z);
 if(c>3){one(d+atoi(v[3]),z[0]);for(int i=0;i<380;i++)printf("%.5f\n",z[0][i]);return 0;}
 clock_t t=clock();for(int i=0;i<n;i++)one(d+i,z[i]);
 printf("%s: %d boards, %.1f us/pass\n",v[1],n,1e6*(clock()-t)/CLOCKS_PER_SEC/n);
 struct {int k;float m;} rule[]={{1,2},{2,2},{3,2},{5,2},{8,2},{99,.8},{99,.9},{99,.95},{99,.99},{99,.999},{3,.95},{5,.99}};
 enum {Q=sizeof rule/sizeof *rule};float *r[Q];long kept[Q]={0},lost[Q]={0},missed[Q]={0};int cases=0,tets=0;
 for(int q=0;q<Q;q++)r[q]=malloc(4*7*n);
 for(int i=0;i<n;i++){
  Board b={0};memcpy(b.rows,d[i].rows,40);
  for(int j=0;j<10;j++)for(int y=0;y<20;y++)b.cols[j]|=(uint32_t)(b.rows[y]>>(9-j)&1)<<(19-y);
  for(int p=0;p<7;p++){
   int g[MAXC],row[MAXC],col[MAXC],h[10],o[MAXC],k=placements(&b,p,g,row,col,h);if(!k)continue;
   float y[MAXC],e[MAXC];int tet=0;
   for(int j=0;j<k;j++){int s=landing(h,p,g[j],row[j],col[j]);y[j]=z[i][s];e[j]=d[i].g[s];if(e[j]<0){gone++;j--;k--;memmove(g+j+1,g+j+2,4*(k-j-1));memmove(row+j+1,row+j+2,4*(k-j-1));memmove(col+j+1,col+j+2,4*(k-j-1));continue;}all++;
    if(e[j]==0&&after(&b,g[j],row[j],col[j]).score==1200)tet=1;}
   tets+=tet;
   for(int q=0;q<Q;q++){int m=prunerKeep(y,k,rule[q].k,rule[q].m,o);float x=INFINITY;for(int j=0;j<m;j++)if(e[o[j]]<x)x=e[o[j]];
    r[q][cases]=x;kept[q]+=m;lost[q]+=x>0;missed[q]+=tet&&x>0;}
   cases++;
  }
 }
 printf("skipped %ld of %ld\n",gone,all+gone);
 printf("rule,kept,best_lost_pct,mean_regret,p99_regret,tetrises_missed_of_%d\n",tets);
 for(int q=0;q<Q;q++){double s=0;for(int i=0;i<cases;i++)s+=r[q][i];qsort(r[q],cases,4,cmp);
  printf("top %d mass %.3f,%.2f,%.2f,%.1f,%.0f,%ld\n",rule[q].k,rule[q].m,(double)kept[q]/cases,100.*lost[q]/cases,s/cases,r[q][(int)(cases*.99)],missed[q]);}
}
