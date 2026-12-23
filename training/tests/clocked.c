/* A race network given a dial (clocked:MODEL, with RACING): on its clock it values every board as the race network did, off it as
   with a full clock less a piece. With HOLD its clock targets are those values. usage: test-clocked MODEL < its values from evalrace */
#define CHECKING
#include "selfprice.c"
int main(int argc,char **argv){
 assert(argc==2);char from[500];sprintf(from,"clocked:%s",argv[1]);setenv("HOLD","1",1);init(1);setPrice(1200*100.);begin(from);build(held,&heldTable);refresh();
 // the race network itself, its 16 clock inputs worked out here
 FILE *f=fopen(argv[1],"rb");assert(f);enum {Before=offsetof(Net,dense)+(Spatial+16)*D*sizeof(float)};static char raw[sizeof(Net)];size_t n=fread(raw,1,sizeof raw,f);fclose(f);assert(n==sizeof(Net)-16*D*sizeof(float));
 float (*clock)[D]=(void*)(raw+offsetof(Net,dense)+Spatial*D*sizeof(float));
 for(int left=1;left<=CLOCKED;left++){
  float x[16],want[D]={0},got[D]={0},*b=basis[DIAL+1+left];clockAt(left,340,x);
  for(int k=0;k<D;k++){for(int j=0;j<16;j++)want[k]+=x[j]*clock[j][k];for(int j=0;j<32;j++)got[k]+=b[j]*s.net.dense[Spatial+j][k];assert(fabs(want[k]-got[k])<1e-5);}
 }
 double off=0,apart=0;Pieces r={5};Board b={0};
 for(int i=0;i<3000;i++){
  Cache c;b.horizon=DIAL+CLOCKED;float full=forward(&b,&s.target,&slow,&c);
  for(int h=1;h<DIAL+2;h+=9){b.horizon=h;off=fmax(off,fabs(full-forward(&b,&s.target,&slow,&c)));apart=fmax(apart,fabs(full-cached(&b,&s.target,&c)));}
  b.horizon=1;Base base;Board a;ready(&b,&s.target,&slow,&base,&c);pick(&b,nextPiece(&r),&s.target,&slow,&base,&a);if(a.finished)a=(Board){0};a.score=a.linesCleared=a.tetrises=0;b=a;
 }
 assert(off<2e-5&&apart<2e-5);
 dialLuck.state=9;for(int j=0;j<Streams;j++)live[j].horizon=firstSetting(j);
 long starts=0,empty=0,clocks=0;double miss=0;
 for(int u=0;u<200;u++){collectBoth();for(int i=0;i<N;i++){Board *q=&buf[i].b;if(q->horizon<=DIAL+1)continue;
  clocks++;Cache c;miss=fmax(miss,fabs(buf[i].y-forward(q,&s.net,&online,&c)));if(q->horizon==DIAL+1+CLOCKED){starts++;empty+=!maxHeight(q);}}}
 // with only the dial's parts training, the clock's values stay to the last bit and the dial's move
 static Example kept[N];memcpy(kept,buf,sizeof kept);static float was[N];for(int i=0;i<N;i++){Cache c;was[i]=forward(&kept[i].b,&s.net,&online,&c);}
 onlyDial=1;learnBoth();int moved=0;for(int i=0;i<N;i++){Cache c;float v=forward(&kept[i].b,&s.net,&online,&c);if(kept[i].b.horizon>DIAL+1)assert(v==was[i]);else moved+=v!=was[i];}
 assert(moved>100);
 assert(miss<2e-5&&starts>100&&fabs(empty/(double)starts-.5)<.15);
 printf("clocked: off the clock within %.0e of a full one, held targets within %.0e, %ld of %ld races began empty\n",off,miss,empty,starts);
}
