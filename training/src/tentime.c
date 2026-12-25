/* Perfect tens against time a move (PLAN.md, "Perfect tens against time a move"): whole games by players that search in different ways, with the luck of the pieces beside each.
     tentime FIRST GAMES MODEL     The game, its ending and the count of the last pieces are src/tenplay.c's (KIND=1 isn't needed: the chance is exact before those pieces).
   ONE="top within"      the best `top` landings by the network, within `within` in the log of the chance, are searched two pieces ahead (without it the network's best is played)
   TWO=x, THREE=x        those within x of the best by that are searched three pieces ahead, and then those within x by that four
   SHAPE1, SHAPE2, SHAPE3="mass0,replies1,mass1,within1[,replies2,mass2,within2[,...]]"   how each of the three looks: with d more pieces to look at after the next one, `replies` d go on,
                         those within `within` d in the log, and landings are kept until the pruner's odds add up to `mass` d (at most 8 landings, KEEP=n for another number)
   With ONE="3 1", SHAPE1=.95,3,.95,1 it's the counting player, and with ONE="5 1.5", TWO=.03 and SHAPE2=.95,3,.95,1,3,.95,1 today's best.
   LEGACY=1 plays by tenplay.c's own code instead (its LOOK=3, or DEEP), to check that.
   A line a game: game,left,made,chance (exact, of the board with `left` to come),luck (how much more the pieces dealt were worth than the average one, by the network, in chance), moves and seconds of its search.
   TRACE=file: four float32 a move: pieces to come with it, the network's chance before it's dealt, its luck, seconds. A move with 0 to come ends a game. */
#define TENPLAY_MAIN
#include "tenplay.c"
enum{Deep=4,HeldBits=18};typedef struct{float mass[Deep],within[Deep];int replies[Deep];uint64_t id;}Shape;
static Shape shape[3];static struct{uint64_t key;float v;}*held;
static float lookOn(const Board*b,int n,int more,const Shape*s){ // the mean over the next piece of its best reply, `more` further pieces ahead for the best of them
 float v,sum=0;if(tenKnown(b,n,&v))return TENPAY*v;
 uint64_t k=mix64(n*64+more*8+s->id);for(int i=0;i<20;i+=5){uint64_t r=0;for(int j=0;j<5;j++)r=r<<10|b->rows[i+j];k=mix64(k^r);}k|=1;
 uint64_t at=k>>(64-HeldBits);if(held[at].key==k)return held[at].v;
 massReplies=s->mass[more];Favour f;favours(b,n,&f);
 for(int q=0;q<7;q++){Board a[MAXC];float w[MAXC];massReplies=s->mass[more];int m=candidates(b,q,&f,a);float top=0;for(int j=0;j<m;j++){w[j]=value(a[j],n-1);if(w[j]>top)top=w[j];}
  if(more&&top>0){float least=top*expf(-s->within[more]),best=0;for(int c=0;c<s->replies[more]&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(w[j]>w[i])i=j;if(w[i]<=0||(c&&w[i]<least))break;w[i]=-1;float u=lookOn(a+i,n-1,more-1,s);if(u>best)best=u;}top=best;}
  sum+=top;}
 held[at].key=k;return held[at].v=sum/7;}
static int searched(const Board*a,const float*v,int m,int n,int most,float within,const float*near){ // the landing to play
 float u[MAXC],w[MAXC];int at[MAXC],k=0,pick;memcpy(u,v,m*sizeof*u);
 for(;k<most&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(k&&u[i]<v[at[0]]*expf(-within))break;at[k]=i;u[i]=-1;}
 pick=at[0];if(k<2||v[pick]<=0)return pick;
 for(int d=0;d<3;d++){
  float top=0;for(int i=0;i<k;i++){w[i]=lookOn(a+at[i],n,d+1,shape+d);if(w[i]>top)top=w[i],pick=at[i];}
  if(d==2||near[d]<0||top<=0)break;
  int l=0;for(int i=0;i<k;i++)if(w[i]>=top*expf(-near[d]))at[l++]=at[i];k=l;if(k<2)break;}
 return pick;}
