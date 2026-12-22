// No target may depend on what a spoiled board became. Collect twice from the same saved state, with the same
// decisions spoiled but different landings. While a stream's boards agree, so must its targets, to the bit.
// Build with WEAK=n and EXPECT=1. usage: test-spoil state.bin [rounds]
#define main trainer
#include "pool.c"
#undef main
#define S(x) sizeof x,1,f
static void load(const char *path){
 int done;FILE *f=fopen(path,"rb");assert(f&&fread(&s,S(s))==1&&fread(live,S(live))==1&&fread(stream,S(stream))==1&&fread(&shuffle,S(shuffle))==1&&
  fread(&donors,S(donors))==1&&fread(phase,S(phase))==1&&fread(&cursor,S(cursor))==1&&fread(&done,S(done))==1&&fgetc(f)==EOF);fclose(f);
 build(&s.net,&online);build(&s.target,&slow);
}
int main(int argc,char **argv){
 assert(argc>1);initTables();initBasis();load(argv[1]);
 static Example first[N];static int cuts[N];long same=0,apart=0,spoils=0,clocks=0,skipped=0;
 for(int r=0;r<(argc>2?atoi(argv[2]):20);r++){
  static Board l[Streams];static Pieces st[Streams];static int ph[Streams];Pieces d=donors;int c=cursor;
  memcpy(l,live,sizeof l);memcpy(st,stream,sizeof st);memcpy(ph,phase,sizeof ph);
  salt=0;collect();memcpy(first,buf,sizeof buf);memcpy(cuts,cut,sizeof cut);
  memcpy(live,l,sizeof l);memcpy(stream,st,sizeof st);memcpy(phase,ph,sizeof ph);donors=d;cursor=c;
  salt=0x5bd1e995u+r;collect();
  // Boards agree from the start of a stream until its first different landing.
  static int agree[N],fair[N];
  for(int i=0;i<N;i++){
   int p=i-Streams;
   // The clock runs on through a spoiling, and scores never carry over.
   if(p>=0){assert(buf[i].b.horizon==(buf[p].b.horizon==1?CAP:buf[p].b.horizon-1));clocks++;}
   assert(!buf[i].b.score&&!buf[i].b.finished&&!buf[i].b.linesCleared);
   agree[i]=(p<0||agree[p])&&!memcmp(first[i].b.rows,buf[i].b.rows,sizeof buf[i].b.rows)&&first[i].b.horizon==buf[i].b.horizon;
   apart+=!agree[i];
  }
  // With no safe landing a spoiling is skipped, so now and then only one of the two is spoiled. The unspoiled one's
  // trace rightly runs on, so skip the decisions whose trace reaches such a step.
  for(int i=N-1;i>=0;i--){
   int k=i+Streams;
   fair[i]=agree[i]&&cuts[i]==cut[i]&&(cut[i]||k>=N||!agree[k]||fair[k]);
   if(agree[i]&&!fair[i])skipped++;
   if(!fair[i])continue;
   assert(first[i].y==buf[i].y&&first[i].alive==buf[i].alive);same++;spoils+=cut[i];
  }
 }
 assert(spoils>0&&apart>0);
 printf("%ld targets identical, %ld of them just before a spoiling; %ld boards differed afterwards; %ld skipped; %ld clocks checked\n",same,spoils,apart,skipped,clocks);
}
