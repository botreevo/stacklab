/* What might teach the perfect-ten network, on boards already judged by src/tenloss.c: PLAN.md, "Can averages of short playouts teach the perfect-ten network?"
     tenteachers boards MODEL GAMES < results/tens/loss/positions.csv > BOARDS     the judged landings again, by the network that picked them. GAMES: where d-N.claims and d-N.boards are
     tenteachers values MODEL K < BOARDS     a line a landing: position, landing, pieces to come, then by MODEL, in chances of ten: its value; the mean over the next piece of its best reply (one piece on); two pieces on, narrow as the player
       looks (3 replies); three on, the same; and their seconds; then for playouts of 3, 6 and 12 pieces by the network alone, ending in its value, the same pieces for a position's landings: the seconds of one, then K times the answer and the luck of the pieces
   Built and set as src/tenplay.c, with CURVE as src/tenmore.c. The table is used for as many pieces to come as it has (10), as in training */
#define QUICKONLY
#include "tenquick.c"
typedef struct{int32_t pos,landing,n;Board b;}Spot;
int main(int argc,char**argv){
 assert(argc==4);char*f[]={0,0,argv[2]};setup(3,f);tenSetup();searchSetup();static Spot s;static char line[60000];
 if(!strcmp(argv[1],"boards")){tenDepth=8;for(int pos=0;fgets(line,sizeof line,stdin);pos++){
   int lo,file,id,left,any,m0,k;double take,v,secs;int at=0;assert(sscanf(line,"%d,%d,%d,%d,%lf,%lf,%d,%d,%d,%lf%n",&lo,&file,&id,&left,&take,&v,&any,&m0,&k,&secs,&at)==10);if(k<2)continue;int hi=lo==76?100:lo==51?75:lo==31?50:lo==16?30:15;
   char name[400];float c[3];uint16_t w[20];snprintf(name,400,"%s/d-%d.claims",argv[3],file);FILE*g=fopen(name,"rb");assert(g&&!fseek(g,12L*(id-1),SEEK_SET)&&fread(c,12,1,g)==1);fclose(g);snprintf(name,400,"%s/d-%d.boards",argv[3],file);g=fopen(name,"rb");assert(g&&!fseek(g,40L*(id-1),SEEK_SET)&&fread(w,40,1,g)==1);fclose(g);
   assert(c[0]==left&&fabs(12.25*c[1]-v)<1e-4*v);uint64_t z=mix64(id*1000003ull+mix64(7)+hi*83ull);int n=left-1,cells=4*left;Board b={0};for(int y=0;y<20;y++)for(int t=0;t<10;t++)if(w[y]>>(9-t)&1)flip(&b,y,t),cells++;b.tetrises=10-cells/40;
   static Board a[MAXC];float u[MAXC],o[10];int to[10],q=0,m=choices(&b,mix64(z)%7,a);assert(m==m0);for(int j=0;j<m;j++)u[j]=value(a[j],n);for(;q<10&&q<m;q++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]<=0)break;o[q]=u[i];u[i]=-1;to[q]=i;}
   char*p=line+at;int fields=0;for(char*r=p;*r;r++)fields+=*r==',';assert(fields%k==0);fields/=k;for(int j=0;j<k;j++){int is,rank;float net;assert(sscanf(p,",%d,%d,%f",&is,&rank,&net)==3&&rank<q&&fabsf(net/o[rank]-1)<1e-3);s=(Spot){pos,j,n,a[to[rank]]};fwrite(&s,sizeof s,1,stdout);for(int i=0;i<fields;i++)p=strchr(p+1,',')?strchr(p+1,','):p;}}
  return 0;}
 int K=atoi(argv[3]),steps[3]={3,6,12};while(fread(&s,sizeof s,1,stdin)==1){double t=now(),d[5],v[4];int R=20;for(int i=0;i<R;i++)v[0]=value(s.b,s.n);d[0]=(now()-t)/R;for(int h=0;h<3;h++){t=now();v[h+1]=aheadBy(&s.b,s.n,h,3);d[h+1]=now()-t;}
  printf("%d,%d,%d",s.pos,s.landing,s.n);for(int i=0;i<4;i++)printf(",%.6g",12.25*v[i]/TENPAY);for(int i=0;i<4;i++)printf(",%.4g",d[i]);
  for(int h=0;h<3;h++){static double x[4096],l[4096];assert(K<=4096);t=now();for(int i=0;i<K;i++)x[i]=quick(s.b,s.n,(Pieces){mix64(mix64(s.pos*7919ull+h)+i*31ull)},steps[h],1,l+i);printf(",%.4g",(now()-t)/K);for(int i=0;i<K;i++)printf(",%.5g,%.4g",x[i],l[i]);}putchar('\n');}
}
