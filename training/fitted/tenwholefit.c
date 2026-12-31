/* Teaches the perfect-ten network what whole games made of their boards (PLAN.md, "Learn from what the best player made of its boards"). Built as fitted/tenleaffit.c.
     tenwholefit SEED STEPS IN.bin OUT.bin LEARN CHECK     LEARN and CHECK from tools/tenwhole.py label
   The log of a board's chance moves from IN.bin's towards its label. The labels are nearly all noise, so what keeps it from learning that is few steps, a low rate and HOLD (0) x the square of the move, with each board's weight.
   PER (512) boards a step, RATE (1e-4) the highest rate, EVERY steps OUT.bin.STEP and OUT.bin.STEP.moved, a float a board of CHECK: how far the log of its chance has moved. */
#define main goalsMain
#include "../src/goals.c"
#undef main
typedef struct{int32_t game,left;float said,label,weight;uint16_t rows[20];float spare;}Told;
static float setting(const char*name,float other){char*v=getenv(name);return v?atof(v):other;}
static float low(float z){return z<-8?-8:z>10?10:z;}
static Told*load(const char*n,long*m){FILE*f=fopen(n,"rb");assert(f);fseek(f,0,SEEK_END);*m=ftell(f)/sizeof(Told);rewind(f);Told*t=malloc(*m*sizeof*t);assert(t&&fread(t,sizeof*t,*m,f)==(size_t)*m);fclose(f);return t;}
static Board boardAt(const Told*t){Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(t->rows[y]>>(9-x)&1)flip(&b,y,x);b.horizon=t->left;return b;}
int main(int argc,char**argv){
 assert(argc==7);long steps=atol(argv[2]),n,m;initTables();initBasis();float peak=setting("RATE",1e-4f),hold=setting("HOLD",0);int per=setting("PER",512),every=setting("EVERY",1000);
 FILE*f=fopen(argv[3],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.net,&online);static Net old;static Table before;old=s.net;before=online;
 Told*learn=load(argv[5],&n),*check=load(argv[6],&m);Pieces g={atoi(argv[1])*7919u+18};double off=0;
 for(long i=0;i<m&&i<2000;i++){Cache c;Board b=boardAt(check+i);off=fmax(off,fabs(low(forward(&b,&old,&before,&c))-low(logf(check[i].said)+10)));}printf("%ld boards, %ld to check, own values agree to %.2g\n",n,m,off);assert(off<1e-3);
 for(long step=1;step<=steps;step++){
  static Net grad;static Table dt;memset(&grad,0,sizeof grad);memset(&dt,0,sizeof dt);
  for(int i=0;i<per;i++){Told*t=learn+(long)(uniform(&g)*n);Board b=boardAt(t);Cache c,o;float z=forward(&b,&s.net,&online,&c),was=forward(&b,&old,&before,&o),d=low(z)-low(was),w=t->weight>20?20:t->weight;
   float e=w*(d-t->label+hold*d)/per;backBoth(&c,e,0,&grad,&dt,&b);}
  kernelGradient(&grad,&dt);learningRate=peak*(step<200?step/200.f:1)*(.05f+.95f*.5f*(1+cosf((float)M_PI*step/steps)));update(&grad);
  if(step%every==0||step==steps){char name[600];snprintf(name,600,"%s.%ld",argv[4],step);f=fopen(name,"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1&&!fclose(f));strcat(name,".moved");f=fopen(name,"wb");assert(f);
   for(long i=0;i<m;i++){Cache c,o;Board b=boardAt(check+i);float d=low(forward(&b,&s.net,&online,&c))-low(forward(&b,&old,&before,&o));fwrite(&d,4,1,f);}fclose(f);printf("step %ld\n",step);fflush(stdout);}}
}
