/* app/nes-value.weights as app/README.md describes it: the points to come with n pieces left, of the better player. Use after appluck.c, whose shapes and reader it shares. In thousands before the last step. */
static float ncb[16],nck[192],nrk[160][24],nrb[24],nlk[288][16],nlb[16],nd1[607][64],nb1[64],nd2[64][64],nb2[64],nok[64],nob,nct[4096][16],nbasis[341][15];
static float nl(float x){return x>0?x:.05f*x;}
static void nesOpen(const char*file){
 FILE*f=fopen(file,"rb");assert(f);fseek(f,0,2);size_t size=ftell(f),at=12;unsigned char*d=malloc(size);rewind(f);assert(fread(d,1,size,f)==size);fclose(f);
 struct{void*p;int n;}t[]={{nck,192},{ncb,16},{nrk,3840},{nrb,24},{nlk,4608},{nlb,16},{nd1,607*64},{nb1,64},{nd2,4096},{nb2,64},{nok,64},{&nob,1}};
 for(int i=0;i<12;i++){uint32_t n,r,z=1,q;memcpy(&n,d+at,4);at+=4+n;memcpy(&r,d+at,4);at+=4;while(r--){memcpy(&q,d+at,4);at+=4;z*=q;}assert(z==(uint32_t)t[i].n);memcpy(t[i].p,d+at,4*z);at+=4*z;}assert(at==size);free(d);
 for(int p=0;p<4096;p++)for(int k=0;k<16;k++){float a=ncb[k];for(int i=0;i<12;i++)if(p>>(11-i)&1)a+=nck[i*16+k];nct[p][k]=nl(a);}
 for(int n=1;n<=340;n++){double c=13*log(1+n)/log(341);for(int j=0;j<14;j++)nbasis[n][j]=exp(-(j-c)*(j-c)/2);nbasis[n][14]=n/340.;}}
// Each four rows, and each three columns, add their own share to the 64 hidden numbers. Shares are kept by what the rows or columns hold, since most of a board's landings have them in common
enum{NESMEMO=1<<13};typedef struct{uint64_t key;float h[64];}NesShare;static NesShare nesRows[NESMEMO],nesCols[NESMEMO];
static const float*nesRow(int i,const int*w){
 uint64_t key=(uint64_t)(i+1)<<48|(uint64_t)w[i]<<36|(uint64_t)w[i+1]<<24|w[i+2]<<12|w[i+3];NesShare*e=nesRows+(key*0x9e3779b97f4a7c15ull>>51);if(e->key==key)return e->h;
 float R[24];memcpy(R,nrb,96);for(int j=0;j<10;j++){int s=9-j;const float*a=nct[(w[i]>>s&7)<<9|(w[i+1]>>s&7)<<6|(w[i+2]>>s&7)<<3|(w[i+3]>>s&7)];for(int k=0;k<16;k++){float v=a[k];const float*q=nrk[j*16+k];for(int m=0;m<24;m++)R[m]+=v*q[m];}}
 memset(e->h,0,256);for(int m=0;m<24;m++){float v=nl(R[m]);const float*q=nd1[i*24+m];for(int k=0;k<64;k++)e->h[k]+=v*q[k];}e->key=key;return e->h;}
static const float*nesCol(int j,const int*w,const uint32_t*c){ // c: column j-1 to j+1's cells, walls full
 uint64_t key=(uint64_t)(j+1)<<60|(uint64_t)c[0]<<40|(uint64_t)c[1]<<20|c[2];NesShare*e=nesCols+(key*0x9e3779b97f4a7c15ull>>51);if(e->key==key)return e->h;
 float C[16];memcpy(C,nlb,64);int s=9-j;for(int i=0;i<18;i++){const float*a=nct[(w[i]>>s&7)<<9|(w[i+1]>>s&7)<<6|(w[i+2]>>s&7)<<3|(w[i+3]>>s&7)];for(int k=0;k<16;k++){float v=a[k];const float*q=nlk[i*16+k];for(int m=0;m<16;m++)C[m]+=v*q[m];}}
 memset(e->h,0,256);for(int m=0;m<16;m++){float v=nl(C[m]);const float*q=nd1[432+j*16+m];for(int k=0;k<64;k++)e->h[k]+=v*q[k];}e->key=key;return e->h;}
static float nes(const Board*b,int n){
 float h[64],g[64];int w[21];uint32_t c[12]={0xfffff};c[11]=0xfffff;for(int i=0;i<20;i++){w[i]=2049|b->rows[i]<<1;for(int r=b->rows[i];r;r&=r-1)c[10-__builtin_ctz(r)]|=1u<<i;}w[20]=4095;
 memcpy(h,nb1,256);for(int i=0;i<18;i++){const float*q=nesRow(i,w);for(int k=0;k<64;k++)h[k]+=q[k];}for(int j=0;j<10;j++){const float*q=nesCol(j,w,c+j);for(int k=0;k<64;k++)h[k]+=q[k];}
 for(int i=0;i<15;i++){float v=nbasis[n][i];const float*q=nd1[592+i];for(int k=0;k<64;k++)h[k]+=v*q[k];}
 for(int k=0;k<64;k++)h[k]=nl(h[k]);memcpy(g,nb2,256);for(int i=0;i<64;i++)for(int k=0;k<64;k++)g[k]+=h[i]*nd2[i][k];
 float v=nob;for(int k=0;k<64;k++)v+=(nl(g[k])+h[k])*nok[k];return v;}
