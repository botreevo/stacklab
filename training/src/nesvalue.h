/* app/nes-value.weights as app/README.md describes it: the points to come with n pieces left, of the better player. Use after appluck.c, whose shapes and reader it shares. In thousands before the last step. */
static float ncb[16],nck[192],nrk[160][24],nrb[24],nlk[288][16],nlb[16],nd1[607][64],nb1[64],nd2[64][64],nb2[64],nok[64],nob,nct[4096][16],nbasis[341][15];
static float nl(float x){return x>0?x:.05f*x;}
static void nesOpen(const char*file){
 FILE*f=fopen(file,"rb");assert(f);fseek(f,0,2);size_t size=ftell(f),at=12;unsigned char*d=malloc(size);rewind(f);assert(fread(d,1,size,f)==size);fclose(f);
 struct{void*p;int n;}t[]={{nck,192},{ncb,16},{nrk,3840},{nrb,24},{nlk,4608},{nlb,16},{nd1,607*64},{nb1,64},{nd2,4096},{nb2,64},{nok,64},{&nob,1}};
 for(int i=0;i<12;i++){uint32_t n,r,z=1,q;memcpy(&n,d+at,4);at+=4+n;memcpy(&r,d+at,4);at+=4;while(r--){memcpy(&q,d+at,4);at+=4;z*=q;}assert(z==(uint32_t)t[i].n);memcpy(t[i].p,d+at,4*z);at+=4*z;}assert(at==size);free(d);
 for(int p=0;p<4096;p++)for(int k=0;k<16;k++){float a=ncb[k];for(int i=0;i<12;i++)if(p>>(11-i)&1)a+=nck[i*16+k];nct[p][k]=nl(a);}
 for(int n=1;n<=340;n++){double c=13*log(1+n)/log(341);for(int j=0;j<14;j++)nbasis[n][j]=exp(-(j-c)*(j-c)/2);nbasis[n][14]=n/340.;}}
static float nes(const Board*b,int n){
 float R[18][24],C[10][16],h[64],g[64];for(int i=0;i<18;i++)memcpy(R[i],nrb,96);for(int j=0;j<10;j++)memcpy(C[j],nlb,64);
 int w[21];for(int i=0;i<20;i++)w[i]=2049|b->rows[i]<<1;w[20]=4095;
 for(int i=0;i<18;i++)for(int j=0;j<10;j++){int s=9-j;const float*a=nct[(w[i]>>s&7)<<9|(w[i+1]>>s&7)<<6|(w[i+2]>>s&7)<<3|(w[i+3]>>s&7)];
  for(int k=0;k<16;k++){float v=a[k];const float*q=nrk[j*16+k],*u=nlk[i*16+k];for(int m=0;m<24;m++)R[i][m]+=v*q[m];for(int m=0;m<16;m++)C[j][m]+=v*u[m];}}
 memcpy(h,nb1,256);int at=0;
 for(int i=0;i<18;i++)for(int m=0;m<24;m++,at++){float v=nl(R[i][m]);for(int k=0;k<64;k++)h[k]+=v*nd1[at][k];}
 for(int j=0;j<10;j++)for(int m=0;m<16;m++,at++){float v=nl(C[j][m]);for(int k=0;k<64;k++)h[k]+=v*nd1[at][k];}
 for(int i=0;i<15;i++,at++)for(int k=0;k<64;k++)h[k]+=nbasis[n][i]*nd1[at][k];
 for(int k=0;k<64;k++)h[k]=nl(h[k]);memcpy(g,nb2,256);for(int i=0;i<64;i++)for(int k=0;k<64;k++)g[k]+=h[i]*nd2[i][k];
 float v=nob;for(int k=0;k<64;k++)v+=(nl(g[k])+h[k])*nok[k];return v;}
