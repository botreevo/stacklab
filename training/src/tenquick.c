/* How long cheap playouts take and how much they vary, for landings that are near ties: PLAN.md, "Could cheap playouts choose better still?"
     tenquick MODEL FROM TO POSITIONS PLAYOUTS SHARE NAME...     positions as src/tenmore.c takes them. The landings are the best 5 within 1.5, those within WITHIN (.03) of the best two pieces ahead, by the third piece.
   The network alone places every piece. A line a position: to come before the piece, taken with a chance of, the network's chance, near ties, then for each kind (6, 12, 25 pieces and to 10 to come; each first without
   and then with the luck of the pieces taken out) the seconds a playout takes and the variance of one playout's answer for a landing: half that of the difference to the first landing over the mean, on average. Built and set as src/tenmore.c. */
#define main tenmoreMain
#include "tenmore.c"
#undef main
static double quick(Board b,int n,Pieces r,int steps,int even,double*luck){*luck=0;for(int k=0;;k++){if(b.finished)return 0;float v;if(n==10)return ends(&b);if(tenKnown(&b,n,&v))return 12.25*v;if(k==steps)return 12.25*value(b,n)/TENPAY;
  static Board a[MAXC],x;int p=nextPiece(&r);float mean=0,mine=0;for(int q=0;q<7;q++){if(!even&&q!=p)continue;int m=choices(&b,q,a),i=-1;float top=0;for(int j=0;j<m;j++){float w=value(a[j],n-1);if(w>top)top=w,i=j;}mean+=top/7;if(q==p){mine=top;if(i>=0)x=a[i];}}
  if(even)*luck+=12.25*(mine-mean)/TENPAY;if(mine<=0)return 0;b=x;n--;}}
int main(int argc,char**argv){
 assert(argc>7);char*f[]={0,0,argv[1]};setup(3,f);tenSetup();searchSetup();tenDepth=8;int lo=atoi(argv[2]),hi=atoi(argv[3]),want=atoi(argv[4]),K=atoi(argv[5]);double portion=atof(argv[6]),within=getenv("WITHIN")?atof(getenv("WITHIN")):.03;
 FILE*c=fopen(getenv("CURVE"),"r");assert(c&&fscanf(c,"%d",&curves)==1);for(int i=0;i<curves;i++)assert(fscanf(c,"%f",curveLn+i)==1);for(int i=0;i<curves;i++)assert(fscanf(c,"%f",curveW+i)==1);
 static double x[5][4096],l[5][4096];const int length[4]={6,12,25,1000};assert(K<=4096);
 for(int i=7;i<argc&&want;i++){char name[300];snprintf(name,300,"%s.claims",argv[i]);FILE*c=fopen(name,"rb");snprintf(name,300,"%s.boards",argv[i]);FILE*g=fopen(name,"rb");assert(c&&g);float s[3];uint16_t w[20];int id=0;
  while(want&&fread(s,12,1,c)==1){assert(fread(w,40,1,g)==1);id++;if(s[0]<lo||s[0]>hi)continue;double v=12.25*s[1],take=fmin(1,portion*v/.01);uint64_t z=mix64(id*1000003ull+mix64(i)+hi*77ull);if((z>>11)*0x1p-53>=take)continue;
   int n=s[0]-1,cells=4*(n+1);Board b={0};for(int y=0;y<20;y++)for(int t=0;t<10;t++)if(w[y]>>(9-t)&1)flip(&b,y,t),cells++;b.tetrises=10-cells/40;
   static Board a[MAXC];float u[MAXC],o[5],one[5],top=0,first=0;int at[5],k=0,m=choices(&b,mix64(z)%7,a);if(!m)continue;want--;for(int j=0;j<m;j++)u[j]=value(a[j],n);
   for(;k<5&&k<m;k++){int q=0;for(int j=1;j<m;j++)if(u[j]>u[q])q=j;if(u[q]<=0||(k&&u[q]<first*expf(-1.5)))break;if(!k)first=u[q];o[k]=u[q];u[q]=-1;at[k]=q;}
   for(int j=0;j<k;j++){one[j]=aheadBy(a+at[j],n,1,replies);if(one[j]>top)top=one[j];}int near=0;for(int j=0;j<k;j++)if(one[j]>=top*exp(-within))at[near++]=at[j];if(top<=0)near=0;
   printf("%d,%.5g,%.5g,%d",n+1,take,v,near);if(near>1)for(int d=0;d<4;d++)for(int even=0;even<2;even++){double t=now();
     for(int j=0;j<near;j++)for(int h=0;h<K;h++)x[j][h]=quick(a[at[j]],n,(Pieces){mix64(z+h*31ull)},length[d],even,&l[j][h]);t=(now()-t)/K/near;
     double mean=0,var=0;for(int j=0;j<near;j++)for(int h=0;h<K;h++)mean+=x[j][h]/K/near;
     // the luck of each landing's pieces taken out, with the one weight that serves all of them best
     double xl=0,ll=0;if(even)for(int j=0;j<near;j++){double sx=0,sl=0;for(int h=0;h<K;h++)sx+=x[j][h]/K,sl+=l[j][h]/K;for(int h=0;h<K;h++)xl+=(x[j][h]-sx)*(l[j][h]-sl),ll+=(l[j][h]-sl)*(l[j][h]-sl);}
     double be=ll>0?xl/ll:0;for(int j=1;j<near;j++){double sd=0,dd=0;for(int h=0;h<K;h++){double q=x[j][h]-x[0][h]-be*(l[j][h]-l[0][h]);sd+=q/K;dd+=q*q/K;}var+=(dd-sd*sd)/2/(near-1)*K/(K-1);}
     printf(",%.4g,%.4g",t,mean>0?var/mean/mean:-1);}
   putchar('\n');fflush(stdout);}
  fclose(c);fclose(g);}
}
