// deathbank SEED RACES PLAYOUTS model > FILE : can choosing better avoid early deaths in 1,000-piece races? (PLAN.md, "Can early deaths at 1,000 pieces be chosen away?")
// The 1,000-piece record player (decide, with LATER and MORE_ON_HOLES) plays the part of RACES races with more than 340 pieces left. Each board is taken with a
// chance of (r/RISK)^POWER, at least FLOOR, where r is the network's chance of dying within the plan from it, before its piece is known and whatever follows. So
// each stands for 1/chance boards. Its choice and up to RIVALS landings within MARGIN points two pieces ahead are played on with the same pieces for WITHIN pieces by
// the label player (ADAPT2, PRICE2), luck out as in headroom.c, a death costing LATER_TRUTH for each piece after the plan. Any split of the playouts can choose, and the rest judge.
// Binary: ints race, left, piece, holes, landings; floats weight, risk, microseconds of all the playouts, of the looks three ahead and of those four ahead; for each landing its value two, three and four ahead, then PLAYOUTS
// values in points from before the move, then PLAYOUTS floats: 1 if it died. Each race ends with race, -1, pieces played, topped out, 0. Totals go to stderr.
#define main race_main
#include "race.c"
#undef main
#if !PRUNER || !ADAPTIVE || !LATER || !MORE_ON_HOLES
#error "build as the 1,000-piece record player, with LATER=1 and MORE_ON_HOLES=1"
#endif
enum {Most=8};
static float pieceValues(const Board *b,int left,float *f){ // as in playout.c
 float z[Scores],sum=0;if(b->finished||left<=0){memset(f,0,7*sizeof*f);return 0;}
 prunePass(b,left,z);
 for(int q=0;q<7;q++){Board a[MAXC];float u[MAXC];int o[1];f[q]=ranked(b,q,left-1,a,u,o,1,z,0)?u[o[0]]:0;sum+=f[q];}
 return sum/7;
}
static float env(const char *n,float d){return getenv(n)?atof(getenv(n)):d;}
#define WORTH(h,w) (laterWorth=(h)>PLAN?((h)-PLAN)*(w):0)
#define PLANNED(h) ((h)<PLAN?(h):PLAN)
static float riskOf(Board b){float was=laterWorth;laterWorth=0;float v=value(b,PLAN);laterWorth=1e6;float r=1-(value(b,PLAN)-v)/1e6;laterWorth=was;return r;}
int main(int argc,char **argv){
 assert(argc==5);loadNetwork(argv[4]);pruneSetup();adaptiveSetup();uint32_t seed=atoi(argv[1]);int races=atoi(argv[2]),N=atoi(argv[3]);assert(N>0&&N<=1024);
 __typeof__(fitted) strong=fitted;float strongPrice=price,usual=massReplies,margin=env("MARGIN",120),full=env("RISK",.03),power=env("POWER",4),floor_=env("FLOOR",.001),played=env("LATER_WORTH",0),truth=env("LATER_TRUTH",88);
 int rivals=env("RIVALS",5),within=env("WITHIN",30);float deep=env("DEEP",.95);assert(rivals<Most);
 setenv("ADAPT",getenv("ADAPT2"),1);setenv("PRICE",getenv("PRICE2"),1);adaptiveSetup();__typeof__(fitted) cheap=fitted;float cheapPrice=price;
 Pieces g={(uint32_t)mix64(seed+0xdea7ba4bull)};long moves=0,steps=0,taken=0,deaths=0;double spentPlay=0,spentOn=0;price=strongPrice;static float out[Most][1024],died[Most][1024];
 for(int race=0;race<races;race++){
  Pieces p={(uint32_t)mix64(((uint64_t)seed<<32)+race+0x3a7eull)};Board b={0};int h=RACE_H;
  for(;h>PLAN&&!b.finished;h--){
   float risk=riskOf(b),chance=powf(risk/full,power);if(chance<floor_)chance=floor_;if(chance>1)chance=1;int take=uniform(&g)<chance,piece=nextPiece(&p);
   fitted=strong;WORTH(h,played);clock_t t0=clock();Board chosen=decide(b,piece,PLAN);spentPlay+=clock()-t0;moves++;
   if(take&&!chosen.finished){
    Board a[MAXC],c[Most]={chosen};float v[MAXC],own[Most],three[Most],four[Most];double look3=0,look4=0;int n=choices(&b,piece,a),k=1;moreHere=0;massReplies=usual;
    own[0]=(chosen.score-b.score)+ahead(chosen,PLAN-1,1);
    for(int i=0;i<n;i++)v[i]=a[i].finished||!memcmp(a[i].rows,chosen.rows,sizeof chosen.rows)?-INFINITY:(a[i].score-b.score)+ahead(a[i],PLAN-1,1);
    while(k<=rivals&&n){int m=0;for(int i=0;i<n;i++)if(v[i]>v[m])m=i;if(!(v[m]>own[0]-margin))break;c[k]=a[m];own[k++]=v[m];v[m]=-INFINITY;}
    if(k>1){ // the same landings looked at three and four ahead, keeping DEEP of the pruner's odds; the memory doesn't know the share kept
     memset(memo,0,sizeof memo);massReplies=deep;t0=clock();for(int i=0;i<k;i++)three[i]=(c[i].score-b.score)+ahead(c[i],PLAN-1,2);look3=clock()-t0;
     memset(memo,0,sizeof memo);t0=clock();for(int i=0;i<k;i++)four[i]=(c[i].score-b.score)+ahead(c[i],PLAN-1,3);look4=clock()-t0;memset(memo,0,sizeof memo);massReplies=usual;
    }
    taken++;t0=clock();fitted=cheap;price=cheapPrice;
    if(k>1)for(int i=0;i<k;i++)for(int r=0;r<N;r++){
     Pieces q={(uint32_t)mix64((mix64(((uint64_t)seed<<32)+race)^(uint64_t)h<<32)+r+0xabcull)};Board s=c[i];int left=h-1;float luck=0,f[7];
     for(int t=0;;t++){
      WORTH(left,truth);showGame(&s,PLANNED(left));float mean=pieceValues(&s,PLANNED(left),f);
      if(s.finished||left<=0||t>=within){out[i][r]=(s.score-b.score)-luck+mean;died[i][r]=s.finished;break;}
      int x=nextPiece(&q);luck+=f[x]-mean;WORTH(left,played);s=adaptive(s,x,PLANNED(left));left--;steps++;
     }
    }
    double on=clock()-t0;spentOn+=on;price=strongPrice;
    int holes=0;for(int j=0;j<10;j++)holes+=bitLength(b.cols[j])-__builtin_popcount(b.cols[j]);
    int head[5]={race,h,piece,holes,k};float more[5]={1/chance,risk,on*1e6/CLOCKS_PER_SEC,look3*1e6/CLOCKS_PER_SEC,look4*1e6/CLOCKS_PER_SEC};fwrite(head,4,5,stdout);fwrite(more,4,5,stdout);
    for(int i=0;i<k&&k>1;i++){fwrite(own+i,4,1,stdout);fwrite(three+i,4,1,stdout);fwrite(four+i,4,1,stdout);fwrite(out[i],4,N,stdout);fwrite(died[i],4,N,stdout);}
   }
   b=chosen;
  }
  int end[5]={race,-1,RACE_H-h,b.finished,0};deaths+=b.finished;fwrite(end,4,5,stdout);fflush(stdout);
 }
 double us=1e6/CLOCKS_PER_SEC;fprintf(stderr,"%d races, %ld died early, %ld moves at %.0f us, %ld boards taken, %ld pieces played on at %.1f us\n",races,deaths,moves,us*spentPlay/moves,taken,steps,us*spentOn/(steps+1));
}
