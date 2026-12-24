/* What more search would win the perfect-ten player, stretch by stretch: PLAN.md, "Where the rest of the perfect tens are lost".
     tenmore MODEL FROM TO POSITIONS PLAYOUTS SHARE NAME...     boards from NAME.claims and NAME.boards (src/tenplay.c) with FROM to TO pieces to come, each taken with a chance of
   SHARE x the network's chance / 1% (at most 1), and one random piece. Three players choose: today's search, a wider one (10 landings within 3, 8 replies, next to no pruning), and a
   deeper one (5 landings within 1.5, a third piece ahead, 3 replies a step). Where they differ, each choice is played on PLAYOUTS times by today's player, the same pieces for all, down to
   10 to come. There it counts what `chance` in app-luck/ten-luck.js shows by its curve: the average one piece ahead, corrected (CURVE: a file with 15 numbers for ln's and the row for 10 to come).
   A line a position: file, board, to come before the piece, taken with a chance of, the network's chance, the picks (0 to 2, the first player with that pick), seconds each took, then for each player
   the mean and its error, luck of the pieces taken out. GAPS=1 prints instead, for each landing the deeper player looks at, the network's value, that one and two pieces ahead, and the seconds of the last. Built and set as src/tenplay.c. */
#define TENPLAY_MAIN
#include "tenplay.c"
#include <math.h>
static float curveLn[32],curveW[32];static int curves;
static double ends(const Board*b){float v;if(tenKnown(b,10,&v))return 12.25*v;double s=0;Board a[MAXC];for(int q=0;q<7;q++){int m=choices(b,q,a);float top=0;for(int j=0;j<m;j++){float w=value(a[j],9);if(w>top)top=w;}s+=top;}
 double x=12.25*s/7/TENPAY;if(x<=0)return 0;double y=log(x),w;int i=0;if(y<=curveLn[0])w=curveW[0];else if(y>=curveLn[curves-1])w=curveW[curves-1];else{while(y>curveLn[i+1])i++;w=curveW[i]+(y-curveLn[i])/(curveLn[i+1]-curveLn[i])*(curveW[i+1]-curveW[i]);}
 return fmin(1,x*exp(w));}
// the mean over the next piece of its best reply, more pieces ahead with `more`
static float aheadBy(const Board*b,int n,int more,int keep){float v,sum=0;if(tenKnown(b,n,&v))return TENPAY*v;Favour f;favours(b,n,&f);
 for(int q=0;q<7;q++){Board a[MAXC];float w[MAXC];int m=candidates(b,q,&f,a);float top=0;for(int j=0;j<m;j++){w[j]=value(a[j],n-1);if(w[j]>top)top=w[j];}
  if(more&&top>0){float least=top*expf(-margin),best=0;for(int c=0;c<keep&&c<m;c++){int i=0;for(int j=1;j<m;j++)if(w[j]>w[i])i=j;if(w[i]<=0||(c&&w[i]<least))break;w[i]=-1;float u=aheadBy(a+i,n-1,more-1,keep);if(u>best)best=u;}top=best;}
  sum+=top;}
 return sum/7;}
static int pickOf(const Board*a,const float*v,int m,int n,int look,float within,int more,int keep){float u[MAXC],top=-1;memcpy(u,v,m*sizeof*u);int best=0,close=0;for(int j=1;j<m;j++)if(u[j]>u[best])best=j;if(u[best]<=0)return -1;
 float least=u[best]*expf(-within);int pick=best;for(int j=0;j<m;j++)close+=u[j]>=least;if(close>1)for(int k=0;k<look&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]==-INFINITY||(k&&u[i]<least))break;u[i]=-INFINITY;float w=aheadBy(a+i,n,more,keep);if(w>top){top=w;pick=i;}}
 return pick;}
static double playOn(Board b,int n,Pieces r,double*luck){ // luck: how much more the pieces were worth than the mean piece, as the network sees it
 *luck=0;for(;;){if(b.finished)return 0;if(n==10)return ends(&b);float v;if(tenKnown(&b,n,&v))return 12.25*v;
  static Board a[7][MAXC];float u[7][MAXC],top[7],mean=0;int m[7],p=nextPiece(&r);for(int q=0;q<7;q++){m[q]=choices(&b,q,a[q]);top[q]=0;for(int j=0;j<m[q];j++){u[q][j]=value(a[q][j],n-1);if(u[q][j]>top[q])top[q]=u[q][j];}mean+=top[q]/7;}
  *luck+=12.25*(top[p]-mean)/TENPAY;int k=m[p]?pickOf(a[p],u[p],m[p],n-1,3,margin,1,replies):-1;if(k<0)return 0;Board x=a[p][k];b=x;n--;}}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+1e-9*t.tv_nsec;}
