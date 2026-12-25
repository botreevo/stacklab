/* What each move of today's best perfect-ten player loses, against its other good landings: PLAN.md, "What a move costs the perfect-ten player".
     tenloss MODEL FROM TO POSITIONS GROUPS SHARE NAME...     boards as src/tenmore.c takes them, with one random piece. Looked at: the network's best 10 landings within 3 in the log of the chance, each valued two pieces ahead with next to no
   pruning. Judged: today's choice and those within WITHIN (.3) of the best by that, 7 at most; in one position of eight any of them.
   Every judged landing is played on by the player that looks two ahead, GROUPS x 8 times for STEPS (12) pieces, ending in the value two ahead, and FULL (2) x 8 times down to 10 to come. The pieces are the same for all of a position's landings, others for the full ones.
   A line a position: file, board, to come before the piece, taken with a chance of, the network's chance, 1 if any landing could be judged, landings in all, judged, seconds; then for each judged landing 1 if today's player takes it, its place by the network,
   its value by the network, two ahead as the player looks, two ahead with next to no pruning, three ahead (3 replies a step; 0 if out of the best 5 within 1.5), three ahead with 5 replies and next to no pruning (0 if not within .1 of the best two ahead), and for each group, the short ones first, the mean and the luck of the pieces by the network, with 40 or more to come and with fewer. The network puts chances too low, more so early, so the luck is to be taken out with fitted slopes.
   A line "all,N" ends the file. Built and set as src/tenplay.c, with CURVE as src/tenmore.c. */
#define main tenmoreMain
#include "tenmore.c"
#undef main
static double playFor(Board b,int n,Pieces r,int steps,double*luck){luck[0]=luck[1]=0;for(int k=0;;k++){if(b.finished)return 0;if(n==10)return ends(&b);float v;if(tenKnown(&b,n,&v))return 12.25*v;if(k==steps)return 12.25*aheadBy(&b,n,1,replies)/TENPAY;
  static Board a[7][MAXC];float u[7][MAXC],top[7],mean=0;int m[7],p=nextPiece(&r);for(int q=0;q<7;q++){m[q]=choices(&b,q,a[q]);top[q]=0;for(int j=0;j<m[q];j++){u[q][j]=value(a[q][j],n-1);if(u[q][j]>top[q])top[q]=u[q][j];}mean+=top[q]/7;}
  luck[n<40]+=12.25*(top[p]-mean)/TENPAY;int i=m[p]?pickOf(a[p],u[p],m[p],n-1,3,margin,1,replies):-1;if(i<0)return 0;Board x=a[p][i];b=x;n--;}}
