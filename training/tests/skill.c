// src/skill.c near the end of a game, where it can be worked out in full: the claims against games dealt by their own odds, best play against
// src/goals.c's rule, even odds at skill 0, and a new state that says what the network it came from does.
#define SKILL_TEST
#include "../src/skill.c"
static void full(const Board *b,int n,View *v){ // as view(), by every line of play
 int cells=0;for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);
 if(b->finished||n<2||cells+4*n<40){if(n==1||b->finished||n<1)view(b,n,v);else{memset(v,0,sizeof *v);for(int k=0;k<K;k++)v->odds[k]=-INFINITY;}return;}
 oneStep(b,n,full,-1,v->more,0,0,0);
#if JUDGE
 v->left=0;
#endif
v->instead=0;for(int k=0;k<K;k++)v->odds[k]=logOdds(v->more[k][k]);
 if(JUDGE){View w;glance(b,n,&w);memcpy(v->odds,w.odds,sizeof v->odds);turnTo(v);return;}
 if(skillOf[b->budget]>0)for(int k=0;k<K;k++){float own=v->more[k][k];if(own<=0)v->odds[k]=-INFINITY;}
}
static void best(const Board *b,int n,double *p){
 memset(p,0,K*sizeof *p);if(b->finished||!n)return;int pieces=n==1?1:7;
 for(int q=0;q<pieces;q++){Board a[MAXC];int m=choices(b,q,a);double top[K]={0};
  for(int c=0;c<m;c++){double r[K];best(a+c,n-1,r);int t=a[c].tetrises-b->tetrises;for(int k=0;k<K;k++){double v=k<t?1:r[k-t];if(v>top[k])top[k]=v;}}
  for(int k=0;k<K;k++)p[k]+=top[k]/pieces;}
}
int main(int argc,char **argv){
 assert(argc==2);ready();Pieces r={41};double z2=0;int cells=0;double worst=0;long exact=0;
 for(int g=0;g<60;g++){
  Board b={0};int n=3,rows=7+(int)(uniform(&r)*3),well=(int)(uniform(&r)*10);
  for(int y=0;y<rows;y++)for(int x=0;x<10;x++)if(x!=well&&(y<rows-3||uniform(&r)<.85))flip(&b,19-y,x);
  double t[]={0,.1,.4,.8,1};b.budget=1;setSkill(1,t[g%5]);View v;full(&b,n,&v);
  if(!JUDGE&&g%5==4){double p[K];best(&b,n,p);for(int k=0;k<K;k++)if(p[k]>0){assert(fabs(p[k]-v.more[k][k])<1e-5);exact++;}}
  for(int goal=1;goal<=2;goal++){
   int count[K]={0},T=3000;
   for(int i=0;i<T;i++){
    Board x=b;int want=goal;
    for(int h=n;h>0&&!x.finished;h--){
     int q=h==1?0:nextPiece(&r);Board a[MAXC];static View after[MAXC];View w;float part[K][MAXC];int m=choices(&x,q,a);if(!m)break;
     static struct {Board b;int h;View v;} memo[1<<14];
     for(int c=0;c<m;c++){uint64_t key=h*31+1;for(int y=0;y<20;y++)key=mix64(key+a[c].rows[y]);key=mix64(key+a[c].finished+g*8);int s0=key&16383;
      if(memo[s0].h!=h||memo[s0].b.finished!=a[c].finished||memo[s0].b.budget!=100+g||memcmp(memo[s0].b.rows,a[c].rows,sizeof a[c].rows)){full(a+c,h-1,&memo[s0].v);memo[s0].b=a[c];memo[s0].b.budget=100+g;memo[s0].h=h;}
      after[c]=memo[s0].v;}
     place(&x,a,after,m,part,&w);int made=x.tetrises;x=a[pickBy(part[want-1],m,&r)];want-=x.tetrises-made;if(want<1)want=1;
    }
    for(int k=0;k<x.tetrises-b.tetrises&&k<K;k++)count[k]++;
   }
   for(int k=0;k<3;k++){double p=fmin(1,v.more[goal-1][k]),e=sqrt(p*(1-p)/T);if(e<1e-6){assert(fabs(count[k]/(double)T-p)<1e-3);continue;}double z=(count[k]/(double)T-p)/e;z2+=z*z;cells++;if(fabs(z)>worst)worst=fabs(z);if(fabs(z)>4)printf("board %d skill %g goal %d, %d or more: said %.4f, came %.4f\n",g,t[g%5],goal,k+1,p,count[k]/(double)T);}
  }
 }
 printf("claims against dealt games: mean square of the errors in standard errors %.2f over %d, worst %.1f; best play agrees on %ld\n",z2/cells,cells,worst,exact);fflush(stdout);
 assert(cells>20&&z2/cells<1.6&&worst<4.5&&(JUDGE||exact>3));
 // From a finished network of goals.c
 fromGoals(argv[1]);build(&s.target,&slow);head.target=(Head){0};for(int i=0;i<=D;i++)for(int j=0;j<K;j++)head.target.w[i][j]=heads.net.w[i][j];
 long asked=0;Board b={0};int h=CAP;
 for(int i=0;i<3000;i++){
  if(b.finished||h<2){b=(Board){0};h=CAP;}
  b.budget=2+(int)(uniform(&r)*(BUDGETS-1));View v;view(&b,h,&v);float p[K];Board plain=b;plain.budget=0;int most=chances(&plain,h,p);
  for(int k=0;k<most;k++){assert(fabsf(p[k]-v.more[k][k])<1e-5);asked++;}
  Board a[MAXC];int m=choices(&b,nextPiece(&r),a);h--;if(!m){b.finished=1;continue;}
  int c=0;float top=-1;for(int j=0;j<m;j++){float q[K];Board x=a[j];x.budget=0;chances(&x,h,q);if(q[0]>top){top=q[0];c=j;}}b=a[c];b.tetrises=0;
 }
 printf("a new state says what its network does at every skill: %ld chances\n",asked);
}
