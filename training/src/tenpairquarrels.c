/* Where do two pairs of networks like different landings, as the app would show them? For playing both landings on (tools/tenpairquarrels.sh; PLAN.md, "Which pair's favourite landings make more tens").
     tenpairquarrels A1.bin A2.bin B1.bin B2.bin STARTS|- FIRST HUNTS SHARE LEAST OUT
   A pair's chance for a landing, as the app has it before its curves, which change no order: the average in the logarithm of both networks' claims, each under the cap and asked by its lower edge; from 20 to 9 to come the mean over
   the next piece of the best reply's; from 8 the exact one, and so with one Tetris to make its own word at 9 and 10.
   Hunts go on from the empty board, or from board (hunt mod their number) of STARTS (src/tenspots.c's), with even pieces and no search. Even hunts are led by A's favourites, odd ones by B's.
   A quarrel: the favourites differ, and not only as mirror images, 9 or more are to come after them, and either pair calls its own at least 0.01%. Its gap is ln(what A says of its own over B's) + ln(the same by B).
   Quarrels with a gap of LEAST or more are kept with chance 1 in SHARE. OUT: boards for src/tentime.c's FROM, two a quarrel, landing 0 A's and 1 B's, the lower edge on the right; pos is (hunt - FIRST) x 100 + pieces placed, plus POS.
   Standard output: pos,start,led,left,a_by_a,a_by_b,b_by_a,b_by_b. The error output counts moves, quarrels and those by size of gap: under .02, .05, .1, .2, .5, over.
   Networks on the 340 clock with their well on the right (tools/tenturn.py). Build as src/tenrival.c. TEN_TABLE */
#define INSIDE
#include "tenpick.c"
#undef main
static Net four[4];static Table fast[4];static int alike; // alike: both pairs have the same second network
static void own(const Board*b,int n,float o[2]){Board m;mirror(b,&m);float v[4];for(int k=0;k<4;k++)v[k]=k==3&&alike?v[1]:sided(b,&m,n,four+k,fast+k);o[0]=sqrtf(v[0]*v[1]);o[1]=sqrtf(v[2]*v[3]);}
static void chances(const Board*a,int m,int n,float (*v)[2]){
 static float u[MAXC][2];float top[2]={0};
 for(int i=0;i<m;i++){float k;u[i][0]=u[i][1]=v[i][0]=v[i][1]=0;if(dead(a+i,n))continue;if(n<=8&&tenKnown(a+i,n,&k))u[i][0]=u[i][1]=12.25f*k;else own(a+i,n,u[i]);for(int s=0;s<2;s++)top[s]=fmaxf(top[s],u[i][s]);}
 for(int i=0;i<m;i++){v[i][0]=u[i][0];v[i][1]=u[i][1];if(n<9||n>20||(n<=10&&makes(a+i,n)==1)||(u[i][0]<=0&&u[i][1]<=0))continue;
  if(u[i][0]<.2f*top[0]&&u[i][1]<.2f*top[1])continue; // too far behind to be a favourite
  float s[2]={0};for(int p=0;p<7;p++){Board c[MAXC];int z=choices(a+i,p,c);float t[2]={0};for(int j=0;j<z;j++)if(!dead(c+j,n-1)){float w[2];own(c+j,n-1,w);t[0]=fmaxf(t[0],w[0]);t[1]=fmaxf(t[1],w[1]);}s[0]+=t[0];s[1]+=t[1];}
  v[i][0]=s[0]/7;v[i][1]=s[1]/7;}}
int main(int argc,char**argv){
 assert(argc==11);init(1);capped=1;alike=!strcmp(argv[2],argv[4]);for(int k=0;k<4;k++){FILE*f=fopen(argv[1+k],"rb");assert(f&&fread(four+k,sizeof*four,1,f)==1&&fgetc(f)==EOF);fclose(f);build(four+k,fast+k);}
 tenSetup();tenDepth=8;struct{int32_t pos,landing,n;Board b;}s,*starts=0;long many=0;
 if(strcmp(argv[5],"-")){FILE*f=fopen(argv[5],"rb");assert(f);fseek(f,0,SEEK_END);many=ftell(f)/sizeof s;rewind(f);starts=malloc(many*sizeof s);assert(many&&fread(starts,sizeof s,many,f)==(size_t)many);fclose(f);}
 int first=atoi(argv[6]),hunts=atoi(argv[7]),oneIn=atoi(argv[8]);double least=atof(argv[9]);FILE*o=fopen(argv[10],"wb");assert(o);int32_t from=getenv("POS")?atoi(getenv("POS")):0;long moves=0,differ=0,size[6]={0};double sum[6]={0};
 puts("pos,start,led,left,a_by_a,a_by_b,b_by_a,b_by_b");
 for(int g=first;g<first+hunts;g++){Pieces r={mix64(g+0x51e7ull)};Board b={0};int h=100,led=g&1,at=-1;if(starts){at=g%many;b=starts[at].b;h=starts[at].n;b.tetrises=0;b.finished=0;}
  while(h>9){Board a[MAXC];static float v[MAXC][2];int m=choices(&b,nextPiece(&r),a),f[2]={-1,-1};h--;chances(a,m,h,v);
   for(int k=0;k<2;k++)for(int i=0;i<m;i++)if(v[i][k]>0&&(f[k]<0||v[i][k]>v[f[k]][k]))f[k]=i;
   if(f[0]<0||f[1]<0)break;moves++;
   Board t;mirror(a+f[1],&t);
   if(h>=9&&memcmp(a[f[0]].rows,a[f[1]].rows,sizeof b.rows)&&memcmp(a[f[0]].rows,t.rows,sizeof b.rows)&&fmaxf(v[f[0]][0],v[f[1]][1])>=1e-4f){
    double gap=fmin(20,log(v[f[0]][0]/fmaxf(v[f[1]][0],1e-9))+log(v[f[1]][1]/fmaxf(v[f[0]][1],1e-9)));int k=gap<.02?0:gap<.05?1:gap<.1?2:gap<.2?3:gap<.5?4:5;differ++;size[k]++;sum[k]+=gap;
    if(gap>=least&&mix64(g*100ull+h+0x9a44e1)%oneIn==0){memset(&s,0,sizeof s);s.pos=from+(g-first)*100+100-h;s.n=h;
     printf("%d,%d,%c,%d,%.5g,%.5g,%.5g,%.5g\n",s.pos,at,led?'b':'a',h,v[f[0]][0],v[f[0]][1],v[f[1]][0],v[f[1]][1]);
     for(int w=0;w<2;w++){s.landing=w;s.b=a[f[w]];if(edge(&s.b,0)<edge(&s.b,9)){mirror(&s.b,&t);s.b=t;}assert(fwrite(&s,sizeof s,1,o)==1);}}}
   b=a[f[led]];}}
 fprintf(stderr,"hunts,%d\nmoves,%ld\nquarrels,%ld\n",hunts,moves,differ);for(int k=0;k<6;k++)fprintf(stderr,"gap%d,%ld,%.3f\n",k,size[k],sum[k]);assert(!fclose(o));return 0;}
