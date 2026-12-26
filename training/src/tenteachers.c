/* What might teach the perfect-ten network, on boards already judged by src/tenloss.c: PLAN.md, "Can averages of short playouts teach the perfect-ten network?"
     tenteachers boards MODEL GAMES < results/tens/loss/positions.csv > BOARDS     the judged landings again, by the network that picked them. GAMES: where d-N.claims and d-N.boards are
     tenteachers values MODEL K < BOARDS     a line a landing: position, landing, pieces to come, then by MODEL, in chances of ten: its value; the mean over the next piece of its best reply (one piece on); two pieces on, narrow as the player
       looks (3 replies); three on, the same; and their seconds; then for playouts of 3, 6 and 12 pieces by the network alone, ending in its value, the same pieces for a position's landings: the seconds of one, then K times the answer and the luck of the pieces
     tenteachers mixed MODEL K MODEL... < BOARDS, built with GUESTS=1     the same line by the average of all the networks: the playouts are still by MODEL alone, with its luck, and only end in the average's value. Then two more: one piece on where MODEL picks
       each piece's 3 best replies and the average values those, and its seconds
     tenteachers full MODEL K < BOARDS     only playouts by the network alone all the way down to 10 to come, K times: position, landing, pieces to come, then the answer and the luck of the pieces for each. Hardly any network's opinion is left in the answer
   Built and set as src/tenplay.c, with CURVE as src/tenmore.c. The table is used for as many pieces to come as it has (10), as in training */
#define QUICKONLY
#include "tenquick.c"
typedef struct{int32_t pos,landing,n;Board b;}Spot;
#if GUESTS
static int all,others;static void together(int on){count=on?all:1;guests=on?others:0;}
static double quickMixed(Board b,int n,Pieces r,int steps,double*luck){*luck=0;for(int k=0;;k++){if(b.finished)return 0;float v;if(n==10)return ends(&b);if(tenKnown(&b,n,&v))return 12.25*v;if(k==steps){together(1);v=value(b,n);together(0);return 12.25*v/TENPAY;}
  static Board a[MAXC],x;int p=nextPiece(&r);float mean=0,mine=0;for(int q=0;q<7;q++){int m=choices(&b,q,a),i=-1;float top=0;for(int j=0;j<m;j++){float w=value(a[j],n-1);if(w>top)top=w,i=j;}mean+=top/7;if(q==p){mine=top;if(i>=0)x=a[i];}}
  *luck+=12.25*(mine-mean)/TENPAY;if(mine<=0)return 0;b=x;n--;}}
static double rescored(Board b,int n){static Board a[MAXC];double mean=0;for(int q=0;q<7;q++){float u[MAXC];int m=choices(&b,q,a),to[3],k=0;together(0);for(int j=0;j<m;j++)u[j]=value(a[j],n-1);for(;k<3&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]<=0)break;u[i]=-1;to[k]=i;}
  float top=0;together(1);for(int j=0;j<k;j++)top=fmaxf(top,value(a[to[j]],n-1));mean+=top/7;}return mean;}
