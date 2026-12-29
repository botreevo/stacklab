/* The boards where the perfect-ten player's search ends, and what the network thinks of them two pieces further on: lessons for fitted/tenleaffit.c. PLAN.md, "Teaching the perfect-ten network the boards where the search ends".
     tenleaves MODEL SHARE NAME OUT     NAME.claims and NAME.boards: positions from src/tenplay.c's games. One with chance v is taken with the chance min(1, SHARE x v), with a random next piece.
   Of its landings the best 5 within 1.5 in the log of the chance are looked at two pieces on, as today's player does first. Those within NEAR (.15) of the best, by that look or by the labels', are kept, if they're two or more.
   Each is written as one Landing: the 49 boards the look ends on (the next piece, then the one after), the network's own value of each and its value two pieces on from there, looked at in the same way. The table counts the last ten pieces.
   PLAYS=8: lessons from playouts in place of labels (then label is own). Each kept landing is played on 8 times for STEPS (6) pieces by the network alone, rivals with the same pieces, ending in its value, the luck of the pieces taken out.
   OUT.plays has two float32 a landing: the means of the odd ones and of the even ones, 100,000 x the chance.
   RIGHT=.5, with PLAYS: of the landings that leave a cell in the right-hand column, the best is kept too, whatever the look says, if the network gives it that share of its best or more. It's played on for RIGHTSTEPS (30) pieces, with PLAIN=1 with the luck left in (PLAIN=2: for every landing), and marked in its first leaf's unused.
   SHUT=1, with RIGHT: only positions with such a landing, and it has to close both outer columns. FLIP=1: every board mirrored. LEASTCOME=86: only those with so many to come.
   JUDGE=NET[,NET], with PLAYS and built with -DONE_OF: OUT.judged is OUT.plays again, from the same playouts, but the board each ends on is worth what these networks say. Not the player's relatives, so nothing is flattered.
   Built and set as src/tentime.c, with SHAPE1. Boards with fewer than 14 to come are left out. */
#define main timeMain
#include "tentime.c"
#undef main
#include "tenleaves.h"
static float lookKeep(const Board*b,int n,int more,Leaf*out){ // lookOn, but it keeps the boards at its end
 const Shape*s=shape;int each=more?7:1;float v,sum=0;memset(out,0,7*each*sizeof*out);if(tenKnown(b,n,&v)){for(int i=0;i<7*each;i++)out[i].own=out[i].label=TENPAY*v;return TENPAY*v;}
 massReplies=s->mass[more];Favour f;favours(b,n,&f);
 for(int q=0;q<7;q++){Board a[MAXC];float w[MAXC];massReplies=s->mass[more];int m=candidates(b,q,&f,a),pick=-1;float top=0;for(int j=0;j<m;j++){w[j]=value(a[j],n-1);if(w[j]>top)top=w[j],pick=j;}
  if(!more){if(pick>=0){float known;Leaf*l=out+q;l->own=top;l->left=tenKnown(a+pick,n-1,&known)?-1:n-1;memcpy(l->rows,a[pick].rows,sizeof l->rows);}}
  else if(top>0){float least=top*expf(-s->within[more]),best=0;for(int c=0;c<s->replies[more]&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(w[j]>w[i])i=j;if(w[i]<=0||(c&&w[i]<least))break;w[i]=-1;Leaf l[7];float u=lookKeep(a+i,n-1,0,l);if(u>best)best=u,memcpy(out+7*q,l,sizeof l);}top=best;}
  sum+=top;}
 return sum/7;}
