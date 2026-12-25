/* What networks for ten Tetrises say of the landings judged by src/tenloss.c: PLAN.md, "Averaging several networks' values for perfect tens".
     tenmix POSITIONS GAMES OUT      with the network the positions were judged with (MODEL in the environment): writes OUT, 20 uint16 of rows and the pieces to come for every judged landing, in the order of the lines of
   POSITIONS (results/tens/loss/positions.csv, unpacked). GAMES/d-N.claims and .boards are the games they come from.
     tenmix values OUT.f32 LANDINGS MODEL...      a network, or several averaged as src/eval.c does (the log of the chance): three float32 a landing, the chance, the same for its mirror image, and the mean over the next piece of
   its best reply. Built as src/tenplay.c, so other shapes need their own build. */
#define TENPLAY_MAIN
#include "tenplay.c"
int main(int argc,char**argv){
 if(argc>4&&!strcmp(argv[1],"values")){setup(argc-2,argv+2);tenSetup();searchSetup();tenDepth=8;FILE*f=fopen(argv[3],"rb"),*o=fopen(argv[2],"wb");assert(f&&o);uint16_t w[21];
  while(fread(w,42,1,f)==1){int n=w[20],cells=4*n;Board b={0};for(int y=0;y<20;y++)for(int t=0;t<10;t++)if(w[y]>>(9-t)&1)flip(&b,y,t),cells++;b.tetrises=10-cells/40;float v[3]={value(b,n)/TENPAY,value(flipped(b),n)/TENPAY,ahead(&b,n,0)/TENPAY};fwrite(v,12,1,o);}
  assert(!fclose(o));return 0;}
 assert(argc==4);char*m[]={0,0,getenv("MODEL")};setup(3,m);tenSetup();searchSetup();tenDepth=8;static char line[1<<16];FILE*p=fopen(argv[1],"r"),*o=fopen(argv[3],"wb");assert(p&&o);
 int have=-1,held=0,boards=0;static uint16_t rows[400000][20];
 while(fgets(line,sizeof line,p)){int lo,file,id,left,any,m,k,at=0;float take,v,secs;assert(sscanf(line,"%d,%d,%d,%d,%f,%f,%d,%d,%d,%f%n",&lo,&file,&id,&left,&take,&v,&any,&m,&k,&secs,&at)==10);if(k<2)continue;
  if(file!=have){char name[300];snprintf(name,300,"%s/d-%d.boards",argv[2],file);FILE*g=fopen(name,"rb");assert(g);boards=fread(rows,40,400000,g);assert(boards<400000);fclose(g);have=file;held=0;}(void)held;
  assert(id<=boards);uint16_t*w=rows[id-1];int hi[]={100,75,50,30,15},lows[]={76,51,31,16,12},h=0;while(lows[h]!=lo)h++;uint64_t z=mix64(id*1000003ull+mix64(7)+hi[h]*83ull);
  int n=left-1,cells=4*(n+1);Board b={0};for(int y=0;y<20;y++)for(int t=0;t<10;t++)if(w[y]>>(9-t)&1)flip(&b,y,t),cells++;b.tetrises=10-cells/40;
  static Board a[MAXC];float u[MAXC];int c=choices(&b,mix64(z)%7,a);assert(c==m);for(int j=0;j<c;j++)u[j]=value(a[j],n);int order[10],q=0;for(;q<10&&q<c;q++){int i=0;for(int j=1;j<c;j++)if(u[j]>u[i])i=j;order[q]=i;u[i]=-1;}
  char*s=line+at;for(int j=0;j<k;j++){int take,rank;float net;int got=0;assert(sscanf(s,",%d,%d,%f%n",&take,&rank,&net,&got)==3);assert(fabsf(value(a[order[rank]],n)-net)<=1e-3f*net);uint16_t x[21];for(int y=0;y<20;y++)x[y]=a[order[rank]].rows[y];x[20]=n;assert(fwrite(x,42,1,o)==1);
   for(int c=0;c<31;c++){s=strchr(s+1,',');if(!s){assert(j==k-1&&c>=30);break;}}}
 }
 assert(!fclose(o));}
