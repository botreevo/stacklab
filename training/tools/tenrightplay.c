/* Is a board with a cell in the right-hand column (where the long bars go) worth what the network says? (RESULTS.md, "Where the new best perfect-ten player still loses its tens")
     tenrightplay BANK MODEL BOARDS GAMES     built as src/tentime.c. By turns over the bank's boards with FROM (86) or more to come: the best landing of the network that leaves such a cell, if it's rated at RATED (.8) of its best or more, and its best of all.
   SHUT=1: the landing has to close both outer columns. FLIP=1: the boards mirrored.
   Each is played on GAMES times by the network alone, until the end can be counted (playOn in src/tenlost.c), the same pieces for both. A line a board: board,to_come,claim and share made of the one with the cell, then of the best. */
#define JUDGE_ONLY
#include "../src/tenlost.c"
static double playFrom(Board b,int n,int games,int k){double s=0;for(int r=0;r<games;r++){double l[2];s+=playOn(b,n,(Pieces){mix64(mix64(k+0x51077ull)+r)},l);}return s/games;}
int main(int argc,char**argv){char*mine[3]={0,0,argv[2]};setup(3,mine);tenSetup();searchSetup();tenDepth=10;countUpTo(17,20000);if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));int most=atoi(argv[3]),games=atoi(argv[4]),shut=getenv("SHUT")!=0,turn=getenv("FLIP")!=0,from=getenv("FROM")?atoi(getenv("FROM")):86,part=0,parts=1;if(getenv("PART"))sscanf(getenv("PART"),"%d,%d",&part,&parts);
 FILE*f=fopen(argv[1],"rb");Taken t;if(!part)puts("board,to_come,claim_right,played_right,claim_best,played_best");int done=0,seen=0;double rated=getenv("RATED")?atof(getenv("RATED")):.8;
 for(int k=0;done<most&&fread(&t,sizeof t,1,f)==1;k++){if(t.h<from)continue;if(turn)t.b=flipped(t.b);Board a[MAXC];int m=choices(&t.b,t.p,a),r=-1,b=-1;float u[MAXC];for(int j=0;j<m;j++){u[j]=value(a[j],t.h-1);if(b<0||u[j]>u[b])b=j;if(!a[j].finished&&a[j].cols[9]&&(!shut||a[j].cols[0])&&(r<0||u[j]>u[r]))r=j;}seen++;if(r<0||u[r]<rated*u[b])continue;if(done++%parts!=part)continue;
  printf("%d,%d,%.5g,%.5g,%.5g,%.5g\n",k,t.h,u[r]/TENPAY,playFrom(a[r],t.h-1,games,k),u[b]/TENPAY,playFrom(a[b],t.h-1,games,k));fflush(stdout);}if(!part)fprintf(stderr,"%d boards looked at for %d\n",seen,done);return 0;}
