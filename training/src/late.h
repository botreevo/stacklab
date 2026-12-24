// The small network for a perfect ten's last Tetris, 4 to 9 pieces to come: the exact chance, nearly. Trained by tools/tenlate.py on the table of tools/finishall.cpp. H1 and H2 in the environment are its layers
static float *lateNet;static int H1=96,H2=48;
static void lateLoad(const char *name){
 if(getenv("H1"))H1=atoi(getenv("H1"));if(getenv("H2"))H2=atoi(getenv("H2"));int n=H1*47+H2*(H1+2)+1;
 lateNet=malloc(4*n);FILE *f=fopen(name,"rb");assert(f&&fread(lateNet,4,n,f)==(size_t)n&&fgetc(f)==EOF);fclose(f);
}
static float lateSays(const Board *b,int n){
 float *W1=lateNet,*b1=W1+46*H1,*W2=b1+H1,*b2=W2+H2*H1,*W3=b2+H2,*b3=W3+H2,x[46]={0},h[1024],z=*b3;x[40+n-4]=1;
 for(int y=0;y<4;y++)for(int c=0;c<10;c++)x[10*y+c]=b->rows[19-y]>>(9-c)&1;
 for(int i=0;i<H1;i++){float v=b1[i];for(int j=0;j<46;j++)v+=W1[i*46+j]*x[j];h[i]=v>0?v:.05f*v;}
 for(int i=0;i<H2;i++){float v=b2[i];for(int j=0;j<H1;j++)v+=W2[i*H1+j]*h[j];z+=W3[i]*(v>0?v:.05f*v);}
 return .08f/(1+expf(-z));
}
