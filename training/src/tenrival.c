/* Rivals for the chances the app goes by, all with the cap: which one is fooled least by wrecked boards? PLAN.md, "Which way round to ask".
     0 today: the first network one way round, no cap    1 the second network, both ways, the larger    A 2 the second, the way its lower edge says    B 3 the first, the same way
     C 4 A and B averaged in the logarithm               5 the same, but never more than sqrt 3 times the lower one
     6 A and B averaged, but the larger alone where one is over 30 times the other: ten-ending-2 calls boards hopeless that have the outer two columns open under an overhang, and they aren't
   tenrival hunts OLD.bin NEW.bin RIVAL STRENGTH FIRST GAMES     games led by one's own favourite landings, no search, dealt by luck of that strength on its own claims, 0: even
     game,chance x 12.25 when 8 or fewer are to come with one Tetris to make,pieces placed when it was lost (0: it wasn't)
   tenrival wrecks OLD.bin NEW.bin FIRST BOARDS TRIES            boards of 3 to 25 pieces, half of them mirrored: kind 0 careless (three landings in ten are any that keeps the ten possible), kind 1 to 3 led by A's, B's or C's (4) favourites alone
     KIND=0: only that kind, the other numbers are passed over
     kind,to come,the claims x 12.25 of all six,then for TRIES games each led on by A's and by B's favourites: the mean chance x 12.25 and its error, and the rows as hex
   tenrival jumps OLD.bin NEW.bin FIRST GAMES                    does a claim fall when a player changes sides? Hunts at +12, 45 pieces, game % 3 led by 0, 4 or 3; game / 3 % 3: plain, changes sides after 10 to 25 pieces, careless (one landing in ten is any with a tenth of the best claim)
     game,player,kind,to come,the claims x 12.25 of 0, 2, 3 and 4 for every board after a landing
     KIND=2: only the careless hunts. ROWS=1: the rows as hex last
   tenrival wild OLD.bin NEW.bin EVERY JUDGES.bin,... PREFIX...  hopeless boards called likely: over every landing on one in EVERY boards, 12 or more to come, where 0, 2, 3 or 4 says 1% or more and ten times what the judges (other networks, both ways, the larger) all say
     prefix,board,to come,piece,the claims x 12.25 of 0, 2, 3 and 4,the judges' largest,the rows as hex. Last: landings looked at
     WILD=.003,3: from that claim on, and that many times the judges, in place of .01 and 10
   tenrival tries OLD.bin NEW.bin TRIES < LINES                  a line of `wild` comes back with the mean chance x 12.25 and its error over TRIES games each led by A's and by B's favourites
   tenrival says OLD.bin NEW.bin RIVAL PREFIX OUT                as src/tenboth.c's five numbers a board
   tenrival quarrels OLD.bin NEW.bin FIRST GAMES SHARE OUT       hunts with even pieces led by B (even numbers) and A (odd), no search. Where A's and B's favourites differ within the first 45 pieces, and not only as mirror images,
     it's kept with chance 1 in SHARE, whatever the claims. OUT: boards for src/tentime.c's FROM, two a quarrel: pos its number (the last six digits of the game x 100 + piece), landing 0 A's and 1 B's, each turned so that the lower edge column is on the right
     (level: the way round C claims more for). Standard output: pos,led,to come after it,A's landing as A and as B claim it x 12.25,B's landing the same
   tenrival landings OLD.bin NEW.bin BANK                        every landing of each board in a bank of src/tentime.c's (its piece dealt), with the claims x 12.25 of 0, 2, 3 and 4
   tenrival blocked OLD.bin NEW.bin RIVAL EVERY FROM PREFIX...   landings that close the last open outer column. One in EVERY boards with FROM or more to come and an outer column empty, each piece: the best landing that leaves a cell in both, if RIVAL gives it .4 of its best or more
     prefix,board,to come,piece,its claim x 12.25,the best one's,the rows of each as hex. Last for a prefix: looked,places,prefix
   tenrival holed OLD.bin NEW.bin RIVAL EVERY FROM PREFIX...     landings that make a hole. One in EVERY boards with FROM (13 at least) or more to come and an even piece for each: is RIVAL's best landing one that leaves more holes than there were? Then the best that doesn't, too
     prefix,board,to come,piece,holes before,after,its claim x 12.25,the other's (0: there's none),the rows of each as hex. From 20 to come after the landing the claims are the mean over the next piece's best, as `says` has it. Last for a prefix: looked,places,prefix
     A hole: an empty cell that can't be reached from above the stack through empty cells
   tenrival slips OLD.bin NEW.bin PREFIX OUT SEED               each board of PREFIX with no hole spoiled by one landing: an even piece, and any landing that leaves 1 to 4 cells of hole and keeps the ten possible by height and cells. OUT.claims and OUT.boards. No network is asked
   tenrival opens OLD.bin NEW.bin RIVAL TRIES SEED PREFIX       TRIES games from each board of PREFIX, led by RIVAL's favourites, no search: board,to come,the mean chance x 12.25,games with any. With PREFIX.holes (src/tenholes.c) only boards with a hole that could open. The pieces depend on SEED, the board's number and the game alone, so players can be set side by side
   SHOWN=6,2,3,4: these rivals in `wild`, `landings` and `jumps` in place of 0, 2, 3 and 4
   Build as src/tenboth.c. TEN_TABLE for all but says */
