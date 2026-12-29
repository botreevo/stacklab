/* One piece of search in the perfect-ten app before 20 to come: what the pair says of a landing at once, and as the mean over the next piece's best landing. PLAN.md, "Search early in a hunt, on a phone".
   Both numbers are src/tenrival.c's rival 4 (the two networks averaged in the logarithm, by the lower edge), x 12.25, before any curve.
     tenearly ahead A.bin B.bin EVERY FROM OUT PREFIX          one in EVERY of PREFIX.claims' boards with FROM or more to come: 4 float32 each, its number, to come, at once, searched (ONCE=1: 0 for that)
     tenearly landings A.bin B.bin EVERY FROM PREFIX...        places (a board and each piece) where an outer column is empty and some landing that leaves a cell in both has .2 of the best at once: all its landings with .2 or more, or that close and have .05
       place,prefix,board,to come,piece,rank at once (0 the best),closes,at once,searched,rows. Last for a prefix: looked,places,prefix
     tenearly wild A.bin B.bin EVERY JUDGE.bin LEAST PREFIX... every landing on one in EVERY boards with 21 or more to come after it: those with LEAST at once are searched, and kept if either number is .003 or more and 3 times the judge (another network, both ways, the larger)
       prefix,board,to come,piece,at once,searched,judge,rows. Last: looked,landings
     tenearly hunts A.bin B.bin KEEP FIRST GAMES               hunts with even pieces that follow the hints: the best at once, or of the KEEP best at once the best searched (0: no search) while 21 or more are to come after the landing, then every landing searched, as the app does now. 8 or fewer: exact
       game,chance x 12.25,luck (by what the pair says at once of the seven pieces),pieces placed when it was lost,boards asked about with 21 or more to come,moves there,the most in one move,moves searched,the chance searched with 20 to come,the luck from there. TOP=85: no search with more than that to come after the landing
     tenearly picks A.bin B.bin EVERY FROM TO PREFIX...        for the port to be checked by: one in EVERY boards with FROM to TO to come, the piece going round: prefix,board,to come,piece,rows,at once,searched, then the best two landings at once, each at once,searched,rows (0,0,- for none)
   Build as src/tenrival.c. TEN_TABLE for hunts */