#else
static void together(int on){(void)on;}
#define quickMixed(b,n,r,steps,luck) quick(b,n,r,steps,1,luck)
#endif
int main(int argc,char**argv){
 int mix=argc>4&&!strcmp(argv[1],"mixed");assert(argc==4||mix);char*f[20]={0,0,argv[2]};int nets=3;for(int i=4;i<argc;i++)f[nets++]=argv[i];setup(nets,f);
#if GUESTS
 all=count;others=guests;assert(mix);
#else
 assert(!mix);
#endif
tenSetup();searchSetup();static Spot s;static char line[60000];
 if(!strcmp(argv[1],"boards")){tenDepth=8;for(int pos=0;fgets(line,sizeof line,stdin);pos++){
   int lo,file,id,left,any,m0,k;double take,v,secs;int at=0;assert(sscanf(line,"%d,%d,%d,%d,%lf,%lf,%d,%d,%d,%lf%n",&lo,&file,&id,&left,&take,&v,&any,&m0,&k,&secs,&at)==10);if(k<2)continue;int hi=lo==76?100:lo==51?75:lo==31?50:lo==16?30:15;
   char name[400];float c[3];uint16_t w[20];snprintf(name,400,"%s/d-%d.claims",argv[3],file);FILE*g=fopen(name,"rb");assert(g&&!fseek(g,12L*(id-1),SEEK_SET)&&fread(c,12,1,g)==1);fclose(g);snprintf(name,400,"%s/d-%d.boards",argv[3],file);g=fopen(name,"rb");assert(g&&!fseek(g,40L*(id-1),SEEK_SET)&&fread(w,40,1,g)==1);fclose(g);
   assert(c[0]==left&&fabs(12.25*c[1]-v)<1e-4*v);uint64_t z=mix64(id*1000003ull+mix64(7)+hi*83ull);int n=left-1,cells=4*left;Board b={0};for(int y=0;y<20;y++)for(int t=0;t<10;t++)if(w[y]>>(9-t)&1)flip(&b,y,t),cells++;b.tetrises=10-cells/40;
   static Board a[MAXC];float u[MAXC],o[10];int to[10],q=0,m=choices(&b,mix64(z)%7,a);assert(m==m0);for(int j=0;j<m;j++)u[j]=value(a[j],n);for(;q<10&&q<m;q++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]<=0)break;o[q]=u[i];u[i]=-1;to[q]=i;}
   char*p=line+at;int fields=0;for(char*r=p;*r;r++)fields+=*r==',';assert(fields%k==0);fields/=k;for(int j=0;j<k;j++){int is,rank;float net;assert(sscanf(p,",%d,%d,%f",&is,&rank,&net)==3&&rank<q&&fabsf(net/o[rank]-1)<1e-3);s=(Spot){pos,j,n,a[to[rank]]};fwrite(&s,sizeof s,1,stdout);for(int i=0;i<fields;i++)p=strchr(p+1,',')?strchr(p+1,','):p;}}
  return 0;}
 int K=atoi(argv[3]),steps[3]={3,6,12};
 if(!strcmp(argv[1],"full")){while(fread(&s,sizeof s,1,stdin)==1){printf("%d,%d,%d",s.pos,s.landing,s.n);for(int i=0;i<K;i++){double l,x=quickMixed(s.b,s.n,(Pieces){mix64(mix64(s.pos*7919ull+77)+i*31ull)},1000,&l);printf(",%.5g,%.4g",x,l);}putchar('\n');}return 0;}
 while(fread(&s,sizeof s,1,stdin)==1){together(1);double t=now(),d[5],v[4];int R=20;for(int i=0;i<R;i++)v[0]=value(s.b,s.n);d[0]=(now()-t)/R;for(int h=0;h<3;h++){t=now();v[h+1]=aheadBy(&s.b,s.n,h,3);d[h+1]=now()-t;}
  printf("%d,%d,%d",s.pos,s.landing,s.n);for(int i=0;i<4;i++)printf(",%.6g",12.25*v[i]/TENPAY);for(int i=0;i<4;i++)printf(",%.4g",d[i]);
  together(0);for(int h=0;h<3;h++){static double x[4096],l[4096];assert(K<=4096);t=now();for(int i=0;i<K;i++)x[i]=quickMixed(s.b,s.n,(Pieces){mix64(mix64(s.pos*7919ull+h)+i*31ull)},steps[h],l+i);printf(",%.4g",(now()-t)/K);for(int i=0;i<K;i++)printf(",%.5g,%.4g",x[i],l[i]);}
#if GUESTS
  t=now();double c=0;for(int i=0;i<4;i++)c=rescored(s.b,s.n);printf(",%.6g,%.4g",12.25*c/TENPAY,(now()-t)/4);
#endif
  putchar('\n');}
}