#define INSIDE
#include "tenpick.c"
#undef main
#ifdef INSIDE_EARLY // included by src/tenearly.c
#define main tenrivalMain
#endif
static float ask(int w,const Board*b,int n){
 if(dead(b,n))return 0;if(!w){capped=0;return says(b,n,net,tab);}
 capped=1;Board m;mirror(b,&m);if(w==1)return fmaxf(says(b,n,net+1,tab+1),says(&m,n,net+1,tab+1));if(w==2)return sided(b,&m,n,net+1,tab+1);if(w==3)return sided(b,&m,n,net,tab);
 float x=sided(b,&m,n,net+1,tab+1),y=sided(b,&m,n,net,tab),u=sqrtf(x*y);if(w==6)return fmaxf(x,y)>30*fminf(x,y)?fmaxf(x,y):u;return w==4?u:fminf(u,1.7320508f*fminf(x,y));}
static int pickOf(int w,const Board*a,int m,int n,float*top){int best=-1;*top=0;for(int i=0;i<m;i++){float v;if(dead(a+i,n))continue;if(n<=8&&tenKnown(a+i,n,&v))v*=12.25f;else v=ask(w,a+i,n);if(v>*top)*top=v,best=i;}return best;}
static int holesIn(const Board*b){int e[21],o[21]={0},s=0;e[0]=o[0]=1023;for(int y=0;y<20;y++)e[y+1]=~b->rows[y]&1023;
 for(int more=1;more;){more=0;for(int y=1;y<21;y++){int t=o[y]|(o[y-1]&e[y])|(y<20?o[y+1]&e[y]:0);for(int c=0;c!=t;){c=t;t|=(t<<1|t>>1)&e[y];}if(t!=o[y])o[y]=t,more=1;}}
 for(int y=1;y<21;y++)s+=__builtin_popcount(e[y]&~o[y]);return s;}
