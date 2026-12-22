// Plays a Zen row-and-column network (SPATIAL=1 WIDTH=16 CAP=340, the default DEEP=0) through window.h,
// behind the same calls as turbostack-gen's value.c. The two share a trunk. The differences are the leak
// and the input for time, which here is pieces left, read as a bias of the dense layer.
enum { SW=16,SR=24,SD=64,SI=18*SR+10*SW,SCAP=340 };
static struct { float kernel[13][SW],rows[10*SW+1][SR],cols[18*SW+1][SW],dense[SI+16][SD],residual[SD+1][SD],out[SD+1],win[SD+1]; } student;
static struct { float conv[12][SW],rows[10*SW][SR],cols[18*SW][SW],dense[SI+3][SD],time[SCAP+1][SD],out[2*SD],last[2]; } flipped_; // columns from the left
static int gen_load(const char *path){
 FILE *f=fopen(path,"rb");if(!f||fread(&student,sizeof student,1,f)!=1||fgetc(f)!=EOF)return 0;
 fclose(f);
 for(int i=0;i<12;i++)memcpy(flipped_.conv[i/3*3+2-i%3],student.kernel[i],sizeof student.kernel[0]);
 for(int x=0;x<10;x++)memcpy(flipped_.rows+(9-x)*SW,student.rows+x*SW,SW*sizeof student.rows[0]);
 memcpy(flipped_.cols,student.cols,sizeof flipped_.cols);memcpy(flipped_.dense,student.dense,18*SR*sizeof student.dense[0]);
 for(int x=0;x<10;x++)memcpy(flipped_.dense+18*SR+(9-x)*SW,student.dense+18*SR+x*SW,SW*sizeof student.dense[0]);
 for(int n=0;n<=SCAP;n++)for(int k=0;k<16;k++){ // as initBasis in net.h
  double d=k-13*log1p(n)/log1p(SCAP);float x=k<14?exp(-.5*d*d):k==14?n/(float)SCAP:1;
  for(int j=0;j<SD;j++)flipped_.time[n][j]=(k?flipped_.time[n][j]:0)+x*student.dense[SI+k][j];
 }
 for(int j=0;j<SD;j++)flipped_.out[2*j]=student.out[j];
 flipped_.last[0]=student.out[SD];return 1;
}
static const float *gen_weights(int i){
 return (const float*[]){flipped_.conv[0],student.kernel[12],flipped_.rows[0],student.rows[10*SW],flipped_.cols[0],student.cols[18*SW],
  flipped_.dense[0],flipped_.time[0],student.residual[0],student.residual[SD],flipped_.out,flipped_.last}[i];
}
