/* The boards of src/tentime.c's games, found again from its .csv and .trace without searching: the deal gives the pieces, and the network's claim for the board after each move, kept in the trace, says which landing was played.
     tenreplay OUT MODEL NAME-FIRST...     with the MODEL (m: and all), SCRATCH build and BELIEVE of the games. For every board with a piece to be dealt: OUT.boards, twenty uint16 rows from the top; OUT.claims, three float32: pieces to come, the network's chance, the game's chance in the end;
       OUT.more, two float32: the luck of the pieces from this one to the end of the game or to where its luck stops counting (as tools/tensturdy.py, over 12 to come under 1e-5 or over .02), and the game's number less the first game's
   A game is followed until two landings that aren't the same board could have been played (nearly always lost boards that the network gives nothing); its later boards are left out. The last line on stderr says how many. Built as src/tentime.c.
   FROM=file and SEED=n, for games from src/tenspots.c's boards with EACH=1: as they were for src/tentime.c. */
#define TENPLAY_MAIN
#include "tenplay.c"
int main(int argc,char**argv){
 assert(argc>3);setup(3,argv);tenSetup();searchSetup();tenDepth=8;char name[600];FILE*o[3];const char*end[3]={"boards","claims","more"};for(int i=0;i<3;i++){snprintf(name,600,"%s.%s",argv[1],end[i]);o[i]=fopen(name,"wb");assert(o[i]);}
 long all=0,kept=0,games=0,whole=0,zero=0;int first0=-1;struct{int32_t pos,landing,n;Board b;}start={0,0,100,{0}};FILE*from=getenv("FROM")?fopen(getenv("FROM"),"rb"):0;
 for(int f=3;f<argc;f++){
  snprintf(name,600,"%s.csv",argv[f]);FILE*c=fopen(name,"r");snprintf(name,600,"%s.trace",argv[f]);FILE*t=fopen(name,"rb");assert(c&&t);char line[300];assert(fgets(line,300,c));
  while(fgets(line,300,c)){
   int g=atoi(line),n=0;float x[128][4];while(fread(x[n],16,1,t)==1&&x[n][0])assert(++n<127);float got=x[n][1];if(first0<0)first0=g;games++;
   double rest[128]={0};int stop=n;for(int i=0;i<n;i++)if(x[i][0]>12&&(x[i][1]<1e-5f||x[i][1]>.02f)){stop=i;break;}
   for(int i=n-1;i>=0;i--)rest[i]=rest[i+1]+(i<stop?x[i][2]:0);
   uint64_t deal=g;if(from){assert(g%1000==0&&!fseek(from,g/1000*(long)sizeof start,SEEK_SET)&&fread(&start,sizeof start,1,from)==1);deal=atoll(getenv("SEED"))+1000ull*start.pos;}Pieces r={mix64(deal+0x7e4ull)};Board b=start.b;all+=n;int i=0;
   for(;i<n;i++){int h=x[i][0];assert(h==start.n-i);float now=value(b,h)/TENPAY;if(now!=x[i][1]){fprintf(stderr,"game %d, %d to come: %g, not %g\n",g,h,now,x[i][1]);return 1;}
    float q[3]={h,x[i][1],got},m[2]={rest[i],g-first0};uint16_t w[20];for(int y=0;y<20;y++)w[y]=b.rows[y];fwrite(w,2,20,o[0]);fwrite(q,4,3,o[1]);fwrite(m,4,2,o[2]);kept++;
    int p=nextPiece(&r);if(i+1==n)break;Board a[MAXC];int k=choices(&b,p,a),at=-1,many=0;for(int j=0;j<k;j++)if(value(a[j],h-1)/TENPAY==x[i+1][1]&&(at<0||memcmp(a[j].rows,a[at].rows,sizeof b.rows)))at=j,many++;
    if(many!=1){if(!many){fprintf(stderr,"game %d, %d to come: no landing fits %g\n",g,h-1,x[i+1][1]);return 1;}if(got>0)zero++;break;}
    b=a[at];}
   whole+=i+1>=n;}
  fclose(c);fclose(t);}
 for(int i=0;i<3;i++)assert(!fclose(o[i]));fprintf(stderr,"%ld games, %ld followed to the end; %ld of %ld boards kept; %ld games with a chance in the end lost sight of\n",games,whole,kept,all,zero);}
