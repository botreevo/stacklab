// The hand-made inputs of src/columns.h (COLUMNS=4) against plain loops over cells, and under reflection.
#include "../src/zen.c"
static void plain(const Board *b,float *x){
 int h[12]={20},holes=0,top=0,across=0,down=0,holed=0,nearly=0;h[11]=20;
#define AT(y,j) ((y)>19||(j)<0||(j)>9||getCell(b,y,j))
 for(int j=0;j<10;j++){
  int first=20,n=0;for(int y=19;y>=0;y--)if(getCell(b,y,j))first=y;
  for(int y=first;y<20;y++)n+=!getCell(b,y,j);
  for(int y=0;y<20;y++)down+=AT(y,j)!=AT(y+1,j);
  down--; // the top of the stack or of the floor is always one
  h[j+1]=20-first;holes+=n;if(h[j+1]>top)top=h[j+1];x[j]=.1f*h[j+1];x[10+j]=.25f*n;
 }
 for(int j=0;j<10;j++){int l=h[j]-h[j+1],r=h[j+2]-h[j+1],d=l<r?l:r;x[20+j]=.2f*(d>0?d:0);}
 for(int y=0;y<20;y++){
  int n=0,o=0;for(int j=0;j<10;j++){n+=getCell(b,y,j);o|=!getCell(b,y,j)&&y>20-h[j+1];}
  if(y>=20-top)for(int j=-1;j<10;j++)across+=AT(y,j)!=AT(y,j+1);
  holed+=o;nearly+=n==9;
 }
 x[30]=.1f*top;x[31]=.1f*holes;x[32]=.05f*across;x[33]=.05f*down;x[34]=.2f*holed;x[35]=.2f*nearly;
}
int main(void){
 initTables();initBasis();Pieces rng={5};Board b={0};int checked=0;float seen[Inputs]={0};
 for(int t=0;t<20000;t++){
  Board cand[MAXC];int k=choices(&b,nextPiece(&rng),cand);
  // Mostly the lowest landing, so that boards fill up and rows come close to complete.
  if(k){int j=uniform(&rng)*k;if(t%4)for(int i=0;i<k;i++)if(maxHeight(cand+i)<maxHeight(cand+j))j=i;b=cand[j];}
  if(!k||b.finished){b=(Board){0};continue;}
  float x[Inputs],y[Inputs],z[Inputs];Board m=flipped(b);look(&b,x);plain(&b,y);look(&m,z);
  for(int i=0;i<Inputs;i++){
   assert(fabsf(x[i]-y[i])<1e-5f);assert(fabsf(x[i]-z[i<30?i/10*10+9-i%10:i])<1e-5f);
   if(x[i]>seen[i])seen[i]=x[i];
  }
  checked++;
 }
 for(int i=0;i<Inputs;i++)assert(seen[i]>0);
 printf("hand-made inputs agree on %d boards\n",checked);
}