static float ahead(int w,const Board*x,int n){double s=0;for(int p=0;p<7;p++){Board a[MAXC];int m=choices(x,p,a);float t=0;for(int i=0;i<m;i++)t=fmaxf(t,ask(w,a+i,n-1));s+=t;}return s/7;}
static double playOn(Board b,int n,int w,uint64_t seed){Pieces r={mix64(seed)};float v,t;while(!tenKnown(&b,n,&v)){Board a[MAXC];int m=choices(&b,nextPiece(&r),a),k=pickOf(w,a,m,--n,&t);if(k<0)return 0;b=a[k];}return 12.25*v;}
static void loadNet(int k,const char*name){FILE*f=fopen(name,"rb");assert(f&&fread(net+k,sizeof*net,1,f)==1&&fgetc(f)==EOF);fclose(f);build(net+k,tab+k);}
int main(int argc,char**argv){
 assert(argc>=5);init(1);loadNet(0,argv[2]);loadNet(1,argv[3]);
 if(!strcmp(argv[1],"says")){
  int w=atoi(argv[4]);char name[500];snprintf(name,500,"%s.claims",argv[5]);FILE*c=fopen(name,"rb");snprintf(name,500,"%s.boards",argv[5]);FILE*f=fopen(name,"rb"),*o=fopen(argv[6],"wb");assert(c&&f&&o);float q[3];uint16_t r[20];
  while(fread(q,4,3,c)==3){assert(fread(r,2,20,f)==20);int n=q[0];float v[5]={0};Board x={0};for(int y=0;y<20;y++)x.rows[y]=r[y];columns(&x);
   if(!dead(&x,n)&&n>=9&&n==q[0]){v[0]=v[1]=ask(w,&x,n);if(n<=20){double s=0;for(int p=0;p<7;p++){Board a[MAXC];int m=choices(&x,p,a);float t=0;for(int i=0;i<m;i++)t=fmaxf(t,ask(w,a+i,n-1));s+=t;}v[2]=v[3]=v[4]=s/7;}}
   fwrite(v,4,5,o);}
  assert(!fclose(o));return 0;}
 static int all[4]={0,2,3,4};if(getenv("SHOWN"))assert(sscanf(getenv("SHOWN"),"%d,%d,%d,%d",all,all+1,all+2,all+3)==4);
 if(!strcmp(argv[1],"wild")){float wild=.01f,times=10;if(getenv("WILD"))assert(sscanf(getenv("WILD"),"%f,%f",&wild,&times)==2);
  static Net judge[6];static Table judged[6];int judges=0,every=atoi(argv[4]);long looked=0;for(char*s=strtok(argv[5],",");s;s=strtok(0,",")){FILE*f=fopen(s,"rb");assert(f&&fread(judge+judges,sizeof*judge,1,f)==1&&fgetc(f)==EOF);fclose(f);build(judge+judges,judged+judges);judges++;}
  for(int p=6;p<argc;p++){char name[500];snprintf(name,500,"%s.claims",argv[p]);FILE*c=fopen(name,"rb");snprintf(name,500,"%s.boards",argv[p]);FILE*f=fopen(name,"rb");assert(c&&f);float q[3];uint16_t r[20];
   for(long at=0;fread(q,4,3,c)==3&&fread(r,2,20,f)==20;at++){int n=q[0];if(at%every||n<12||n!=q[0])continue;Board x={0},m;for(int y=0;y<20;y++)x.rows[y]=r[y];columns(&x);if(dead(&x,n))continue;
    for(int k=0;k<7;k++){Board a[MAXC];int z=choices(&x,k,a);for(int i=0;i<z;i++)if(!dead(a+i,n-1)){looked++;float u[4],most=0,top=0;for(int j=0;j<4;j++)top=fmaxf(top,u[j]=ask(all[j],a+i,n-1));if(top<wild)continue;
     capped=0;mirror(a+i,&m);for(int j=0;j<judges;j++)most=fmaxf(most,fmaxf(says(a+i,n-1,judge+j,judged+j),says(&m,n-1,judge+j,judged+j)));if(top<times*most)continue;
     printf("%s,%ld,%d,%d",argv[p],at,n-1,k);for(int j=0;j<4;j++)printf(",%.3g",u[j]);printf(",%.3g,",most);for(int y=0;y<20;y++)printf("%03x",a[i].rows[y]);puts("");}}}
   fclose(c);fclose(f);}
  printf("looked,%ld\n",looked);return 0;}
 if(!strcmp(argv[1],"slips")){char name[500];FILE*g[4];const char*end[2]={"claims","boards"};for(int i=0;i<4;i++){snprintf(name,500,"%s.%s",argv[4+i/2],end[i&1]);assert((g[i]=fopen(name,i<2?"rb":"wb")));}
  float q[3];uint16_t r[20];Pieces d={mix64(atoll(argv[6])+0x511bull)};long in=0,out=0;
  while(fread(q,4,3,g[0])==3&&fread(r,2,20,g[1])==20){int n=q[0];Board x={0},a[MAXC];for(int y=0;y<20;y++)x.rows[y]=r[y];columns(&x);in++;if(dead(&x,n)||holesIn(&x))continue;int z=choices(&x,nextPiece(&d),a),to=-1,seen=0;
   for(int i=0;i<z;i++){int h=dead(a+i,n-1)?0:holesIn(a+i);if(h>0&&h<5&&uniform(&d)*++seen<1)to=i;}if(to<0)continue;
   float w[3]={n-1,0,-1};uint16_t s[20];for(int y=0;y<20;y++)s[y]=a[to].rows[y];assert(fwrite(w,4,3,g[2])==3&&fwrite(s,2,20,g[3])==20);out++;}
  fclose(g[2]);fclose(g[3]);printf("%ld of %ld boards spoiled\n",out,in);return 0;}
 if(!strcmp(argv[1],"holed")){int w=atoi(argv[4]),every=atoi(argv[5]),from=atoi(argv[6]);assert(from>=13);
  for(int p=7;p<argc;p++){char name[500];snprintf(name,500,"%s.claims",argv[p]);FILE*c=fopen(name,"rb");snprintf(name,500,"%s.boards",argv[p]);FILE*f=fopen(name,"rb");assert(c&&f);float q[3];uint16_t r[20];long places=0,seen=0;
   for(long at=0;fread(q,4,3,c)==3&&fread(r,2,20,f)==20;at++){int n=q[0];if(n<from||n!=q[0]||seen++%every)continue;Board x={0};for(int y=0;y<20;y++)x.rows[y]=r[y];columns(&x);if(dead(&x,n))continue;
    int k=mix64(at*31+n+0x401e5ull)%7,before=holesIn(&x),i=-1,j=-1;Board a[MAXC];int z=choices(&x,k,a);float u[MAXC];for(int l=0;l<z;l++){u[l]=0;if(dead(a+l,n-1))continue;u[l]=n-1<=20?ahead(w,a+l,n-1):ask(w,a+l,n-1);if(u[l]>0&&(j<0||u[l]>u[j]))j=l;if(u[l]>0&&holesIn(a+l)<=before&&(i<0||u[l]>u[i]))i=l;}
    if(j<0)continue;places++;if(i==j)continue;
     printf("%s,%ld,%d,%d,%d,%d,%.5g,%.5g,",argv[p],at,n-1,k,before,holesIn(a+j),u[j],i<0?0:u[i]);for(int y=0;y<20;y++)printf("%03x",a[j].rows[y]);putchar(',');if(i>=0)for(int y=0;y<20;y++)printf("%03x",a[i].rows[y]);puts("");}
   fclose(c);fclose(f);printf("looked,%ld,%s\n",places,argv[p]);}
  return 0;}
 if(!strcmp(argv[1],"blocked")){int w=atoi(argv[4]),every=atoi(argv[5]),from=atoi(argv[6]);
  for(int p=7;p<argc;p++){char name[500];snprintf(name,500,"%s.claims",argv[p]);FILE*c=fopen(name,"rb");snprintf(name,500,"%s.boards",argv[p]);FILE*f=fopen(name,"rb");assert(c&&f);float q[3];uint16_t r[20];long places=0,seen=0;
   for(long at=0;fread(q,4,3,c)==3&&fread(r,2,20,f)==20;at++){int n=q[0];if(n<from||n!=q[0]||seen++%every)continue;Board x={0};for(int y=0;y<20;y++)x.rows[y]=r[y];columns(&x);if(dead(&x,n)||(edge(&x,0)&&edge(&x,9)))continue;
    for(int k=0;k<7;k++){Board a[MAXC];int z=choices(&x,k,a),i=-1,j=-1;float u[MAXC];for(int l=0;l<z;l++){u[l]=ask(w,a+l,n-1);if(u[l]>0&&(j<0||u[l]>u[j]))j=l;if(u[l]>0&&edge(a+l,0)&&edge(a+l,9)&&(i<0||u[l]>u[i]))i=l;}
     if(j<0)continue;places++;if(i<0||u[i]<.4f*u[j])continue;
     printf("%s,%ld,%d,%d,%.5g,%.5g,",argv[p],at,n-1,k,u[i],u[j]);for(int y=0;y<20;y++)printf("%03x",a[i].rows[y]);putchar(',');for(int y=0;y<20;y++)printf("%03x",a[j].rows[y]);puts("");}}
   fclose(c);fclose(f);printf("looked,%ld,%s\n",places,argv[p]);}
  return 0;}
 tenSetup();tenDepth=8;
 if(!strcmp(argv[1],"landings")){
  struct{int h,p;float v,take;Board b;}t;FILE*f=fopen(argv[4],"rb");assert(f);puts("board,landing,first,second,third,fourth");
  for(int k=0;fread(&t,sizeof t,1,f)==1;k++){Board a[MAXC];int m=choices(&t.b,t.p,a);for(int i=0;i<m;i++){printf("%d,%d",k,i);for(int j=0;j<4;j++){float v=0;if(!dead(a+i,t.h-1)&&!(t.h-1<=8&&tenKnown(a+i,t.h-1,&v)&&(v*=12.25f,1)))v=ask(all[j],a+i,t.h-1);printf(",%.5g",v);}puts("");}}
  return 0;}
 if(!strcmp(argv[1],"opens")){int w=atoi(argv[4]),tries=atoi(argv[5]);uint64_t seed=atoll(argv[6]);char name[500];snprintf(name,500,"%s.claims",argv[7]);FILE*c=fopen(name,"rb");snprintf(name,500,"%s.boards",argv[7]);FILE*f=fopen(name,"rb");snprintf(name,500,"%s.holes",argv[7]);FILE*h=fopen(name,"rb");assert(c&&f);
  float q[3];uint16_t r[20];uint8_t v[4]={0,0,0,1};puts("board,to_come,chance,hits");for(long at=0;fread(q,4,3,c)==3&&fread(r,2,20,f)==20;at++){if(h)assert(fread(v,1,4,h)==4);if(v[3]!=1)continue;Board b={0};for(int y=0;y<20;y++)b.rows[y]=r[y];columns(&b);
   double s=0;int hits=0;for(int i=0;i<tries;i++){double x=playOn(b,q[0],w,seed+at*1000+i);s+=x;hits+=x>0;}printf("%ld,%d,%.6g,%d\n",at,(int)q[0],s/tries,hits);}
  return 0;}
 if(!strcmp(argv[1],"tries")){
  int tries=atoi(argv[4]);char line[900];for(uint64_t at=1;fgets(line,900,stdin);at++){line[strcspn(line,"\n")]=0;int n;char*rows=strrchr(line,',');if(!rows||sscanf(line,"%*[^,],%*d,%d",&n)!=1)continue;Board b={0};for(int y=0;y<20;y++){unsigned v;assert(sscanf(rows+1+3*y,"%3x",&v)==1);b.rows[y]=v;}columns(&b);
   printf("%s",line);for(int w=2;w<4;w++){double s=0,q=0;for(int i=0;i<tries;i++){double x=playOn(b,n,w,at*100000+i);s+=x;q+=x*x;}s/=tries;printf(",%.5g,%.3g",s,sqrt((q/tries-s*s)/tries));}puts("");fflush(stdout);}
  return 0;}
 if(!strcmp(argv[1],"jumps")){
  static const int by[3]={0,4,3};static const double strength[3]={.70464,.7147,.70464};
  int rows=!!getenv("ROWS"),only=getenv("KIND")?atoi(getenv("KIND")):-1;
  for(int g=atoi(argv[4]),e=g+atoi(argv[5]);g<e;g++){
   int w=by[g%3],kind=g/3%3;if(only>=0&&kind!=only)continue;Pieces r={mix64(g+0x7e4ull)};Board b={0};int turn=kind==1?10+(int)(16*uniform(&r)):1000;uniform(&r);
   for(int h=100;h>55;h--){static Board a[7][MAXC];int m[7],best[7];float top[7];double c[7],t=0,sum=0;
    if(100-h==turn){Board z;mirror(&b,&z);b=z;}
    for(int q=0;q<7;q++)m[q]=choices(&b,q,a[q]),best[q]=pickOf(w,a[q],m[q],h-1,top+q),t=fmax(t,top[q]);
    for(int q=0;q<7;q++)sum+=c[q]=t>0?pow(fmax(top[q]/t,.001),strength[g%3]):1;double x=uniform(&r)*sum;int p;for(p=0;p<6&&(x-=c[p])>=0;p++);
    if(best[p]<0)break;int k=best[p];
    if(kind==2&&uniform(&r)<.1){static float u[MAXC];int n=0;for(int i=0;i<m[p];i++)n+=(u[i]=ask(w,a[p]+i,h-1))>=.1f*top[p];int j=(int)(uniform(&r)*n);for(int i=0;i<m[p];i++)if(u[i]>=.1f*top[p]&&!j--){k=i;break;}}
    b=a[p][k];printf("%d,%d,%d,%d",g,w,kind,h-1);for(int j=0;j<4;j++)printf(",%.4g",ask(all[j],&b,h-1));if(rows){putchar(',');for(int y=0;y<20;y++)printf("%03x",b.rows[y]);}puts("");}}
  return 0;}
 if(!strcmp(argv[1],"hunts")){
  int w=atoi(argv[4]);double push=atof(argv[5]);puts("game,chance,fell");
  for(int g=atoi(argv[6]),e=g+atoi(argv[7]);g<e;g++){Pieces r={mix64(g+0x7e4ull)};Board b={0};double got=0;int fell=0;
   for(int h=100;h>0;h--){static Board a[7][MAXC];int best[7],p=nextPiece(&r);float top[7]={0};double c[7],t=0,sum=0;
    for(int q=0;q<7;q++)if(push||q==p){int m=choices(&b,q,a[q]);best[q]=pickOf(w,a[q],m,h-1,top+q);t=fmax(t,top[q]);}
    if(push){for(int q=0;q<7;q++)sum+=c[q]=t>0?pow(fmax(top[q]/t,.001),push):1;double x=uniform(&r)*sum;for(p=0;p<6&&(x-=c[p])>=0;p++);}
    if(best[p]<0){fell=101-h;break;}b=a[p][best[p]];float v;if(tenKnown(&b,h-1,&v)){got=12.25*v;if(!v)fell=101-h;break;}}
   printf("%d,%.6g,%d\n",g,got,fell);}
  return 0;}
 if(!strcmp(argv[1],"quarrels")){
  int oneIn=atoi(argv[6]);FILE*o=fopen(argv[7],"wb");assert(o&&argc==8);puts("pos,led,left,a_by_a,a_by_b,b_by_a,b_by_b");long moves=0,differ=0;
  for(int g=atoi(argv[4]),e=g+atoi(argv[5]);g<e;g++){Pieces r={mix64(g+0x7e4ull)};Board b={0};
   for(int i=1;i<=45;i++){int h=100-i;Board a[MAXC],m;int c=choices(&b,nextPiece(&r),a);float t;int x=pickOf(2,a,c,h,&t),y=pickOf(3,a,c,h,&t);if(x<0||y<0)break;moves++;mirror(a+y,&m);
    if(memcmp(a[x].rows,a[y].rows,sizeof b.rows)&&memcmp(a[x].rows,m.rows,sizeof b.rows)){differ++;if(mix64(g*100ull+i+0x9a44e1)%oneIn==0){
     printf("%d,%c,%d,%.4g,%.4g,%.4g,%.4g\n",g%1000000*100+i,g&1?'a':'b',h,ask(2,a+x,h),ask(3,a+x,h),ask(2,a+y,h),ask(3,a+y,h));
     for(int w=0;w<2;w++){struct{int32_t pos,landing,n;Board b;}s;s.pos=g%1000000*100+i;s.landing=w;s.n=h;s.b=a[w?y:x];int d=edge(&s.b,0)-edge(&s.b,9);mirror(&s.b,&m);capped=1;
      if(d<0||(!d&&says(&m,h,net,tab)*says(&m,h,net+1,tab+1)>says(&s.b,h,net,tab)*says(&s.b,h,net+1,tab+1)))s.b=m;assert(fwrite(&s,sizeof s,1,o)==1);}}}
    b=a[g&1?x:y];}}
  fprintf(stderr,"%ld moves, %ld with another favourite\n",moves,differ);assert(!fclose(o));return 0;}
 assert(!strcmp(argv[1],"wrecks"));int tries=atoi(argv[6]),only=getenv("KIND")?atoi(getenv("KIND")):-1;
 for(int g=atoi(argv[4]),e=g+atoi(argv[5]);g<e;g++){
  if(only>=0&&g%4!=only)continue;
  Pieces r={mix64(g+0x7e4ull)};Board b={0};int kind=g%4,many=3+(int)(23*uniform(&r)),h=100,lost=0,led=kind?1+kind:2+(g/4&1);
  for(int i=0;i<many&&!lost;i++){Board a[MAXC];int m=choices(&b,nextPiece(&r),a);float t;h--;int k=pickOf(led,a,m,h,&t);
   if(!kind&&uniform(&r)<.3){int n=0;for(int j=0;j<m;j++)n+=!dead(a+j,h);int z=(int)(uniform(&r)*n);for(int j=0;j<m;j++)if(!dead(a+j,h)&&!z--){k=j;break;}}
   if(k<0)lost=1;else b=a[k];}
  if(lost)continue;if(g/8&1){Board m;mirror(&b,&m);b=m;}
  printf("%d,%d",kind,h);for(int w=0;w<6;w++)printf(",%.4g",ask(w,&b,h));
  for(int w=2;w<4;w++){double s=0,q=0;for(int i=0;i<tries;i++){double x=playOn(b,h,w,g*1000ull+i);s+=x;q+=x*x;}s/=tries;printf(",%.5g,%.3g",s,sqrt((q/tries-s*s)/tries));}
  putchar(',');for(int y=0;y<20;y++)printf("%03x",b.rows[y]);puts("");}
}
