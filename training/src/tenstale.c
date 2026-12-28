/* Do a perfect-ten network's late values, and the pruner taught on another's play, still suit it? (PLAN.md, "the ending and the pruner of the new best player")
   Built as src/tentime.c, MODEL as there. BANK is what its BANK writes; m is the Tetrises still to make.
     tenstale boards BANK OUT MODEL        from its boards with 12 to 16 to come: played on without search, with fresh pieces, to 9 to 14 to come, a board each. OUT is src/tentime.c's FROM
     tenstale exact OUT LIMIT MODEL        a line a board: to come, m, its exact chance by counting (src/counted.h), or -1 if that takes over LIMIT boards. MODEL isn't asked
     tenstale claims OUT MODEL             a line a board: MODEL's chance, where the search asks the network
     tenstale prune BANK EVERY MODEL       one in EVERY of its boards, the network's best landing made: for each next piece, what keeping .80 and .85 of the pruner's odds loses of its best reply's chance, by the mean over
       two more pieces with nothing pruned. A line: board,to_come,weight,piece,replies,kept80,kept85,drops80,drops85 (the best is gone), lost80,lost85 (shares), then the board by a two-piece search pruned at .80 and .85 over the same unpruned */
#define main tentimeMain
#include "tentime.c"
#undef main
typedef struct{int32_t pos,landing,n;Board b;}Spot;
static int toMake(const Board*b,int n){int c=4*n;for(int i=0;i<20;i++)c+=__builtin_popcount(b->rows[i]);return c/40;}
int main(int argc,char**argv){
 assert(argc>3);char*mine[3]={0,0,argv[argc-1]};setup(3,mine);tenSetup();searchSetup();if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));held=calloc(1<<HeldBits,sizeof*held);FILE*f=fopen(argv[2],"rb");assert(f);
 if(!strcmp(argv[1],"boards")){FILE*o=fopen(argv[3],"wb");Taken t;Spot s={0};assert(o);
  for(int k=0;fread(&t,sizeof t,1,f)==1;k++){if(t.h>16)continue;Pieces r={mix64(k+0x57a1eull)};int to=9+k%6,p=t.p;Board b=t.b;if(to>t.h)continue;
   int h=t.h;for(;h>to&&!b.finished;h--){Board a[MAXC];int m=choices(&b,p,a),best=0;float u[MAXC];if(!m)break;for(int j=0;j<m;j++){u[j]=value(a[j],h-1);if(u[j]>u[best])best=j;}if(u[best]<=0)break;b=a[best];p=nextPiece(&r);}
   if(h>to||b.finished)continue;s.pos=k;s.landing=t.h;s.n=h;s.b=b;fwrite(&s,sizeof s,1,o);}
  return fclose(o);}
 if(!strcmp(argv[1],"exact")){Spot s;tenDepth=10;countUpTo(24,atol(argv[3]));while(fread(&s,sizeof s,1,f)==1){countAfresh();int m=toMake(&s.b,s.n);double v=m<=3?tally(&s.b,s.n):-1;printf("%d,%d,%.6g\n",s.n,m,over?-1:v);fflush(stdout);}return 0;}
 if(!strcmp(argv[1],"claims")){Spot s;tenDepth=8;while(fread(&s,sizeof s,1,f)==1)printf("%.6g\n",value(s.b,s.n)/TENPAY);return 0;}
 tenDepth=8;int every=atoi(argv[3]),keep=pruneReplies;Taken t;Shape all,p80,p85;shapeOf(&all,"2,3,2,1",1);shapeOf(&p80,".80,3,.80,1",1);shapeOf(&p85,".85,3,.85,1",1);all.id=1;p80.id=2;p85.id=3;puts("board,to_come,weight,piece,replies,kept80,kept85,drops80,drops85,lost80,lost85,look80,look85");
 for(int k=0;fread(&t,sizeof t,1,f)==1;k++){if(k%every||t.h<14)continue;Board a[MAXC];int m=choices(&t.b,t.p,a),best=0,n=t.h-1;float u[MAXC];if(!m)continue;for(int j=0;j<m;j++){u[j]=value(a[j],n);if(u[j]>u[best])best=j;}if(u[best]<=0)continue;Board b=a[best];float known;if(tenKnown(&b,n,&known))continue;
  pruneReplies=99;float full=lookOn(&b,n,1,&all);pruneReplies=keep;float l80=lookOn(&b,n,1,&p80),l85=lookOn(&b,n,1,&p85);if(full<=0)continue;Favour z;favours(&b,n,&z);
  for(int q=0;q<7;q++){Board c[MAXC],d[2][MAXC];int all_=choices(&b,q,c),kept[2];if(!all_)continue;for(int w=0;w<2;w++){massReplies=w?.85:.80;kept[w]=candidates(&b,q,&z,d[w]);}
   float v[MAXC],x[MAXC],top=0,had[2]={0,0};int at=-1;for(int j=0;j<all_;j++)v[j]=value(c[j],n-1),x[j]=-1;
   pruneReplies=99;float high=0;for(int i=0;i<5;i++){int j=-1;for(int y=0;y<all_;y++)if(x[y]<0&&(j<0||v[y]>v[j]))j=y;if(j<0||v[j]<=0||(i&&v[j]<high*expf(-1.5)))break;if(!i)high=v[j];x[j]=lookOn(c+j,n-1,1,&all);if(x[j]>top)top=x[j],at=j;}pruneReplies=keep;if(at<0)continue;
   int gone[2]={1,1};for(int w=0;w<2;w++)for(int i=0;i<kept[w];i++)for(int j=0;j<all_;j++)if(!memcmp(d[w][i].rows,c[j].rows,sizeof c[j].rows)&&d[w][i].tetrises==c[j].tetrises){if(x[j]>had[w])had[w]=x[j];if(j==at||x[j]==top)gone[w]=0;}
   printf("%d,%d,%.5g,%d,%d,%d,%d,%d,%d,%.5g,%.5g,%.6f,%.6f\n",k,n,t.v/t.take*top/full,q,all_,kept[0],kept[1],gone[0],gone[1],1-had[0]/top,1-had[1]/top,l80/full,l85/full);}
  fflush(stdout);}
}