int main(int argc,char**argv){int steps=getenv("STEPS")?atoi(getenv("STEPS")):12,whole=getenv("FULL")?atoi(getenv("FULL")):2;
 assert(argc>7);char*f[]={0,0,argv[1]};setup(3,f);tenSetup();searchSetup();tenDepth=8;int lo=atoi(argv[2]),hi=atoi(argv[3]),want=atoi(argv[4]),G=atoi(argv[5]),looked=0;double portion=atof(argv[6]),within=getenv("WITHIN")?atof(getenv("WITHIN")):.3;assert(lo>=12);
 FILE*c=fopen(getenv("CURVE"),"r");assert(c&&fscanf(c,"%d",&curves)==1);for(int i=0;i<curves;i++)assert(fscanf(c,"%f",curveLn+i)==1);for(int i=0;i<curves;i++)assert(fscanf(c,"%f",curveW+i)==1);
 for(int i=7;i<argc&&want;i++){char name[300];snprintf(name,300,"%s.claims",argv[i]);FILE*c=fopen(name,"rb");snprintf(name,300,"%s.boards",argv[i]);FILE*g=fopen(name,"rb");assert(c&&g);float s[3];uint16_t w[20];int id=0;
  while(want&&fread(s,12,1,c)==1){assert(fread(w,40,1,g)==1);id++;if(s[0]<lo||s[0]>hi)continue;double v=12.25*s[1],take=fmin(1,portion*v/.01);uint64_t z=mix64(id*1000003ull+mix64(i)+hi*83ull);if((z>>11)*0x1p-53>=take)continue;want--;looked++;
   double t=now();int n=s[0]-1,cells=4*(n+1);Board b={0};for(int y=0;y<20;y++)for(int t=0;t<10;t++)if(w[y]>>(9-t)&1)flip(&b,y,t),cells++;b.tetrises=10-cells/40;
   static Board a[MAXC];float u[MAXC],o[10],one[10],three[10]={0},full[10],five[10]={0},top=0,most=0,first=0;int at[10],k=0,m=choices(&b,mix64(z)%7,a),any=mix64(z+5)%8==0,pick=0;for(int j=0;j<m;j++)u[j]=value(a[j],n);
   for(;k<10&&k<m;k++){int q=0;for(int j=1;j<m;j++)if(u[j]>u[q])q=j;if(u[q]<=0||(k&&u[q]<first*expf(-3)))break;if(!k)first=u[q];o[k]=u[q];u[q]=-1;at[k]=q;}
   int five0=0;while(five0<k&&five0<5&&o[five0]>=first*expf(-1.5))five0++;
   for(int j=0;j<k;j++){one[j]=aheadBy(a+at[j],n,1,replies);if(j<five0&&one[j]>top)top=one[j],pick=j;}if(top<=0)continue;
   float best=0;for(int j=0;j<five0;j++){three[j]=aheadBy(a+at[j],n,2,3);if(one[j]>=top*expf(-.03)&&three[j]>best)best=three[j],pick=j;} // today's choice
   int was=pruneReplies;float mass=massReplies,mar=margin;margin=2;pruneReplies=30;massReplies=.999;for(int j=0;j<k;j++){full[j]=aheadBy(a+at[j],n,1,8);if(full[j]>most)most=full[j];}
   margin=1;for(int j=0;j<k;j++)if(full[j]>=most*expf(-.1)||j==pick)five[j]=aheadBy(a+at[j],n,2,5);pruneReplies=was;massReplies=mass;margin=mar;
   int in[10]={0},q=0;in[pick]=1;q=1;while(q<7){int l=-1;for(int j=0;j<k;j++)if(!in[j]&&(any||full[j]>=most*exp(-within))&&(l<0||full[j]>full[l]))l=j;if(l<0||full[l]<=0)break;in[l]=1;q++;}
   if(q<2){printf("%d,%d,%d,%.5g,%.5g,%d,%d,1,0\n",i-7,id,n+1,take,v,any,m);continue;}
   static double sum[10][64][3];assert(G+whole<=64);for(int j=0;j<k;j++)if(in[j])for(int h=0;h<G+whole;h++){double*S=sum[j][h];S[0]=S[1]=S[2]=0;for(int r=0;r<8;r++){double l[2],x=playFor(a[at[j]],n,(Pieces){mix64((h<G?z:~z)+(h*8+r)*31ull)},h<G?steps:100,l);S[0]+=x/8;S[1]+=l[0]/8;S[2]+=l[1]/8;}}
   printf("%d,%d,%d,%.5g,%.5g,%d,%d,%d,%.3f",i-7,id,n+1,take,v,any,m,q,now()-t);for(int j=0;j<k;j++)if(in[j]){printf(",%d,%d,%.5g,%.5g,%.5g,%.5g,%.5g",j==pick,j,o[j],one[j],full[j],three[j],five[j]);for(int h=0;h<G+whole;h++)printf(",%.5g,%.4g,%.4g",sum[j][h][0],sum[j][h][1],sum[j][h][2]);}
   putchar('\n');fflush(stdout);}
  fclose(c);fclose(g);}
 printf("all,%d\n",looked);
}
