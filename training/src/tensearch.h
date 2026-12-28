#pragma once
/* TENSEARCH=1, with TEN and even deals: the training games pick their moves by a search, and nothing else changes. Targets are the ordinary ones, the mean over the seven pieces of the best
   landing by the network's own word, with the trace from the next board of the game, whichever landing led to it.
   TENSEARCH_AS in the environment is a line as in tools/tentime.txt without its name: top within SHAPE1 [TWO SHAPE2]. It looks as src/tentime.c does: the best `top` landings within `within`
   in the log of the chance are valued again one piece further on than their replies, those within TWO of the best by that once more, a piece further. BELIEVE as there.
   TENSEARCH_LEAST (2e-6): no search if the network gives its best landing less. PRUNER_NET is a pruner for wells on the right, so the network has to keep its well there (tools/tenturn.py). With SIDE=1 the network keeps its well on the left, and each board is turned for the pruner.
   With CLUMSY the careless games' other moves are searched too, and a slip is one of the careless kind, by the network's own word.
   tests/tensearch.c plays whole games with it beside src/tentime.c's. */
#include "pruner.h"
enum{SeekDeep=3,SeekBits=18};typedef struct{float mass[SeekDeep],within[SeekDeep];int replies[SeekDeep];uint64_t id;}SeekShape;
static SeekShape seekShape[2];static int seekTop;static float seekWithin,seekNear=-1,seekLeast=2e-6f,seekBelieved[CAP+1];static struct{uint64_t key;float v;}seekHeld[1<<SeekBits];
static uint64_t seekAge;static long seekLooked,seekMoves,seekOther; // seekAge goes up with each update, as the network changes
static void seekShapeOf(SeekShape*x,const char*s,int more){int c;assert(sscanf(s,"%f%n",x->mass,&c)==1);s+=c;for(int d=1;d<=more;d++){assert(sscanf(s,",%d,%f,%f%n",x->replies+d,x->mass+d,x->within+d,&c)==3);s+=c;}assert(!*s);}
static void seekSetup(void){
 char one[99],two[99];int n=sscanf(getenv("TENSEARCH_AS"),"%d %f %98s %f %98s",&seekTop,&seekWithin,one,&seekNear,two);assert(n==3||n==5);seekShapeOf(seekShape,one,1);if(n==5)seekShapeOf(seekShape+1,two,2);seekShape[1].id=1;
 if(getenv("TENSEARCH_LEAST"))seekLeast=atof(getenv("TENSEARCH_LEAST"));assert(getenv("PRUNER_NET")&&prunerLoad(getenv("PRUNER_NET")));
 static const float at[]={12,16,20,25,30,40,50,60,70,80,88,100},most[]={.0096,.0061,.0050,.0040,.0038,.0028,.0022,.0017,.0013,.00103,.00082,.00063}; // src/tentime.c's
 float x=getenv("BELIEVE")?atof(getenv("BELIEVE")):INFINITY;for(int h=0;h<=CAP;h++){seekBelieved[h]=INFINITY;if(h<12)continue;int i=0;while(i<10&&h>at[i+1])i++;seekBelieved[h]=x*TENPAY*exp(log(most[i])+(log(most[i+1])-log(most[i]))*fmin(1,(h-at[i])/(at[i+1]-at[i])));}
}
static float seekValue(const Board*b,int n){if(b->finished)return 0;float v=forecast(*b,n,NULL);return v>seekBelieved[n]?0:v;}
static float seekOn(const Board*b,int n,int more,const SeekShape*s){ // the mean over the next piece of its best reply, `more` further pieces on for the best of them
 float v,sum=0;if(tenKnown(b,n,&v))return TENPAY*v;
#if SIDE
 Board turnedRound;if(edges(b)<0){turnedRound=flipped(*b);b=&turnedRound;} // the pruner wants the lower edge on the right, and over all seven pieces a board and its mirror image are worth the same
#endif
 uint64_t k=tenHash(seekAge<<16|s->id<<12|n<<4|more);for(int i=0;i<20;i+=5){uint64_t r=0;for(int j=0;j<5;j++)r=r<<10|b->rows[i+j];k=tenHash(k*31^r);}k|=1;
 uint64_t at=k>>(64-SeekBits);if(seekHeld[at].key==k)return seekHeld[at].v;
 int cells=4*n-60;for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);
#if SWIFT
 float z[SwiftScores] __attribute__((aligned(64)));prunerDrops(b->cols,b->rows,cells<20?1:cells/10,z);Skyline sky;skylineOf(b,&sky);
#else
 float z[LANDINGS];prunerPass(b->cols,b->rows,cells<20?1:cells/10,z);
#endif
 for(int q=0;q<7;q++){
  int g[MAXC],r[MAXC],c[MAXC],o[MAXC];float y[MAXC],w[MAXC],top=0;Board a[MAXC];
#if SWIFT
  int m=placementsFrom(&sky,q,g,r,c);if(!m)continue;for(int j=0;j<m;j++){if(placedTuck[j])prunerTucks(z);y[j]=z[placedTuck[j]*Half+slotAt[placedSlot[j]]+c[j]];}
#else
  int h[10],m=placements(b,q,g,r,c,h);if(!m)continue;for(int j=0;j<m;j++)y[j]=z[landing(h,q,g[j],r[j],c[j])];
#endif
  m=prunerKeep(y,m,8,s->mass[more],o);for(int j=0;j<m;j++){a[j]=after(b,g[o[j]],r[o[j]],c[o[j]]);w[j]=seekValue(a+j,n-1);if(w[j]>top)top=w[j];}
  if(more&&top>0){float least=top*expf(-s->within[more]),best=0;for(int t=0;t<s->replies[more]&&t<m;t++){int i=0;for(int j=1;j<m;j++)if(w[j]>w[i])i=j;if(w[i]<=0||(t&&w[i]<least))break;w[i]=-1;float u=seekOn(a+i,n-1,more-1,s);if(u>best)best=u;}top=best;}
  sum+=top;}
 seekHeld[at].key=k;return seekHeld[at].v=sum/7;
}
static Board seekMove(const Board*b,int piece){ // b's horizon: the pieces to come, with this one
 Board a[MAXC];float u[MAXC],v[MAXC],w[MAXC];int at[MAXC],m=choices(b,piece,a),n=b->horizon-1,k=0,pick;seekMoves++;if(!m){Board x=*b;x.finished=1;return x;}
 for(int j=0;j<m;j++)u[j]=v[j]=seekValue(a+j,n);
 for(;k<seekTop&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(k&&u[i]<v[at[0]]*expf(-seekWithin))break;at[k]=i;u[i]=-1;}
 pick=at[0];if(k<2||v[pick]<=seekLeast*TENPAY)return a[pick];
 seekLooked++;int first=pick;
 for(int d=0;d<2;d++){
  float top=0;for(int i=0;i<k;i++){w[i]=seekOn(a+at[i],n,d+1,seekShape+d);if(w[i]>top)top=w[i],pick=at[i];}
  if(d||seekNear<0||top<=0)break;
  int l=0;for(int i=0;i<k;i++)if(w[i]>=top*expf(-seekNear))at[l++]=at[i];k=l;if(k<2)break;}
 seekOther+=pick!=first;return a[pick];
}
