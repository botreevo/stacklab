/* What another network says of the boards in src/tenleaves.c's lessons (PLAN.md, "What our networks can't see")
     tenown MODEL ONE_IN LESSONS OUT     the positions src/tenscreen.c takes: float32 for each of a landing's 49 boards, the network's value over 49, over the position's mean by the lessons' network. Boards the table knows keep their value. Built as src/tentime.c, or for the app's networks as tools/tenfooled.sh builds it */
#define TENPLAY_MAIN
#include "tenplay.c"
#include "tenleaves.h"
int main(int argc,char**argv){assert(argc==5);char*g[]={0,0,argv[1]};setup(3,g);tenSetup();int one=atoi(argv[2]);FILE*l=fopen(argv[3],"rb"),*o=fopen(argv[4],"wb");assert(l&&o);static Landing x[8];long at=0;double worst=0;
 while(fread(x,sizeof*x,1,l)==1){int m=x->many;assert(m<=8&&(m<2||fread(x+1,sizeof*x,m-1,l)==(size_t)m-1));if(at++%one)continue;int marked=0;double S=0;for(int i=0;i<m;i++){marked|=x[i].leaf[0].unused;for(int j=0;j<49;j++)S+=x[i].leaf[j].own/49/m;}if(marked||S<=0)continue;
  for(int i=0;i<m;i++)for(int j=0;j<49;j++){Leaf*z=x[i].leaf+j;float v=z->own;if(z->left>0&&z->own>0){Board b={0};int cells=4*z->left;for(int y=0;y<20;y++)for(int t=0;t<10;t++)if(z->rows[y]>>(9-t)&1)flip(&b,y,t),cells++;b.tetrises=10-cells/40;v=value(b,z->left);double d=fabs(log(v/z->own));if(d>worst)worst=d;}v/=49*S;fwrite(&v,4,1,o);}}
 assert(!fclose(o));fprintf(stderr,"%ld positions; furthest from the lessons' own values %.3g in the log\n",at,worst);return 0;}
