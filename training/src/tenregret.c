/* What the perfect-ten player's choices lose just before it can count out the end:
     tenregret MODEL TO_COME POSITIONS SKIP NAME...     boards from NAME.claims and NAME.boards (src/tenplay.c) with TO_COME + 1 pieces to come, two or three Tetrises to make and a chance of 0.2% or more by the network
   One random piece each. The eight landings the network likes best are counted out exactly. A line a position: network's chance of the board, Tetrises to make, landings alive,
   the exact chance of the best of them, of the network's choice and of the search's (3 landings within the margin), the game's ending in. Every SKIP-th position is taken. Built and set as src/tenplay.c. */
#define TENPLAY_MAIN
#include "tenplay.c"
int main(int argc,char**argv){
 assert(argc>5);char*f[]={0,0,argv[1]};setup(3,f);tenSetup();searchSetup();if(getenv("DEPTH"))tenDepth=atoi(getenv("DEPTH"));int to=atoi(argv[2]),many=atoi(argv[3]),skip=atoi(argv[4]),id=0;countUpTo(26,48000000);assert(to<=11);
 for(int i=5;i<argc&&many;i++){char name[300];snprintf(name,300,"%s.claims",argv[i]);FILE*c=fopen(name,"rb");snprintf(name,300,"%s.boards",argv[i]);FILE*g=fopen(name,"rb");assert(c&&g);float s[3];uint16_t w[20];
  while(many&&fread(s,12,1,c)==1){assert(fread(w,40,1,g)==1);if(s[0]!=to+1)continue;Board b={0};int cells=4*(to+1);for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(w[y]>>(9-x)&1)flip(&b,y,x),cells++;
   b.tetrises=10-cells/40;double v=12.25*value(b,to+1)/TENPAY;if(cells<80||cells>120||v<.002||id++%skip)continue;
   Board a[MAXC];float u[MAXC],t[MAXC];int m=choices(&b,mix64(id*77ull)%7,a),alive=0;for(int j=0;j<m;j++)t[j]=u[j]=value(a[j],to),alive+=u[j]>0;if(!alive)continue;
   countAfresh();double exactly[8],top=0,net=-1,sought=-1;int order[8],k=0;for(;k<8;k++){int e=0;for(int j=1;j<m;j++)if(t[j]>t[e])e=j;if(t[e]<=0)break;t[e]=-1;order[k]=e;exactly[k]=12.25*tally(a+e,to);if(exactly[k]>top)top=exactly[k];}
   if(over){printf("over\n");continue;}
   net=exactly[0];float high=-1,least=u[order[0]]*expf(-margin);for(int j=0;j<3&&j<k;j++){if(j&&u[order[j]]<least)break;float r=reply(a+order[j],to,replies>0);if(r>high){high=r;sought=exactly[j];}}
   printf("%.5g,%d,%d,%.5g,%.5g,%.5g\n",v,cells/40,alive,top,net,sought);fflush(stdout);many--;}
  fclose(c);fclose(g);}
}
