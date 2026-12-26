/* Which games pass through a board with a roofed hole beside the well? (PLAN.md, "the slide under a roof".) Built as src/tentime.c for the network's family.
     tenroofs MODEL FILE...     FILE.csv and FILE.trace are tentime's. No search is needed: of a move's landings the one played is that whose value is the next one in the trace.
   A line a game: game,chance,luck,followed (0 if the replay lost its way before the end, which only games given up do),roofs (boards with one),first (pieces to come after the landing that made the first, 0 if none),then (the network's chance there).
   SPOTS=file: boards for src/tentime.c's FROM, as src/tenspots.c writes them: landing 1 is the first roofed board of a game, landing 0 one board without a gap picked by lot from each game. Those with over 11 to come only. FILE.csv beside it: the same order, with the network's chance.
   BEFORE=file, with SPOTS: the board just before each first roofed one, landing 2, for src/tenpruned.c.
   ANY=file: one board from each game picked by lot, whatever its shape, landing 3, with over 11 to come.
   WIDE=1 counts another shape instead: any row where the edge column and the one beside it are both empty and that one is filled somewhere higher, on the edge whose column is empty from top to bottom.
   The shape, fixed before any count: two rows or more are full but for the edge column and the one beside it, and that one is filled somewhere above them all. Either edge. */
#define ONLYVAL 1
#include "eval.c"
typedef struct{int32_t pos,landing,n;Board b;}Spot;
static int gaps(const Board*b,int*roof){int most=0;*roof=0;for(int e=0;e<2;e++){int k=0,top=-1;for(int y=0;y<20;y++)if(b->rows[y]==(e?0x0FF:0x3FC)){if(top<0)top=y;k++;}
 if(k>most)most=k;if(k>1)for(int y=0;y<top;y++)if(b->rows[y]&(e?0x100:2))*roof=1;}return most;}
static int hollow(const Board*b){for(int e=0;e<2;e++){int in=e?0x100:2,out=e?0x200:1,well=1,over=0,hole=0;for(int y=0;y<20;y++){well&=!(b->rows[y]&out);if(b->rows[y]&in)over=1;else if(over)hole=1;}if(well&&hole)return 1;}return 0;}
int main(int argc,char**argv){
 char*f[3]={0,0,argv[1]};setup(3,f);tenSetup();FILE*o=getenv("SPOTS")?fopen(getenv("SPOTS"),"wb"):0,*pre=getenv("BEFORE")?fopen(getenv("BEFORE"),"wb"):0,*any=getenv("ANY")?fopen(getenv("ANY"),"wb"):0,*say=0;if(o){char s[600];sprintf(s,"%s.csv",getenv("SPOTS"));say=fopen(s,"w");assert(say);fprintf(say,"game,landing,left,chance\n");}puts("game,chance,luck,followed,roofs,first,then");
 for(int i=2;i<argc;i++){
  char name[600],line[400];sprintf(name,"%s.csv",argv[i]);FILE*c=fopen(name,"r");sprintf(name,"%s.trace",argv[i]);FILE*t=fopen(name,"rb");assert(c&&t&&fgets(line,400,c));
  while(fgets(line,400,c)){
   int g,left,made;double chance,luck;assert(sscanf(line,"%d,%d,%d,%lf,%lf",&g,&left,&made,&chance,&luck)==5);float x[101][4];int n=0;while(fread(x[n],16,1,t)==1&&x[n][0]>0)n++;assert(n<101);
   Pieces r={mix64(g+0x7e4ull)};Board b={0};float worth=0;int ok=1,roofs=0,first=0,kept=0;float then=0;static Spot plain,s,one;int seen=0;
   for(int k=0;k+1<n;k++){ // the board after move k is that before move k+1
    int h=x[k][0],p=nextPiece(&r);static Board a[MAXC];int m=choices(&b,p,a),at=-1,same=0;float near=9;
    for(int j=0;j<m;j++){float v=value(a[j],h-1)/TENPAY,d=fabsf(v-x[k+1][1])/(x[k+1][1]+1e-30f);if(d<near)near=d,at=j,same=1;else if(d==near)same++;}
    if(at<0||near>2e-5f||same>1){ok=0;break;}
    Board was=b;b=a[at];int roof,gap=gaps(&b,&roof);if(getenv("WIDE"))roof=hollow(&b);if(roof&&!roofs++){first=h-1;then=x[k+1][1];if(o&&h>12){if(pre){s=(Spot){g,2,h,was};assert(fwrite(&s,sizeof s,1,pre)==1);}s=(Spot){g,1,h-1,b};assert(fwrite(&s,sizeof s,1,o)==1);fprintf(say,"%d,1,%d,%.6g\n",g,h-1,then);}}
    if(h>12&&x[k+1][1]>1e-6f&&mix64(g*991ull+h)%++seen==0)one=(Spot){g,3,h-1,b};
    if(!gap&&h>12&&mix64(g*977ull+h)%++kept==0)plain=(Spot){g,0,h-1,b},worth=x[k+1][1];
   }
   if(any&&seen)assert(fwrite(&one,sizeof one,1,any)==1);
   if(o&&kept){assert(fwrite(&plain,sizeof plain,1,o)==1);fprintf(say,"%d,0,%d,%.6g\n",g,plain.n,worth);}
   printf("%d,%.7g,%.7g,%d,%d,%d,%.6g\n",g,chance,luck,ok,roofs,first,then);
  }
  fclose(c);fclose(t);
 }
 assert(!any||!fclose(any));assert(!pre||!fclose(pre));assert(!o||(!fclose(o)&&!fclose(say)));
}
