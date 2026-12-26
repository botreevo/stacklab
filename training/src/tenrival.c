/* Rivals for the chances the app goes by, all with the cap: which one is fooled least by wrecked boards? PLAN.md, "Which way round to ask".
     0 today: the first network one way round, no cap    1 the second network, both ways, the larger    A 2 the second, the way its lower edge says    B 3 the first, the same way
     C 4 A and B averaged in the logarithm               5 the same, but never more than sqrt 3 times the lower one
   tenrival hunts OLD.bin NEW.bin RIVAL STRENGTH FIRST GAMES     games led by one's own favourite landings, no search, dealt by luck of that strength on its own claims, 0: even
     game,chance x 12.25 when 8 or fewer are to come with one Tetris to make,pieces placed when it was lost (0: it wasn't)
   tenrival wrecks OLD.bin NEW.bin FIRST BOARDS TRIES            boards of 3 to 25 pieces, half of them mirrored: kind 0 careless (three landings in ten are any that keeps the ten possible), kind 1 to 3 led by A's, B's or C's (4) favourites alone
     kind,to come,the claims x 12.25 of all six,then for TRIES games each led on by A's and by B's favourites: the mean chance x 12.25 and its error, and the rows as hex
   tenrival says OLD.bin NEW.bin RIVAL PREFIX OUT                as src/tenboth.c's five numbers a board
   Build as src/tenboth.c. TEN_TABLE for the first two */
#define INSIDE
#include "tenpick.c"
#undef main
static float ask(int w,const Board*b,int n){
 if(dead(b,n))return 0;if(!w){capped=0;return says(b,n,net,tab);}
 capped=1;Board m;mirror(b,&m);if(w==1)return fmaxf(says(b,n,net+1,tab+1),says(&m,n,net+1,tab+1));if(w==2)return sided(b,&m,n,net+1,tab+1);if(w==3)return sided(b,&m,n,net,tab);
 float x=sided(b,&m,n,net+1,tab+1),y=sided(b,&m,n,net,tab),u=sqrtf(x*y);return w==4?u:fminf(u,1.7320508f*fminf(x,y));}
static int pickOf(int w,const Board*a,int m,int n,float*top){int best=-1;*top=0;for(int i=0;i<m;i++){float v;if(dead(a+i,n))continue;if(n<=8&&tenKnown(a+i,n,&v))v*=12.25f;else v=ask(w,a+i,n);if(v>*top)*top=v,best=i;}return best;}
static double playOn(Board b,int n,int w,uint64_t seed){Pieces r={mix64(seed)};float v,t;while(!tenKnown(&b,n,&v)){Board a[MAXC];int m=choices(&b,nextPiece(&r),a),k=pickOf(w,a,m,--n,&t);if(k<0)return 0;b=a[k];}return 12.25*v;}
static void loadNet(int k,const char*name){FILE*f=fopen(name,"rb");assert(f&&fread(net+k,sizeof*net,1,f)==1&&fgetc(f)==EOF);fclose(f);build(net+k,tab+k);}
int main(int argc,char**argv){
 assert(argc>=7);init(1);loadNet(0,argv[2]);loadNet(1,argv[3]);
 if(!strcmp(argv[1],"says")){
  int w=atoi(argv[4]);char name[500];snprintf(name,500,"%s.claims",argv[5]);FILE*c=fopen(name,"rb");snprintf(name,500,"%s.boards",argv[5]);FILE*f=fopen(name,"rb"),*o=fopen(argv[6],"wb");assert(c&&f&&o);float q[3];uint16_t r[20];
  while(fread(q,4,3,c)==3){assert(fread(r,2,20,f)==20);int n=q[0];float v[5]={0};Board x={0};for(int y=0;y<20;y++)x.rows[y]=r[y];columns(&x);
   if(!dead(&x,n)&&n>=9&&n==q[0]){v[0]=v[1]=ask(w,&x,n);if(n<=20){double s=0;for(int p=0;p<7;p++){Board a[MAXC];int m=choices(&x,p,a);float t=0;for(int i=0;i<m;i++)t=fmaxf(t,ask(w,a+i,n-1));s+=t;}v[2]=v[3]=v[4]=s/7;}}
   fwrite(v,4,5,o);}
  assert(!fclose(o));return 0;}
 tenSetup();tenDepth=8;
 if(!strcmp(argv[1],"hunts")){
  int w=atoi(argv[4]);double push=atof(argv[5]);puts("game,chance,fell");
  for(int g=atoi(argv[6]),e=g+atoi(argv[7]);g<e;g++){Pieces r={mix64(g+0x7e4ull)};Board b={0};double got=0;int fell=0;
   for(int h=100;h>0;h--){static Board a[7][MAXC];int best[7],p=nextPiece(&r);float top[7]={0};double c[7],t=0,sum=0;
    for(int q=0;q<7;q++)if(push||q==p){int m=choices(&b,q,a[q]);best[q]=pickOf(w,a[q],m,h-1,top+q);t=fmax(t,top[q]);}
    if(push){for(int q=0;q<7;q++)sum+=c[q]=t>0?pow(fmax(top[q]/t,.001),push):1;double x=uniform(&r)*sum;for(p=0;p<6&&(x-=c[p])>=0;p++);}
    if(best[p]<0){fell=101-h;break;}b=a[p][best[p]];float v;if(tenKnown(&b,h-1,&v)){got=12.25*v;if(!v)fell=101-h;break;}}
   printf("%d,%.6g,%d\n",g,got,fell);}
  return 0;}
 assert(!strcmp(argv[1],"wrecks"));int tries=atoi(argv[6]);
 for(int g=atoi(argv[4]),e=g+atoi(argv[5]);g<e;g++){
  Pieces r={mix64(g+0x7e4ull)};Board b={0};int kind=g%4,many=3+(int)(23*uniform(&r)),h=100,lost=0,led=kind?1+kind:2+(g/4&1);
  for(int i=0;i<many&&!lost;i++){Board a[MAXC];int m=choices(&b,nextPiece(&r),a);float t;h--;int k=pickOf(led,a,m,h,&t);
   if(!kind&&uniform(&r)<.3){int n=0;for(int j=0;j<m;j++)n+=!dead(a+j,h);int z=(int)(uniform(&r)*n);for(int j=0;j<m;j++)if(!dead(a+j,h)&&!z--){k=j;break;}}
   if(k<0)lost=1;else b=a[k];}
  if(lost)continue;if(g/8&1){Board m;mirror(&b,&m);b=m;}
  printf("%d,%d",kind,h);for(int w=0;w<6;w++)printf(",%.4g",ask(w,&b,h));
  for(int w=2;w<4;w++){double s=0,q=0;for(int i=0;i<tries;i++){double x=playOn(b,h,w,g*1000ull+i);s+=x;q+=x*x;}s/=tries;printf(",%.5g,%.3g",s,sqrt((q/tries-s*s)/tries));}
  putchar(',');for(int y=0;y<20;y++)printf("%03x",b.rows[y]);puts("");}
}
