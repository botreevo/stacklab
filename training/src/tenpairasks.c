/* Which boards should the app's perfect-ten pair be taught from played-out results? (PLAN.md, "Mending the app's pair with played-out lessons")
     tenpairasks A.bin B.bin JUDGE.bin EVERY KEEP OUT PREFIX...     PREFIX.claims and .boards. One in EVERY boards with 14 or more to come whose best landing the pair gives LEAST (.0005) or more, with a piece drawn for each:
   kind 0: the landings within .7 of the pair's best, four at most, if there are two or more; one such board in KEEP, and none if it's 0
   and with all seven pieces: kind 1, the best landing that closes the last open outer column, if the pair gives it .3 of its best or more, 40 or more to come, beside the best that doesn't, one in KEEPSHUT (1), none if it's 0; kind 2, landings with .003 or more and 5 times what the unrelated network says, one a board at most
   LOST=n: only landings with .003 or more that src/tenproof.h proves lost, one in n of the landings with that much looked at, one a board at most, as kind 2, on boards with 11 to 30 to come. OUT.E and OUT.C get noughts, so no playing on.
   DRAW=1: only one landing a board, drawn from all of the drawn piece's with .0005 or more, as kind 2: boards to check by, which no other network had a part in choosing.
   LATE=1: the same with 7 to 20 to come after the landing and .00005 or more, as kind 3: ordinary late boards, whose worth by the network before its lessons is to be kept. None that's proved lost. OUT.E and OUT.C get noughts.
   Build as src/tenrival.c */
#define INSIDE_EARLY
#include "tenrival.c"
#undef main
#include "tenproof.h"
#include "tenpairask.h"
static FILE*out;static int group;static long wrote[3];static Net judge;static Table judged;
static void put(const Board*b,int n,int kind,int closes,float u){Ask q={group,n,kind,closes};Board m,x=*b;mirror(b,&m);int d=edge(b,0)-edge(b,9);if(d<0||(!d&&says(&m,n,net,tab)*says(&m,n,net+1,tab+1)>says(b,n,net,tab)*says(b,n,net+1,tab+1)))x=m,mirror(&x,&m);
 for(int y=0;y<20;y++)q.rows[y]=x.rows[y];capped=0;q.pair=u;q.first=says(&x,n,net,tab);q.second=says(&x,n,net+1,tab+1);q.other=fmaxf(says(&x,n,&judge,&judged),says(&m,n,&judge,&judged));assert(fwrite(&q,sizeof q,1,out)==1);}
int main(int argc,char**argv){
 assert(argc>7);init(1);loadNet(0,argv[1]);loadNet(1,argv[2]);FILE*f=fopen(argv[3],"rb");assert(f&&fread(&judge,sizeof judge,1,f)==1);fclose(f);build(&judge,&judged);int every=atoi(argv[4]),keep=atoi(argv[5]);out=fopen(argv[6],"wb");assert(out);float least=getenv("LEAST")?atof(getenv("LEAST")):getenv("LATE")?.00005f:.0005f;long looked=0,boards=0,proved=0;int lost=getenv("LOST")?atoi(getenv("LOST")):0;proofLimit=5000;int late=getenv("LATE")!=0,draw=late||getenv("DRAW")!=0,shuts=getenv("KEEPSHUT")?atoi(getenv("KEEPSHUT")):1;
 for(int p=7;p<argc;p++){char s[500];snprintf(s,500,"%s.claims",argv[p]);FILE*c=fopen(s,"rb");snprintf(s,500,"%s.boards",argv[p]);FILE*g=fopen(s,"rb");assert(c&&g);float q[3];uint16_t r[20];
  for(long at=0;fread(q,4,3,c)==3&&fread(r,2,20,g)==20;at++){uint64_t z=mix64(at*7919ull+mix64(0xa5c+p));if(z%every||q[0]<(late?8:lost?11:14)||(lost&&q[0]>30)||(late&&q[0]>21)||q[0]!=(int)q[0])continue;int n=q[0]-1,drawn=(z>>20)%7;Board x={0};for(int y=0;y<20;y++)x.rows[y]=r[y];columns(&x);if(dead(&x,n+1))continue;boards++;
   int open=!edge(&x,0)||!edge(&x,9);int found=0;float worst=0;Board bad;float badly=0;
   for(int k=0;k<7;k++){Board a[MAXC];float u[MAXC],top=0;int m=choices(&x,k,a),shut=-1,best=-1;for(int i=0;i<m;i++){u[i]=dead(a+i,n)?0:ask(4,a+i,n);looked++;if(u[i]>top)top=u[i];}
    if(top<least)continue;if(draw){if(k==drawn){int c=0;for(int i=0;i<m;i++)c+=u[i]>=least;int j=(mix64(z+77)>>33)%c;for(int i=0;i<m;i++)if(u[i]>=least&&!j--)found=!late||!provenLost(a[i].rows,n),bad=a[i],badly=u[i];}continue;}if(lost){for(int i=0;i<m&&!found;i++)if(u[i]>=.003f&&mix64(z+k*100+i)%lost==0){proved++;if(provenLost(a[i].rows,n))found=1,bad=a[i],badly=u[i];}continue;}
    for(int i=0;i<m;i++){int closes=open&&edge(a+i,0)&&edge(a+i,9);if(closes&&(shut<0||u[i]>u[shut]))shut=i;if(!closes&&(best<0||u[i]>u[best]))best=i;
     if(u[i]>=.003f){Board t;mirror(a+i,&t);capped=0;float v=fmaxf(says(a+i,n,&judge,&judged),says(&t,n,&judge,&judged));if(u[i]>=5*v){double by=(mix64(z+k*100+i)>>11)*0x1p-53;if(!found++||by<worst)worst=by,bad=a[i],badly=u[i];}}}
    if(k==drawn&&keep&&(z>>40)%keep==0){int at_[4],t=0;for(;t<4;t++){int i=-1;for(int j=0;j<m;j++){int had=0;for(int l=0;l<t;l++)had|=at_[l]==j;if(!had&&(i<0||u[j]>u[i]))i=j;}if(i<0||u[i]<.7f*top)break;at_[t]=i;}if(t>1){group++;wrote[0]++;for(int l=0;l<t;l++)put(a+at_[l],n,0,open&&edge(a+at_[l],0)&&edge(a+at_[l],9),u[at_[l]]);}}
    if(n>=40&&shuts&&mix64(z+k)%shuts==0&&shut>=0&&best>=0&&u[shut]>=.3f*top){group++;wrote[1]++;put(a+best,n,1,0,u[best]);put(a+shut,n,1,1,u[shut]);}}
   if(found){group++;wrote[2]++;put(&bad,n,late?3:2,0,badly);}}
  fclose(c);fclose(g);}
 if(lost||late){float no[2]={0};char s[500];for(int m=0;m<2;m++){snprintf(s,500,"%.*s.%c",(int)strlen(argv[6])-5,argv[6],"EC"[m]);FILE*z=fopen(s,"wb");assert(z);for(long i=0;i<wrote[2];i++)fwrite(no,4,2,z);fclose(z);}if(lost)fprintf(stderr,"%ld asked of the proof\n",proved);}
 fprintf(stderr,"%ld boards, %ld landings looked at: %ld rivals, %ld closing, %ld doubted\n",boards,looked,wrote[0],wrote[1],wrote[2]);return fclose(out);}