#define INSIDE_EARLY
#include "tenrival.c"
#undef main
static long asked;
static float oneOn(const Board*x,int n){double s=0;for(int p=0;p<7;p++){Board a[MAXC];int m=choices(x,p,a);float t=0;for(int i=0;i<m;i++)if(!dead(a+i,n-1)){asked++;t=fmaxf(t,ask(4,a+i,n-1));}s+=t;}return s/7;}
static void hex(const Board*b){for(int y=0;y<20;y++)printf("%03x",b->rows[y]);}
static FILE*claimed,*drawn;static int read1(Board*x,int*n){float q[3];uint16_t r[20];if(fread(q,4,3,claimed)!=3)return 0;assert(fread(r,2,20,drawn)==20);*n=q[0]==(int)q[0]?q[0]:-1;memset(x,0,sizeof*x);for(int y=0;y<20;y++)x->rows[y]=r[y];columns(x);return 1;}
static void from(const char*p){char s[500];snprintf(s,500,"%s.claims",p);claimed=fopen(s,"rb");snprintf(s,500,"%s.boards",p);drawn=fopen(s,"rb");assert(claimed&&drawn);}
static void shut(void){fclose(claimed);fclose(drawn);}
int main(int argc,char**argv){
 assert(argc>=7);init(1);loadNet(0,argv[2]);loadNet(1,argv[3]);Board x;int n;
 if(!strcmp(argv[1],"ahead")){int every=atoi(argv[4]),least=atoi(argv[5]);from(argv[7]);FILE*o=fopen(argv[6],"wb");assert(o);
  for(long at=0;read1(&x,&n);at++){if(at%every||n<least)continue;float v[4]={at,n};if(!dead(&x,n))v[2]=ask(4,&x,n),v[3]=getenv("ONCE")?0:oneOn(&x,n);fwrite(v,4,4,o);}
  assert(!fclose(o));return 0;}
 if(!strcmp(argv[1],"landings")){int every=atoi(argv[4]),least=atoi(argv[5]);long id=0;
  for(int p=6;p<argc;p++){from(argv[p]);long places=0,seen=0;
   for(long at=0;read1(&x,&n);at++){if(n<least||seen++%every||dead(&x,n)||(edge(&x,0)&&edge(&x,9)))continue;
    for(int k=0;k<7;k++){Board a[MAXC];int z=choices(&x,k,a);float u[MAXC],top=0;int shuts[MAXC],any=0;
     for(int l=0;l<z;l++)top=fmaxf(top,u[l]=ask(4,a+l,n-1)),shuts[l]=edge(a+l,0)&&edge(a+l,9);
     if(top<=0)continue;places++;for(int l=0;l<z;l++)any|=shuts[l]&&u[l]>=.2f*top;if(!any)continue;id++;
     for(int l=0;l<z;l++)if(u[l]>=(shuts[l]?.05f:.2f)*top){int r=0;for(int j=0;j<z;j++)r+=u[j]>u[l]||(u[j]==u[l]&&j<l);printf("%ld,%s,%ld,%d,%d,%d,%d,%.5g,%.5g,",id,argv[p],at,n-1,k,r,shuts[l],u[l],oneOn(a+l,n-1));hex(a+l);puts("");}}}
   shut();printf("looked,%ld,%s\n",places,argv[p]);}
  return 0;}
 if(!strcmp(argv[1],"picks")){int every=atoi(argv[4]),least=atoi(argv[5]),most=atoi(argv[6]);long seen=0,k=0;
  for(int p=7;p<argc;p++){from(argv[p]);for(long at=0;read1(&x,&n);at++){if(n<least||n>most||dead(&x,n)||seen++%every)continue;int q=k++%7;printf("%s,%ld,%d,%d,",argv[p],at,n,q);hex(&x);printf(",%.6g,%.6g",ask(4,&x,n),oneOn(&x,n));
    Board a[MAXC];int z=choices(&x,q,a);float u[MAXC];for(int l=0;l<z;l++)u[l]=dead(a+l,n-1)?0:ask(4,a+l,n-1);
    for(int j=0;j<2;j++){int i=-1;for(int l=0;l<z;l++)if(u[l]>0&&(i<0||u[l]>u[i]))i=l;if(i<0){printf(",0,0,-");continue;}printf(",%.6g,%.6g,",u[i],oneOn(a+i,n-1));hex(a+i);u[i]=0;}puts("");}shut();}
  return 0;}
 if(!strcmp(argv[1],"wild")){static Net judge;static Table judged;FILE*f=fopen(argv[5],"rb");assert(f&&fread(&judge,sizeof judge,1,f)==1&&fgetc(f)==EOF);fclose(f);build(&judge,&judged);int every=atoi(argv[4]);float least=atof(argv[6]);long looked=0;
  for(int p=7;p<argc;p++){from(argv[p]);for(long at=0;read1(&x,&n);at++){if(at%every||n<22||dead(&x,n))continue;
    for(int k=0;k<7;k++){Board a[MAXC],m;int z=choices(&x,k,a);for(int l=0;l<z;l++)if(!dead(a+l,n-1)){looked++;float u=ask(4,a+l,n-1);if(u<least)continue;float v=oneOn(a+l,n-1),t=fmaxf(u,v);if(t<.003f)continue;
      capped=0;mirror(a+l,&m);float j=fmaxf(says(a+l,n-1,&judge,&judged),says(&m,n-1,&judge,&judged));if(t<3*j)continue;printf("%s,%ld,%d,%d,%.5g,%.5g,%.3g,",argv[p],at,n-1,k,u,v,j);hex(a+l);puts("");}}}
   shut();}
  printf("looked,%ld\n",looked);return 0;}
 assert(!strcmp(argv[1],"hunts"));tenSetup();tenDepth=8;int keep=atoi(argv[4]);puts("game,chance,luck,fell,asked,moves,most,looks,at20,luck20");int top=getenv("TOP")?atoi(getenv("TOP")):99;
 for(int g=atoi(argv[5]),e=g+atoi(argv[6]);g<e;g++){Pieces r={mix64(g+0x7e4ull)};Board b={0};double got=0,luck=0;int fell=0,moves=0,looks=0;double at20=0,luck20=0;long many=0,most=0;
  for(int h=100;h>0;h--){static Board a[7][MAXC];static float u[MAXC];int p=nextPiece(&r),m=0,best=-1;float tops[7];double mean=0;
   for(int q=0;q<7;q++){int c=choices(&b,q,a[q]);tops[q]=0;if(q==p)m=c;for(int i=0;i<c;i++){float v,t=0;if(!dead(a[q]+i,h-1))t=h-1<=8&&tenKnown(a[q]+i,h-1,&v)?12.25f*v:ask(4,a[q]+i,h-1);if(q==p)u[i]=t;if(t>tops[q]){tops[q]=t;if(q==p)best=i;}}mean+=tops[q]/7;}
   luck+=tops[p]-mean;if(h<=20)luck20+=tops[p]-mean;if(best<0){fell=101-h;break;}
   int k=h-1>top?0:h-1>20?keep:h-1>8?MAXC:0;long was=asked;if(k){float top=-1;for(int j=0;j<k;j++){int i=-1;for(int l=0;l<m;l++)if(u[l]>0&&(i<0||u[l]>u[i]))i=l;if(i<0)break;u[i]=0;float v=oneOn(a[p]+i,h-1);if(v>top)top=v,best=i;}}
   if(h-1>20){moves++;looks+=k>0;many+=asked-was;if(asked-was>most)most=asked-was;}
   b=a[p][best];if(h-1==20)at20=oneOn(&b,20);float v;if(tenKnown(&b,h-1,&v)){got=12.25*v;if(!v)fell=101-h;break;}}
  printf("%d,%.6g,%.6g,%d,%ld,%d,%ld,%d,%.6g,%.6g\n",g,got,luck,fell,many,moves,most,looks,at20,luck20);fflush(stdout);}
}
