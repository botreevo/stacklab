/* Where a perfect-ten player still loses its tens (PLAN.md, "Where does the new best perfect-ten player still lose the most tens?")
     tenlost BANK SETTINGS PICKS MODEL     built as src/tentime.c. BANK is what its BANK writes, SETTINGS its file of settings, PICKS what its `scores` writes for another network on the same BANK (its settings by turns as FROM says), or - for none
   For each board (PART=i,n takes every n-th): the landing of the network alone, of each player in SETTINGS and of PICKS, and every other landing within WITHIN (.12) of the best by a look two pieces past the next one, MOST (6) at most.
   Each is played on GROUPS (8) x EACH (40) times by the network alone, with the same pieces for all of a board's landings, until the count is exact (one Tetris to make, 10 or fewer to come): no network's opinion of any board is in the result.
   PLAYERS="name:from=setting,from=setting;name:..." names the players by pieces to come, this one included. OTHER="from=column,..." the same for PICKS.
   A line a board: board,to_come,chance,weight,landings, then for each played landing: number,players that take it (a sum of 1 for the network alone, 2, 4, ... for PLAYERS, the last for PICKS), its value by the network, by the look, then for each group the mean chance and the mean luck
   by the network with 40 or more to come and with fewer (what the piece dealt was worth over the average one; none counted after the board is as good as lost or beyond belief). */
#define main tentimeMain
#include "tentime.c"
#undef main
static int end=8;static double drop=.01;static double least=1e-6,beyond=.9;
static double playOn(Board b,int n,Pieces r,double*luck){luck[0]=luck[1]=0;int count=1;float known;Pieces toss={mix64(r.state+77)};double times=1,all=value(b,n)/TENPAY;
 for(;;n--){if(b.finished)return 0;if(tenKnown(&b,n,&known))return times*known;if(n<2)return 0;if(n<=end&&n>4&&10-b.tetrises<=3){countAfresh();double x=tally(&b,n);if(!over)return times*x;}
  int p=nextPiece(&r);static Board a[MAXC];Board go=b;float top=0,mean=0;int m=0;double had=value(b,n)/TENPAY;if(had<drop*all/times){if(uniform(&toss)>=.1)return 0;times*=10;}if(had<least||had>beyond)count=0;
  if(count){for(int q=0;q<7;q++){int c=choices(&b,q,a),i=0;float u=0;for(int j=0;j<c;j++){float v=value(a[j],n-1);if(v>u)u=v,i=j;}mean+=u/7;if(q==p){top=u;m=c;if(c)go=a[i];}}luck[n<40]+=times*(top-mean)/TENPAY;}
  else{m=choices(&b,p,a);int i=0;for(int j=0;j<m;j++){float v=value(a[j],n-1);if(v>top)top=v,i=j;}if(m)go=a[i];}
  if(!m||top<=0)return 0;b=go;}}
#ifndef JUDGE_ONLY // tools/tenrightplay.c uses playOn
int main(int argc,char**argv){
 assert(argc==5);if(getenv("DROP"))drop=atof(getenv("DROP"));if(getenv("LOW"))least=atof(getenv("LOW"));if(getenv("HIGH"))beyond=atof(getenv("HIGH"));char*mine[3]={0,0,argv[4]};setup(3,mine);tenSetup();searchSetup();tenDepth=10;countUpTo(17,getenv("LIMIT")?atol(getenv("LIMIT")):20000);if(getenv("END"))end=atoi(getenv("END"));if(getenv("BELIEVE"))believeSetup(atof(getenv("BELIEVE")));held=calloc(1<<HeldBits,sizeof*held);settingsOf(argv[2]);
 int part=0,parts=1,most=getenv("MOST")?atoi(getenv("MOST")):6,G=getenv("GROUPS")?atoi(getenv("GROUPS")):8,E=getenv("EACH")?atoi(getenv("EACH")):40;double within=getenv("WITHIN")?atof(getenv("WITHIN")):.12;if(getenv("PART"))sscanf(getenv("PART"),"%d,%d",&part,&parts);
 const Set*by[8][RACE_H+1]={0};int players=0,other[RACE_H+1]={0};{char*x,*y,*s=strdup(getenv("PLAYERS"));for(s=strtok_r(s,";",&x);s;s=strtok_r(0,";",&x),players++){s=strchr(s,':')+1;for(char*t=strtok_r(s,",",&y);t;t=strtok_r(0,",",&y)){int from,c;assert(sscanf(t,"%d=%n",&from,&c)==1);int i=0;while(i<sets&&strcmp(set[i].name,t+c))i++;assert(i<sets&&players<8);for(int h=from;h<=RACE_H;h++)by[players][h]=set+i;}}}
 FILE*f=fopen(argv[1],"rb"),*g=strcmp(argv[3],"-")?fopen(argv[3],"r"):0;assert(f);char line[4000];if(g){assert(fgets(line,4000,g));char*y,*s=strdup(getenv("OTHER"));for(char*t=strtok_r(s,",",&y);t;t=strtok_r(0,",",&y)){int from,c;assert(sscanf(t,"%d=%d",&from,&c)==2);for(int h=from;h<=RACE_H;h++)other[h]=c;}}
 Shape look;shapeOf(&look,".95,3,.95,1",1);look.id=9;Taken t;
 for(int k=0;fread(&t,sizeof t,1,f)==1;k++){int theirs=-1;if(g){assert(fgets(line,4000,g)&&atoi(line)==k);char*s=strtok(line,",\n");for(int c=0;c<other[t.h];c++)s=strtok(0,",\n");theirs=atoi(s);}
  if(k%parts!=part)continue;Board a[MAXC];float u[MAXC],w[MAXC];int m=choices(&t.b,t.p,a),best=0,n=t.h-1,by_[MAXC]={0},in=0;if(!m)continue;for(int j=0;j<m;j++){u[j]=value(a[j],n);w[j]=-1;if(u[j]>u[best])best=j;}if(u[best]<=0)continue;
  by_[best]|=1;for(int i=0;i<players;i++){memcpy(shape,by[i][t.h]->s,sizeof shape);by_[searched(a,u,m,n,by[i][t.h]->top,by[i][t.h]->within,by[i][t.h]->near)]|=2<<i;}if(theirs>=0){assert(theirs<m);by_[theirs]|=2<<players;}
  float top=0;for(int j=0;j<m;j++)if(by_[j]||u[j]>=u[best]*expf(-.7)){w[j]=lookOn(a+j,n,1,&look);if(w[j]>top)top=w[j];}
  int take[MAXC]={0};for(int j=0;j<m;j++)if(by_[j])take[j]=1,in++;while(in<most){int l=-1;for(int j=0;j<m;j++)if(!take[j]&&w[j]>=top*exp(-within)&&w[j]>0&&(l<0||w[j]>w[l]))l=j;if(l<0)break;take[l]=1;in++;}
  printf("%d,%d,%.5g,%.5g,%d",k,t.h,t.v,t.v/t.take,in);if(in>1)for(int j=0;j<m;j++)if(take[j]){printf(",%d,%d,%.5g,%.5g",j,by_[j],u[j]/TENPAY,w[j]/TENPAY);
   for(int h=0;h<G;h++){double S[3]={0};for(int r=0;r<E;r++){double l[2],x=playOn(a[j],n,(Pieces){mix64(mix64(k+0x105711ull)+h*1000+r)},l);S[0]+=x/E;S[1]+=l[0]/E;S[2]+=l[1]/E;}printf(",%.5g,%.5g,%.5g",S[0],S[1],S[2]);}}
  puts("");fflush(stdout);}
 return 0;}
#endif