int main(int argc,char**argv){
 assert(argc==5);char*mine[]={0,0,argv[1],0,0,0},*j=getenv("JUDGE");FILE*q=0;if(j){j=strdup(j);for(char*t=strtok(j,",");t;t=strtok(0,","))assert(others<2),mine[3+others++]=t;char n3[400];snprintf(n3,400,"%s.judged",argv[4]);q=fopen(n3,"wb");assert(q);}setup(3+others,mine);tenSetup();searchSetup();held=calloc(1<<HeldBits,sizeof*held);shapeOf(shape,getenv("SHAPE1"),1);shape[0].id=1;
 int plays=getenv("PLAYS")?atoi(getenv("PLAYS")):0,steps=getenv("STEPS")?atoi(getenv("STEPS")):6;FILE*y=0;if(plays){char n2[400];snprintf(n2,400,"%s.plays",argv[4]);y=fopen(n2,"wb");assert(y);}uint64_t file=0;for(char*x=argv[3];*x;x++)file=mix64(file^(unsigned char)*x);double rated=plays&&getenv("RIGHT")?atof(getenv("RIGHT")):0;int far=getenv("RIGHTSTEPS")?atoi(getenv("RIGHTSTEPS")):30;int plain=getenv("PLAIN")?atoi(getenv("PLAIN")):0;int shut=getenv("SHUT")!=0,turn=getenv("FLIP")!=0,least=getenv("LEASTCOME")?atoi(getenv("LEASTCOME")):14;long right=0;double portion=atof(argv[2]),near=getenv("NEAR")?atof(getenv("NEAR")):.15,off=0;char name[400];snprintf(name,400,"%s.claims",argv[3]);FILE*c=fopen(name,"rb");snprintf(name,400,"%s.boards",argv[3]);FILE*g=fopen(name,"rb"),*o=fopen(argv[4],"wb");assert(c&&g&&o);
 float s[3];uint16_t w[20];int id=0;long asked=0,kept=0,landings=0;
 while(fread(s,12,1,c)==1){assert(fread(w,40,1,g)==1);id++;if(s[0]<least)continue;double v=12.25*s[1],take=fmin(1,portion*v);uint64_t z=mix64(id*1000003ull+mix64(0x1eaf+shut+2*turn));if((z>>11)*0x1p-53>=take)continue;
  int n=s[0]-1,cells=4*(n+1);Board b={0};for(int y=0;y<20;y++)for(int t=0;t<10;t++)if(w[y]>>(9-t)&1)flip(&b,y,t),cells++;assert(cells%40==0);b.tetrises=10-cells/40;if(turn)b=flipped(b);asked++;
  static Board a[MAXC];float u[MAXC];int at[5],k=0,m=choices(&b,mix64(z)%7,a);for(int j=0;j<m;j++)u[j]=value(a[j],n);
  for(;k<5&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]<=0||(k&&u[i]<value(a[at[0]],n)*expf(-1.5)))break;at[k]=i;u[i]=-1;}
  int extra=-1;if(rated>0&&k){int r=-1;float w[MAXC];for(int j=0;j<m;j++){w[j]=value(a[j],n);if(!a[j].finished&&a[j].cols[9]&&(!shut||a[j].cols[0])&&(r<0||w[j]>w[r]))r=j;}
   if(r>=0&&w[r]>=rated*w[at[0]]&&w[r]>0){for(int i=0;i<k;i++)if(at[i]==r)extra=i;if(extra<0){if(k<5)k++;extra=k-1;at[extra]=r;}right++;}}
  if(shut&&extra<0)continue;
  if(k<2)continue;static Landing l[5];double now_[5],then[5],top=0,high=0;float known;int dull=0;
  for(int i=0;i<k;i++){dull|=tenKnown(a+at[i],n,&known);now_[i]=lookKeep(a+at[i],n,1,l[i].leaf);double same=lookOn(a+at[i],n,1,shape);off=fmax(off,fabs(now_[i]-same)/fmax(1e-9,same));if(now_[i]>top)top=now_[i];}
  if(dull||top<=0)continue;
  for(int i=0;i<k;i++){then[i]=0;if(now_[i]<top*exp(-near-.35)&&i!=extra)continue;for(int j=0;j<49;j++){Leaf*e=l[i].leaf+j;if(e->left>0&&!plays){Board x={0};for(int y=0;y<20;y++)for(int t=0;t<10;t++)if(e->rows[y]>>(9-t)&1)flip(&x,y,t);int full=4*e->left;for(int y=0;y<20;y++)full+=__builtin_popcount(e->rows[y]);assert(full%40==0);x.tetrises=10-full/40;assert(fabsf(value(x,e->left)/e->own-1)<1e-3);e->label=lookOn(&x,e->left,1,shape);}else e->label=e->own;then[i]+=e->label/49;}if(then[i]>high)high=then[i];}
  int many=0,at_[5];for(int i=0;i<k;i++)if(now_[i]>=top*exp(-near)||i==extra||(!plays&&then[i]>=high*exp(-near)))at_[many++]=i;if(many<2)continue;kept++;
  for(int i=0;i<many;i++){Landing*x=l+at_[i];x->position=id;x->many=many;x->come=n;x->weight=v/take;x->leaf[0].unused=at_[i]==extra;fwrite(x,sizeof*x,1,o);landings++;
   if(plays){float half[2]={0},half2[2]={0};for(int h=0;h<plays;h++){double luck,v=shortPlay(a[at[at_[i]]],n,(Pieces){mix64(mix64(file+id*7919ull)+h*31ull)},at_[i]==extra?far:steps,&luck);double out=plain>1||(at_[i]==extra&&plain)?0:luck;half[h&1]+=(v-out)*TENPAY/12.25/(plays/2);half2[h&1]+=(otherEnd-out)*TENPAY/12.25/(plays/2);}fwrite(half,8,1,y);if(q)fwrite(half2,8,1,q);}}}
 assert(!fclose(o)&&(!y||!fclose(y))&&(!q||!fclose(q)));fprintf(stderr,"%s: %ld positions looked at, %ld kept, %ld landings, %ld positions with one in the right-hand column; the look agrees with the player's to %.1g\n",argv[3],asked,kept,landings,right,off);assert(off<1e-5);
}
