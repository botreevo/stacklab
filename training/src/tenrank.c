/* How a network ranks the landings of src/tenloss.c's positions, by its own word and by the average one piece ahead: tenrank MODEL FROM TO SHARE NAME     NAME.claims and .boards as there, one file; the same positions are picked.
   A line for each: board, to come before the piece, the first network's chance as the games hold it, landings; then for each landing, always in the same order, the network's own chance and the mean over the seven next pieces of its chance after the best landing.
   Built and set as src/tenplay.c. tools/tenrank.py compares two networks by it. */
#define TENPLAY_MAIN
#include "tenplay.c"
int main(int argc,char**argv){
 assert(argc==6);char*f[]={0,0,argv[1]};setup(3,f);tenSetup();searchSetup();tenDepth=8;int lo=atoi(argv[2]),hi=atoi(argv[3]),id=0;double portion=atof(argv[4]);
 char name[300];snprintf(name,300,"%s.claims",argv[5]);FILE*c=fopen(name,"rb");snprintf(name,300,"%s.boards",argv[5]);FILE*g=fopen(name,"rb");assert(c&&g);float s[3];uint16_t w[20];
 while(fread(s,12,1,c)==1){assert(fread(w,40,1,g)==1);id++;if(s[0]<lo||s[0]>hi)continue;double v=12.25*s[1],take=fmin(1,portion*v/.01);uint64_t z=mix64(id*1000003ull+mix64(7)+hi*83ull);if((z>>11)*0x1p-53>=take)continue;
  int n=s[0]-1,cells=4*(n+1);Board b={0};for(int y=0;y<20;y++)for(int t=0;t<10;t++)if(w[y]>>(9-t)&1)flip(&b,y,t),cells++;b.tetrises=10-cells/40;
  Board a[MAXC];int m=choices(&b,mix64(z)%7,a);printf("%d,%d,%.5g,%d",id,n+1,v,m);
  for(int j=0;j<m;j++){double mean=0;float u=value(a[j],n);for(int q=0;q<7;q++){Board d[MAXC];int k=choices(a+j,q,d);float top=0;for(int i=0;i<k;i++){float x=value(d[i],n-1);if(x>top)top=x;}mean+=top/7;}printf(",%.6g,%.6g",u/TENPAY,mean/TENPAY);}
  putchar('\n');}
}
