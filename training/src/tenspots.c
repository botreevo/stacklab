/* Good landings on the boards a player's own games pass through, for the judge (src/tenteachers.c full).
     tenspots MODEL MOST SHARE < BANK > SPOTS     BANK: boards kept by tentime with BANK= and SHARE=. For each, the MOST best landings by MODEL that keep at least SHARE of its best one's chance, as the Spots tenteachers reads.
   position is the board's place in BANK and landing its place in choices(), so the same landing has the same name whichever network lists it: join the lists of several networks (tools/tenownboards.py) to favour none.
   Built and set as src/tenteachers.c. */
#define QUICKONLY
#include "tenquick.c"
typedef struct{int32_t pos,landing,n;Board b;}Spot;typedef struct{int h,p;float v,take;Board b;}Taken; // as in tenteachers.c and tentime.c
int main(int argc,char**argv){
 assert(argc==4);char*f[3]={0,0,argv[1]};setup(3,f);tenSetup();searchSetup();int most=atoi(argv[2]);float keeps=atof(argv[3]);Taken t;static Spot s;
 for(int pos=0;fread(&t,sizeof t,1,stdin)==1;pos++){
  static Board a[MAXC];float u[MAXC],top=0;int m=choices(&t.b,t.p,a);for(int j=0;j<m;j++){u[j]=value(a[j],t.h-1);if(u[j]>top)top=u[j];}
  for(int k=0;top>0&&k<most&&k<m;k++){int i=0;for(int j=1;j<m;j++)if(u[j]>u[i])i=j;if(u[i]<keeps*top)break;u[i]=-1;s.pos=pos;s.landing=i;s.n=t.h-1;s.b=a[i];assert(fwrite(&s,sizeof s,1,stdout)==1);}
 }
}
