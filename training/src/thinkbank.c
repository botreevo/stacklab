// thinkbank SEED POSITIONS N G J model > FILE : close calls of the record player, each played on in several ways, for tuning a player with time to think (PLAN.md)
// The player (decide, with MORE_ON_HOLES) plays races of its own. One move in THIN: its choice and up to nine rivals within MARGIN points two pieces ahead are
// played on with the same pieces, luck out as in headroom.c, N times by the label player (ADAPT2, PRICE2), G by greedy play (or by the label player at PRICEG), and J times, on other pieces,
// by the judge (ADAPT2, PRICE3). Values are points over the board before the move, after MARK pieces. Binary: for each position ints race, left, piece, holes before, landings; for
// each landing its holes, then floats: search two ahead, search three ahead (mass DEEP), search four ahead (mass FARTHER); rivals over WITHIN behind three ahead are left out; then label N x marks, greedy G x marks, judge J x 2 (10 and 30 pieces). Timings go to stderr.
#define main race_main
#include "race.c"
#undef main
#ifndef LONGEST // pieces of the players' longest playouts
#define LONGEST 20
#endif
enum {Most=10,Marks=4};static const int marks[3][Marks]={{3,5,10,LONGEST},{3,5,10,LONGEST},{10,30}};static const int many[3]={4,4,2};
static float pieceValues(const Board *b,int left,float *f,Board *to){ // as headroom.c; to: the greedy landing of each piece
 float z[Scores],sum=0;if(b->finished||left<=0){memset(f,0,7*sizeof*f);return 0;}
 prunePass(b,left,z);
#if SWIFT
 Skyline sky;skylineOf(b,&sky);
#endif
 for(int q=0;q<7;q++){Board a[MAXC];float u[MAXC];int o[1];
#if SWIFT
  skyline=&sky;
#endif
  int k=ranked(b,q,left-1,a,u,o,1,z,0);
#if SWIFT
  skyline=0;
#endif
  f[q]=k?u[o[0]]:0;if(k)to[q]=a[o[0]];else{to[q]=*b;to[q].finished=1;}sum+=f[q];}
 return sum/7;
}
static int holesIn(const Board *b){int n=0;for(int j=0;j<10;j++)n+=bitLength(b->cols[j])-__builtin_popcount(b->cols[j]);return n;}
static float env(const char *n,float d){return getenv(n)?atof(getenv(n)):d;}
int main(int argc,char **argv){
 assert(argc==7);loadNetwork(argv[6]);pruneSetup();adaptiveSetup();uint32_t seed=atoi(argv[1]);int want=atoi(argv[2]),N[3]={atoi(argv[3]),atoi(argv[4]),atoi(argv[5])};
 __typeof__(fitted) strong=fitted;float strongPrice=price,usual=massReplies,margin=env("MARGIN",60);int thin=env("THIN",8);
 setenv("ADAPT",getenv("ADAPT2"),1);setenv("PRICE",getenv("PRICE2"),1);adaptiveSetup();__typeof__(fitted) cheap=fitted;float prices[3]={price,env("PRICEG",0),env("PRICE3",.002)},deep=env("DEEP",.95);
 Pieces g={(uint32_t)mix64(seed+0x7417ead0ull)};double spent[6]={0};long pieces[3]={0},moves=0,deeps=0,farthers=0;float within=env("WITHIN",1e9);price=strongPrice;
 for(int position=0,race=0;position<want;race++){
  Pieces p={(uint32_t)mix64(((uint64_t)seed<<32)+race+0x7b1ull)};Board b={0};
  for(int h=RACE_H;h>1&&!b.finished&&position<want;h--){
   int piece=nextPiece(&p);fitted=strong;clock_t t0=clock();Board chosen=decide(b,piece,h);spent[3]+=clock()-t0;moves++;
   if(!chosen.finished&&uniform(&g)*thin<1){
    Board a[MAXC],c[Most]={chosen};float v[MAXC],own[Most],far[Most],farther[Most];int n=choices(&b,piece,a),k=1;moreHere=0;massReplies=usual;
    own[0]=(chosen.score-b.score)+ahead(chosen,h-1,1);
    for(int i=0;i<n;i++)v[i]=a[i].finished||!memcmp(a[i].rows,chosen.rows,sizeof chosen.rows)?-INFINITY:(a[i].score-b.score)+ahead(a[i],h-1,1);
    while(k<Most&&n){int m=0;for(int i=0;i<n;i++)if(v[i]>v[m])m=i;if(!(v[m]>own[0]-margin))break;c[k]=a[m];own[k++]=v[m];v[m]=-INFINITY;}
    if(k>1){
     memset(memo,0,sizeof memo);massReplies=deep;t0=clock();for(int i=0;i<k;i++)far[i]=(c[i].score-b.score)+ahead(c[i],h-1,2);spent[4]+=clock()-t0;deeps+=k;
     {int m=1;for(int i=1;i<k;i++)if(far[i]>far[0]-within){c[m]=c[i];own[m]=own[i];far[m++]=far[i];}k=m;}
     massReplies=env("FARTHER",.9);memset(memo,0,sizeof memo);t0=clock();for(int i=0;i<k&&k>1;i++)farther[i]=(c[i].score-b.score)+ahead(c[i],h-1,3);spent[5]+=clock()-t0;farthers+=k>1?k:0;memset(memo,0,sizeof memo);massReplies=usual;
     if(k<2){position++;b=chosen;continue;}
     int head[5]={race,h,piece,holesIn(&b),k};fwrite(head,4,5,stdout);for(int i=0;i<k;i++){int x=holesIn(c+i);fwrite(&x,4,1,stdout);fwrite(own+i,4,1,stdout);fwrite(far+i,4,1,stdout);fwrite(farther+i,4,1,stdout);}
     fitted=cheap;
     for(int w=0;w<3;w++){price=prices[w];t0=clock();
      for(int i=0;i<k;i++)for(int r=0;r<N[w];r++){
       Pieces q={(uint32_t)mix64(((uint64_t)(seed*4096u+position)<<32)+r+(w==2?0xf00d0000ull:0xabcull))};Board s=c[i],to[7];int left=h-1,at=0;float luck=0,f[7],out[Marks];
       for(int t=0;;t++){
        int end=s.finished||left<=0||t==marks[w][many[w]-1];float mean=pieceValues(&s,left,f,to);
        while(at<many[w]&&(t==marks[w][at]||end))out[at++]=(s.score-b.score)-luck+mean;
        if(end)break;
        int x=nextPiece(&q);luck+=f[x]-mean;showGame(&s,left);s=w==1&&!prices[1]?to[x]:adaptive(s,x,left);left--;pieces[w]++;
       }
       fwrite(out,4,many[w],stdout);
      }
      spent[w]+=clock()-t0;
     }
     fflush(stdout);
    }
    position++;
   }
   b=chosen;
  }
 }
 double us=1e6/CLOCKS_PER_SEC;fprintf(stderr,"us a piece played on: label %.1f, greedy %.1f, judge %.1f; record player %.0f a move; three ahead %.0f a landing, four ahead %.0f\n",us*spent[0]/pieces[0],us*spent[1]/pieces[1],us*spent[2]/pieces[2],us*spent[3]/moves,us*spent[4]/deeps,us*spent[5]/farthers);
}