int main(int argc,char**argv){
 assert(argc>7);char*f[]={0,0,argv[1]};setup(3,f);tenSetup();searchSetup();tenDepth=8;int lo=atoi(argv[2]),hi=atoi(argv[3]),want=atoi(argv[4]),K=atoi(argv[5]);double portion=atof(argv[6]);assert(lo>=12);
 FILE*c=fopen(getenv("CURVE"),"r");assert(c&&fscanf(c,"%d",&curves)==1);for(int i=0;i<curves;i++)assert(fscanf(c,"%f",curveLn+i)==1);for(int i=0;i<curves;i++)assert(fscanf(c,"%f",curveW+i)==1);
 int gaps=getenv("GAPS")!=0;double*x=malloc(8*K),*l=malloc(8*K);
 for(int i=7;i<argc&&want;i++){char name[300];snprintf(name,300,"%s.claims",argv[i]);FILE*c=fopen(name,"rb");snprintf(name,300,"%s.boards",argv[i]);FILE*g=fopen(name,"rb");assert(c&&g);float s[3];uint16_t w[20];int id=0;
  while(want&&fread(s,12,1,c)==1){assert(fread(w,40,1,g)==1);id++;if(s[0]<lo||s[0]>hi)continue;double v=12.25*s[1],take=fmin(1,portion*v/.01);uint64_t z=mix64(id*1000003ull+mix64(i)+hi*77ull);if((z>>11)*0x1p-53>=take)continue;want--;
   int n=s[0]-1,cells=4*(n+1);Board b={0};for(int y=0;y<20;y++)for(int t=0;t<10;t++)if(w[y]>>(9-t)&1)flip(&b,y,t),cells++;b.tetrises=10-cells/40;
   static Board a[MAXC];float u[MAXC];int m=choices(&b,mix64(z)%7,a);if(!m)continue;for(int j=0;j<m;j++)u[j]=value(a[j],n);int pick[3];double t[4];t[0]=now();
   pick[0]=pickOf(a,u,m,n,3,margin,1,replies);t[1]=now();if(pick[0]<0){printf("%d,%d,%d,%.5g,%.5g,-1\n",i-7,id,n+1,take,v);continue;}
   if(gaps){ // GAPS=1: no wide search and no playouts. Each landing the deeper player looks at: its value one piece ahead and two, and the seconds of the second look
    printf("%d,%d,%d,%.5g,%d",i-7,id,n+1,take,m);float top=0;for(int j=0;j<m;j++)if(u[j]>top)top=u[j];for(int k=0;k<5&&k<m;k++){int q=0;for(int j=1;j<m;j++)if(u[j]>u[q])q=j;if(k&&u[q]<top*expf(-1.5))break;float o=u[q];u[q]=-1;float one=aheadBy(a+q,n,1,replies);double s=now();float two=aheadBy(a+q,n,2,3);printf(",%.5g,%.5g,%.5g,%.4f",o,one,two,now()-s);}putchar('\n');continue;}
   int was=pruneReplies,had=replies;float mass=massReplies,mar=margin;pruneReplies=30;massReplies=.999;margin=3;pick[1]=pickOf(a,u,m,n,10,3,1,8);t[2]=now();
   pruneReplies=was;massReplies=mass;margin=mar;replies=had;pick[2]=pickOf(a,u,m,n,5,1.5,2,3);t[3]=now();
   int same[3]={0,pick[1]==pick[0]?0:1,pick[2]==pick[0]?0:pick[2]==pick[1]?1:2};
   printf("%d,%d,%d,%.5g,%.5g,%d,%d,%d,%.4f,%.4f,%.4f",i-7,id,n+1,take,v,same[0],same[1],same[2],t[1]-t[0],t[2]-t[1],t[3]-t[2]);
   if(same[1]||same[2]){double M[3],E[3];for(int q=0;q<3;q++){if(same[q]!=q){M[q]=M[same[q]];E[q]=E[same[q]];continue;}
     double sx=0,sl=0,xl=0,ll=0,xx=0;for(int k=0;k<K;k++){x[k]=playOn(a[pick[q]],n,(Pieces){mix64(z+k*31ull)},l+k);sx+=x[k];sl+=l[k];}sx/=K;sl/=K;for(int k=0;k<K;k++)xl+=(x[k]-sx)*(l[k]-sl),ll+=(l[k]-sl)*(l[k]-sl),xx+=(x[k]-sx)*(x[k]-sx);
     double be=ll>0?xl/ll:0;M[q]=sx-be*sl;E[q]=sqrt(fmax(0,xx-be*xl)/K/(K-1));}
    for(int q=0;q<3;q++)printf(",%.6g,%.3g",M[q],E[q]);}
   putchar('\n');fflush(stdout);}
  fclose(c);fclose(g);}
}
