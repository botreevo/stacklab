// Networks for the last pieces of a race, a pair for each number of pieces left (fitted/double.py), averaged.
// ENDINGS=file[,n[,1]] in the environment uses them to value boards with at most n pieces left. fitted/export.py writes the file.
// A final 1 uses the first of each pair alone, in half the time.
// As window.h: a row output depends on 3 board rows and a column output on 3 columns, so their shares of the
// dense layer are cached by key. The networks read only the lower 15 rows.
enum {EK=16,ER=24,ED=64,EY=15,EWAYS=256};
typedef struct {float table[512][EK],rows[10*EK][ER],rowBias[ER],cols[EY*EK][EK],colBias[EK],dense[EY*ER+10*EK][ED],bias[ED],out[ED],last;} EndWeights;
typedef struct {
 float row[10][512][ER],col[EY][512][EK],rowPart[EY][EWAYS][ED],colPart[10][EWAYS][ED];uint64_t rowKey[EY][EWAYS],colKey[10][EWAYS];EndWeights w;
} EndNet;
static EndNet *endNets;static int endings,endAlone;
static void endingSetup(void){
 char path[512];const char *s=getenv("ENDINGS");if(!s)return;
 int most=1000,both;assert(sscanf(s,"%511[^,],%d,%d",path,&most,&endAlone)>=1);
 FILE *f=fopen(path,"rb");assert(f&&fread(&both,4,1,f)==1);
 endNets=aligned_alloc(64,(sizeof(EndNet)*2*both+63)/64*64);assert(endNets);memset(endNets,0,sizeof(EndNet)*2*both);
 for(int i=0;i<2*both;i++){
  EndNet *e=endNets+i;assert(fread(&e->w,sizeof e->w,1,f)==1);
  for(int p=0;p<512;p++)for(int k=0;k<EK;k++){
   for(int x=0;x<10;x++)for(int j=0;j<ER;j++)e->row[x][p][j]+=e->w.table[p][k]*e->w.rows[x*EK+k][j];
   for(int y=0;y<EY;y++)for(int j=0;j<EK;j++)e->col[y][p][j]+=e->w.table[p][k]*e->w.cols[y*EK+k][j];
  }
 }
 assert(fgetc(f)==EOF&&!fclose(f));endings=most<both?most:both;
}
static void endShare(const float *o,int n,const float (*w)[ED],float *restrict z){
 memset(z,0,ED*sizeof *z);
 for(int i=0;i<n;i++){float x=o[i]>0?o[i]:.05f*o[i];
#pragma omp simd
  for(int j=0;j<ED;j++)z[j]+=x*w[i][j];}
}
static inline int endWay(uint64_t key){return (int)(key*0x9E3779B97F4A7C15ull>>40)%EWAYS;}
static float endOne(EndNet *e,const uint32_t *r,const uint32_t *c){ // r: 17 walled rows from the one above row 5
 float h[ED];memcpy(h,e->w.bias,sizeof h);
#define SEEN(y,x) ((r[y]>>(x)&7)|(r[(y)+1]>>(x)&7)<<3|(r[(y)+2]>>(x)&7)<<6)
 for(int y=0;y<EY;y++){
  uint64_t key=1ull<<63|(uint64_t)r[y]<<24|r[y+1]<<12|r[y+2];int w=endWay(key);float *z=e->rowPart[y][w];
  if(e->rowKey[y][w]!=key){
   float o[ER];memcpy(o,e->w.rowBias,sizeof o);
   for(int x=0;x<10;x++){const float *t=e->row[x][SEEN(y,x)];for(int j=0;j<ER;j++)o[j]+=t[j];}
   endShare(o,ER,e->w.dense+y*ER,z);e->rowKey[y][w]=key;
  }
#pragma omp simd
  for(int j=0;j<ED;j++)h[j]+=z[j];
 }
 for(int x=0;x<10;x++){
  uint64_t key=1ull<<63|(uint64_t)c[x]<<40|(uint64_t)c[x+1]<<20|c[x+2];int w=endWay(key);float *z=e->colPart[x][w];
  if(e->colKey[x][w]!=key){
   float o[EK];memcpy(o,e->w.colBias,sizeof o);
   for(int y=0;y<EY;y++){const float *t=e->col[y][SEEN(y,x)];for(int j=0;j<EK;j++)o[j]+=t[j];}
   endShare(o,EK,e->w.dense+EY*ER+x*EK,z);e->colKey[x][w]=key;
  }
#pragma omp simd
  for(int j=0;j<ED;j++)h[j]+=z[j];
 }
#undef SEEN
 float v=e->w.last;
#pragma omp simd reduction(+:v)
 for(int j=0;j<ED;j++)v+=e->w.out[j]*(h[j]>0?h[j]:.05f*h[j]);
 return v*100;
}
static float endingValue(const Board *b,int n){
 uint32_t r[17],c[12];for(int y=0;y<16;y++)r[y]=(y?b->rows[y+4]:0)<<1|0x801;
 r[16]=0xfff;c[0]=c[11]=0xfffff;for(int x=0;x<10;x++)c[10-x]=b->cols[x]; // patches count columns from the right
 if(endAlone)return endOne(endNets+2*n-2,r,c);
 return .5f*(endOne(endNets+2*n-2,r,c)+endOne(endNets+2*n-1,r,c));
}
