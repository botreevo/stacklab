// Packs searchfit.c's labels for src/labels.h, which has to start in no time: IN.bin, then every position with IN.bin's own values of its leaves.
// usage: labelpack IN.bin TRAIN.csv TRAIN.leaves OUT     build as searchfit.c
#define main searchfit
#include "searchfit.c"
#undef main
int main(int argc,char **argv){
 assert(argc==5);initTables();initBasis();FILE *f=fopen(argv[1],"rb");assert(f&&fread(&s.net,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.net,&online);
 long n;Leaf (*l)[LEAVES];Position *p=load(argv[2],argv[3],10,&n,&l);for(long i=0;i<n;i++)for(int j=0;j<p[i].k;j++)p[i].was[j]=leafSum(l[p[i].at+j],&s.net,&online);
 f=fopen(argv[4],"wb");assert(f&&fwrite(&s.net,sizeof(Net),1,f)==1&&(long)fwrite(p,sizeof*p,n,f)==n&&!fclose(f));printf("%ld positions\n",n);
}
