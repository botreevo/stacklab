/* What a network says of close pairs through its search. Built by tools/endlessapp.sh OUT src/closesay.c.

   PRICE=x closesay MODEL < PAIRS     PAIRS as src/closepairs.c finds them. A line a pair, first landing less second: its name, soon Tetrises after the best reply to each of the seven next pieces,
        the same before any search, the log of how much likelier it is to die, and the search's whole judgement, risk at its price, in Tetrises */
#define PARTS
#include "closepairs.c"
int main(int argc,char **argv){
 assert(argc==2&&getenv("PRICE"));initTables();initBasis();FILE *f=fopen(argv[1],"rb");assert(f&&fread(&s.target,sizeof(Net),1,f)==1&&fgetc(f)==EOF);fclose(f);build(&s.target,&slow);setPrice(atof(getenv("PRICE")));refresh();
 char kind[16],name[32],before[80],rows[2][80];int piece,now[2];
 while(scanf(" %15[^,],%31[^,],%60[^,],%d,%d,%60[^,],%d,%60[^,]%*[^\n]",kind,name,before,&piece,now,rows[0],now+1,rows[1])==8){
  double q[2],r[2],raw[2];
  for(int k=0;k<2;k++){
   Board b=clean(fromRows(rows[k])),o;float a,l;Cache c;valueOf(&b,&a,&l,&c);raw[k]=now[k]+a/1.2;Base base;Cache t;ready(&b,&s.target,&slow,&base,&t);q[k]=r[k]=0;
   for(int p=0;p<7;p++){Pair x=pick(&b,p,&s.target,&slow,&base,&o);q[k]+=x.points/7;r[k]+=(o.finished?1:fmin(1,exp(x.risk)))/7;}
   q[k]=now[k]+DISCOUNT*q[k]/1.2;r[k]*=DISCOUNT;
  }
  printf("%s,%s,%.5f,%.5f,%.5f,%.5f\n",kind,name,q[0]-q[1],raw[0]-raw[1],log(r[0]/r[1]),q[0]-q[1]-price*(r[0]-r[1])/1200);
 }
}
