/* Near ties of the perfect-ten player, each landing valued every way that could choose between them and then judged: PLAN.md, "Do short playouts on near ties make more perfect tens?"
     tennear MODEL FROM TO POSITIONS QUICK JUDGE SHARE NAME...     boards as src/tenmore.c takes them, with one random piece. The landings are DEEP's near ties: the best 5 within 1.5, those within WITHIN (.03) of the best two pieces ahead.
   A line for each position with two or more of them: file, board, to come before the piece, taken with a chance of, the network's chance, how many; then for each landing its value by the network, two pieces ahead, three (3 replies a step, what
   chooses today) and MORE (2) further pieces with WIDE (5) replies, those within SLACK of the best and next to no pruning if that's set; QUICK playouts of STEPS (6) pieces by the network alone, answer and luck of each; JUDGE playouts by the player that looks two ahead, down to 10 to come, answer and luck of each. Last the seconds a landing
   takes three ahead, with WIDE replies, and for one short playout. The pieces are the same for all landings, others for the judge. A line "all,N" ends the file: the positions looked at, near ties or not. Built and set as src/tenplay.c, with CURVE as src/tenmore.c. */
#define main tenmoreMain
#include "tenmore.c"
#undef main
// one short playout, as in src/tenquick.c with the luck of the pieces added up
static double quick(Board b,int n,Pieces r,int steps,double*luck){*luck=0;for(int k=0;;k++){if(b.finished)return 0;float v;if(n==10)return ends(&b);if(tenKnown(&b,n,&v))return 12.25*v;if(k==steps)return 12.25*value(b,n)/TENPAY;
  static Board a[MAXC],x;int p=nextPiece(&r);float mean=0,mine=0;for(int q=0;q<7;q++){int m=choices(&b,q,a),i=-1;float top=0;for(int j=0;j<m;j++){float w=value(a[j],n-1);if(w>top)top=w,i=j;}mean+=top/7;if(q==p){mine=top;if(i>=0)x=a[i];}}
  *luck+=12.25*(mine-mean)/TENPAY;if(mine<=0)return 0;b=x;n--;}}
int main(int argc,char**argv){
 assert(argc>8);char*f[]={0,0,argv[1]};setup(3,f);tenSetup();searchSetup();tenDepth=8;int lo=atoi(argv[2]),hi=atoi(argv[3]),want=atoi(argv[4]),Q=atoi(argv[5]),J=atoi(argv[6]),looked=0;double portion=atof(argv[7]),within=getenv("WITHIN")?atof(getenv("WITHIN")):.03;
 int steps=getenv("STEPS")?atoi(getenv("STEPS")):6,wide=getenv("WIDE")?atoi(getenv("WIDE")):5;int more=getenv("MORE")?atoi(getenv("MORE")):2;float slack=getenv("SLACK")?atof(getenv("SLACK")):0;assert(lo>=12);
 FILE*c=fopen(getenv("CURVE"),"r");assert(c&&fscanf(c,"%d",&curves)==1);for(int i=0;i<curves;i++)assert(fscanf(c,"%f",curveLn+i)==1);for(int i=0;i<curves;i++)assert(fscanf(c,"%f",curveW+i)==1);
 for(int i=8;i<argc&&want;i++){char name[300];snprintf(name,300,"%s.claims",argv[i]);FILE*c=fopen(name,"rb");snprintf(name,300,"%s.boards",argv[i]);FILE*g=fopen(name,"rb");assert(c&&g);float s[3];uint16_t w[20];int id=0;
  while(want&&fread(s,12,1,c)==1){assert(fread(w,40,1,g)==1);id++;if(s[0]<lo||s[0]>hi)continue;double v=12.25*s[1],take=fmin(1,portion*v/.01);uint64_t z=mix64(id*1000003ull+mix64(i)+hi*79ull);if((z>>11)*0x1p-53>=take)continue;want--;looked++;
   int n=s[0]-1,cells=4*(n+1);Board b={0};for(int y=0;y<20;y++)for(int t=0;t<10;t++)if(w[y]>>(9-t)&1)flip(&b,y,t),cells++;b.tetrises=10-cells/40;
   static Board a[MAXC];float u[MAXC],o[5],one[5],top=0,first=0;int at[5],k=0,near=0,m=choices(&b,mix64(z)%7,a);for(int j=0;j<m;j++)u[j]=value(a[j],n);
   for(;k<5&&k<m;k++){int q=0;for(int j=1;j<m;j++)if(u[j]>u[q])q=j;if(u[q]<=0||(k&&u[q]<first*expf(-1.5)))break;if(!k)first=u[q];o[k]=u[q];u[q]=-1;at[k]=q;}
   for(int j=0;j<k;j++){one[j]=aheadBy(a+at[j],n,1,replies);if(one[j]>top)top=one[j];}if(top<=0)continue;for(int j=0;j<k;j++)if(one[j]>=top*exp(-within)){at[near]=at[j];one[near]=one[j];o[near++]=o[j];}if(near<2)continue;
   printf("%d,%d,%d,%.5g,%.5g,%d",i-8,id,n+1,take,v,near);double took[3]={0};
   for(int j=0;j<near;j++){double t=now(),l;float three=aheadBy(a+at[j],n,2,3);took[0]+=now()-t;t=now();int was=pruneReplies;float mass=massReplies,mar=margin;if(slack>0)margin=slack,pruneReplies=30,massReplies=.999;float five=aheadBy(a+at[j],n,more,wide);pruneReplies=was;massReplies=mass;margin=mar;took[1]+=now()-t;printf(",%.6g,%.6g,%.6g,%.6g",o[j],one[j],three,five);
    t=now();for(int h=0;h<Q;h++){double x=quick(a[at[j]],n,(Pieces){mix64(~z+h*31ull)},steps,&l);printf(",%.5g,%.4g",x,l);}took[2]+=(now()-t)/Q;
    for(int h=0;h<J;h++){double x=playOn(a[at[j]],n,(Pieces){mix64(z+h*31ull)},&l);printf(",%.5g,%.4g",x,l);}}
   printf(",%.4g,%.4g,%.4g\n",took[0]/near,took[1]/near,took[2]/near);fflush(stdout);}
  fclose(c);fclose(g);}
 printf("all,%d\n",looked);
}