int main(int argc,char**argv){
 assert(argc==4);char*mine[]={0,0,argv[3]};setup(3,mine);tenSetup();searchSetup();tenDepth=8;countUpTo(16,20000);int first=atoi(argv[1]),games=atoi(argv[2]),most=0,legacy=getenv("LEGACY")!=0;float within=0,near[2]={-1,-1},usual=massReplies;
 held=calloc(1<<HeldBits,sizeof*held);if(getenv("ONE"))assert(sscanf(getenv("ONE"),"%d %f",&most,&within)==2);if(getenv("TWO"))near[0]=atof(getenv("TWO"));if(getenv("THREE"))near[1]=atof(getenv("THREE"));if(getenv("KEEP"))pruneReplies=atoi(getenv("KEEP"));
 float deep=getenv("DEEP")?atof(getenv("DEEP")):0;
 for(int i=0;i<3;i++){char name[8];sprintf(name,"SHAPE%d",i+1);char*s=getenv(name);if(!s){assert(i?near[i-1]<0:!most);continue;}shape[i].id=i+1;int c;assert(sscanf(s,"%f%n",shape[i].mass,&c)==1);s+=c;for(int d=1;d<=i+1;d++){assert(sscanf(s,",%d,%f,%f%n",shape[i].replies+d,shape[i].mass+d,shape[i].within+d,&c)==3);s+=c;}assert(!*s);}
 FILE*trace=getenv("TRACE")?fopen(getenv("TRACE"),"wb"):0;puts("game,left,made,chance,luck,moves,seconds");
 for(int g=first;g<first+games;g++){
  Pieces r={mix64(g+0x7e4ull)};Board b={0};int at=-1,made=0,moves=0;double chance=0,luck=0,spent=0;
  for(int h=RACE_H;h>1&&!b.finished&&at<0;h--){
   int p=nextPiece(&r);float before=trace?value(b,h)/TENPAY:0,top[7]={0},mean=0;Board a[MAXC];float u[MAXC];int m=choices(&b,p,a),best=0;
   struct timespec t0,t1;clock_gettime(CLOCK_MONOTONIC,&t0);
   for(int j=0;j<m;j++){u[j]=value(a[j],h-1);if(u[j]>u[best])best=j;}float mine=m?u[best]:0;
   double all=-1;if(m){all=counted(a,m,h-1,u);if(all>=0){for(int j=best=0;j<m;j++)if(u[j]>u[best])best=j;}
    else if(h>10&&legacy&&deep)best=closest(a,u,m,h-1,deep);
    else if(legacy||(h<=10&&most)){ // with 10 pieces or fewer left that can't be counted, the counting player's search, as in tenplay.c
     massReplies=usual;float high=-1,least=u[best]*expf(-margin);int pick=best,close=0;for(int j=0;j<m;j++)close+=u[j]>=least;
     if(close>1&&u[best]>0)for(int k=0;k<3&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY||(k&&u[i]<least))break;u[i]=-INFINITY;float v=reply(a+i,h-1,1);if(v>high){high=v;pick=i;}}best=pick;}
    else if(most)best=searched(a,u,m,h-1,most,within,near);}
   clock_gettime(CLOCK_MONOTONIC,&t1);double took=t1.tv_sec-t0.tv_sec+1e-9*(t1.tv_nsec-t0.tv_nsec);spent+=took;moves++;
   for(int q=0;q<7;q++){if(q==p)top[q]=mine;else{Board c[MAXC];int k=choices(&b,q,c);for(int j=0;j<k;j++){float v=value(c[j],h-1);if(v>top[q])top[q]=v;}}mean+=top[q]/7;}
   float l=(mine-mean)/TENPAY;luck+=l;if(trace){float x[4]={h,before,l,took};fwrite(x,16,1,trace);}
   if(!m){at=h-1;made=b.tetrises;break;}
   b=a[best];float known;if(all>=0||tenKnown(&b,h-1,&known)||h<=4){at=h-1;made=b.tetrises;chance=all>=0?all:exact(&b,h-1);}
  }
  if(trace){float x[4]={0,chance,0,0};fwrite(x,16,1,trace);}
  printf("%d,%d,%d,%.7g,%.7g,%d,%.5f\n",g,at,made,chance,luck,moves,spent);fflush(stdout);
 }
 assert(!trace||!fclose(trace));
}
