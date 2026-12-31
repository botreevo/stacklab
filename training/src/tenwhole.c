/* The boards of stored games, to teach what the whole games made of them (PLAN.md, "Learn from what the best player made of its boards"). Built as src/tentime.c.
     tenwhole MODEL FILE... > OUT     FILE.csv and FILE.trace are src/tentime.c's, by MODEL. The replay is src/tenkinds.c's.
   A record of 64 bytes for each board with 13 to 99 to come and a chance over a millionth: game, pieces to come (int32), what MODEL says, the exact chance at the end, the luck after it (float, plain chances), 20 rows, 4 spare bytes. */
#define main tentimeMain
#include "tentime.c"
#undef main
typedef struct{int32_t game,left;float said,end,luck;uint16_t rows[20];float spare;}Told;_Static_assert(sizeof(Told)==64,"");
int main(int argc,char**argv){
 char*f[3]={0,0,argv[1]};setup(3,f);tenSetup();int all=0,lost=0;
 for(int i=2;i<argc;i++){char name[600],line[400];sprintf(name,"%s.csv",argv[i]);FILE*c=fopen(name,"r");sprintf(name,"%s.trace",argv[i]);FILE*t=fopen(name,"rb");assert(c&&t&&fgets(line,400,c));
  while(fgets(line,400,c)){int g,left,made;double chance;assert(sscanf(line,"%d,%d,%d,%lf",&g,&left,&made,&chance)==4);float x[101][4],after[102];int n=0;while(fread(x[n],16,1,t)==1&&x[n][0]>0)n++;assert(n<101);Pieces r={mix64(g+0x7e4ull)};Board b;memset(&b,0,sizeof b);all++;
   after[n]=0;for(int k=n-1;k>=0;k--)after[k]=after[k+1]+x[k][2];
   for(int k=0;k+1<n;k++){int h=x[k][0],p=nextPiece(&r);static Board a[MAXC];int m=choices(&b,p,a),at=-1,same=0;float near=9;if(h<14)break;
    for(int j=0;j<m;j++){float v=value(a[j],h-1)/TENPAY,d=fabsf(v-x[k+1][1])/(x[k+1][1]+1e-30f);if(d<near)near=d,at=j,same=1;else if(d==near)same++;}
    if(at<0||near>2e-5f||same>1){lost+=x[k+1][1]>1e-6f;break;}b=a[at];if(x[k+1][1]<1e-6f)continue;
    Told w={g,h-1,x[k+1][1],chance,after[k+1],{0},0};for(int y=0;y<20;y++)w.rows[y]=b.rows[y];fwrite(&w,sizeof w,1,stdout);}}
  fclose(c);fclose(t);}
 fprintf(stderr,"%d games, %d lost their way\n",all,lost);}
