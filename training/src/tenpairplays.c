/* What boards from src/tenpairasks.c make when they're played on, by one network alone, no search:   tenpairplays MODEL IN.asks OUT PLAYS STEPS PART,PARTS     (m: and all; built as src/tentime.c)
   kind 0: PLAYS times STEPS pieces, ending in the network's value. The others: PLAYS times until the count is exact (playOn in src/tenlost.c), so no network's opinion of any board is in them. The luck of the pieces out, as each network sees it. All landings of a group get the same pieces.
   OUT: for each board of the part two float32, the means of the even and of the odd plays, the chance of ten. */
#define JUDGE_ONLY
#include "tenlost.c"
#include "tenpairask.h"
int main(int argc,char**argv){
 assert(argc==7);char*mine[3]={0,0,argv[1]};setup(3,mine);tenSetup();searchSetup();tenDepth=10;countUpTo(17,20000);if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));int plays=atoi(argv[4]),steps=atoi(argv[5]),part,parts;assert(sscanf(argv[6],"%d,%d",&part,&parts)==2&&plays%2==0);
 FILE*f=fopen(argv[2],"rb"),*o=fopen(argv[3],"wb");assert(f&&o);Ask q;
 while(fread(&q,sizeof q,1,f)==1){if(q.group%parts!=part)continue;int n=q.left,cells=4*n;Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(q.rows[y]>>(9-x)&1)flip(&b,y,x),cells++;assert(cells%40==0);b.tetrises=10-cells/40;float half[2]={0};
  for(int h=0;h<plays;h++){Pieces r={mix64(mix64(q.group+0x9a1full)+h*31ull)};double x,l[2]={0};if(q.kind==0){x=shortPlay(b,n,r,steps,l);x-=l[0];}else x=playOn(b,n,r,l)*12.25-(l[0]+l[1])*12.25;half[h&1]+=x/(plays/2);}
  fwrite(half,4,2,o);}
 return fclose(o);}
