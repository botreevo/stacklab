/* The app's network against a new one that's asked both ways round, choosing landings the app's simple way: the landing after which the network's claim is largest, without a search.
     tenpick play OLD.bin NEW.bin FIRST GAMES         a line a deal: the exact chance of a perfect ten x 12.25 each player has when 8 or fewer are to come with one Tetris to make (0: lost before). Both get the same even pieces
     tenpick marks OLD.bin NEW.bin CURVES PREFIX      on the boards of PREFIX.claims and .boards with 9 or more to come after the next piece, for each of the seven pieces, a line for each number of pieces to come:
       left,cases,other best landing,landings alive,marked differently,and over those the other network picks: old's pick marked by new,new's pick marked by old
       A mark: the shown chance is under .75 of the best landing's, as the app warns of mistakes. CURVES: 330 numbers, FAR for the old network and then the new, 15 numbers of pieces to come by 11 of ln chance
   Nets on the 340 clock. The new one has tenboth's cap, each way round. Build as src/tenboth.c */
#define main tenbothMain
#include "tenboth.c"
#undef main
static Net net[2];static Table tab[2];static double far[2][15][11];
static float claim(int k,const Board*b,int n){if(dead(b,n))return 0;capped=k;float v=says(b,n,net+k,tab+k);if(k){Board m;mirror(b,&m);v=fmaxf(v,says(&m,n,net+k,tab+k));}return v;}
static double curve(int k,double x,int n){
 static const double L[]={3,4,5,6,7,8,9,10,12,17,25,38,55,75,100},S[]={-15.5,-13,-11,-9,-7.5,-6.5,-5.5,-4.5,-3.5,-2.5,-1};if(x<=0)return 0;
 double l=n,s=fmin(-1,fmax(-15.5,log(x)));int i=0,j=0;while(i<13&&l>=L[i+1])i++;while(j<9&&s>=S[j+1])j++;double a=(l-L[i])/(L[i+1]-L[i]),b=(s-S[j])/(S[j+1]-S[j]);
 #define AT(i) (far[k][i][j]+b*(far[k][i][j+1]-far[k][i][j]))
 return fmin(.999,x*exp(AT(i)+a*(AT(i+1)-AT(i))));}
static int makes(const Board*b,int n){int c=4*n;for(int y=0;y<20;y++)c+=__builtin_popcount(b->rows[y]);return c/40;}
int main(int argc,char**argv){
 assert(argc>=6);init(1);for(int k=0;k<2;k++){FILE*f=fopen(argv[2+k],"rb");assert(f&&fread(net+k,sizeof*net,1,f)==1&&fgetc(f)==EOF);fclose(f);build(net+k,tab+k);}
 if(!strcmp(argv[1],"play")){
  tenSetup();tenDepth=8;puts("game,old,new");for(int g=atoi(argv[4]),e=g+atoi(argv[5]);g<e;g++){double got[2];
   for(int k=0;k<2;k++){Pieces r={mix64(g+0x7e4ull)};Board b={0};got[k]=0;
    for(int h=100;h>0;h--){Board a[MAXC];int m=choices(&b,nextPiece(&r),a),best=-1;float top=0;
     for(int i=0;i<m;i++){float v;if(dead(a+i,h-1))continue;if(tenKnown(a+i,h-1,&v))v*=12.25f;else v=claim(k,a+i,h-1);if(v>top)top=v,best=i;}
     if(best<0)break;b=a[best];float v;if(tenKnown(&b,h-1,&v)){got[k]=12.25*v;break;}}}
   printf("%d,%.7g,%.7g\n",g,got[0],got[1]);}
  return 0;}
 FILE*f=fopen(argv[4],"r");assert(f);for(int i=0;i<330;i++)assert(fscanf(f,"%lf",&far[i/165][i/11%15][i%11])==1);fclose(f);
 char name[500];snprintf(name,500,"%s.claims",argv[5]);FILE*c=fopen(name,"rb");snprintf(name,500,"%s.boards",argv[5]);FILE*o=fopen(name,"rb");assert(c&&o);
 float q[3];uint16_t r[20];static double t[101][6];
 while(fread(q,4,3,c)==3){assert(fread(r,2,20,o)==20);int n=q[0];if(n<10||q[0]!=n)continue;Board x={0};for(int y=0;y<20;y++)x.rows[y]=r[y];columns(&x);if(dead(&x,n))continue;x.tetrises=10-makes(&x,n);
  for(int p=0;p<7;p++){Board a[MAXC];int m=choices(&x,p,a),pick[2]={-1,-1};double v[2][MAXC],top[2]={0};
   for(int k=0;k<2;k++)for(int i=0;i<m;i++){double w=claim(k,a+i,n-1);v[k][i]=makes(a+i,n-1)==1&&n-1<=10?w:curve(k,w,n-1);if(v[k][i]>top[k])top[k]=v[k][i],pick[k]=i;}
   if(pick[0]<0||pick[1]<0)continue;double*z=t[n-1];z[0]++;z[1]+=pick[0]!=pick[1];z[4]+=v[1][pick[0]]<.75*top[1];z[5]+=v[0][pick[1]]<.75*top[0];
   for(int i=0;i<m;i++)if(!dead(a+i,n-1))z[2]++,z[3]+=(v[0][i]<.75*top[0])!=(v[1][i]<.75*top[1]);}}
 for(int n=0;n<=100;n++)if(t[n][0])printf("%d,%.0f,%.0f,%.0f,%.0f,%.0f,%.0f\n",n,t[n][0],t[n][1],t[n][2],t[n][3],t[n][4],t[n][5]);
}
