/* Asks networks for endless play at a 40% Tetris rate (both.c) about given boards, for finding principles a person could use.
     guideask list BOARDS OUT                     every landing of each piece on each board, in the order `ask` answers in: int n, then n times Land
     guideask ask MODEL PRICE BOARDS OUT          for each: int n, then n times {worth at a glance, worth one piece ahead, log risk at a glance}, in Tetrises. A landing that ends the game: -1e9
     guideask value MODEL PRICE BOARDS OUT        three floats a board, whatever its piece: worth with the next piece not known (one ahead), points' share of it, log risk at a glance
     guideask play MODEL PRICE SEED PIECES SLIP EVERY OUT     boards from its own play: the piece and board at one move in EVERY, by a hash. SLIP: that share of moves go to any landing. Below 0: that share go where the simple player puts them, who only wants few covered gaps and a flat, low stack
     guideask roll MODEL PRICE BOARDS OUT PLAYOUTS PIECES SLIP SALT     plays on from each board (its piece already down). Boards with the same `group` meet the same pieces and, with SLIP, slip at the same moves.
                                                 for each board and playout: Roll
   BOARDS: Ask records. Build for the network's shape as tools/guide.sh does. */
#define TESTING
#include "both.c"
#undef TESTING
typedef struct{uint16_t rows[20];uint8_t piece,from;uint16_t spare;uint32_t group;}Ask;
typedef struct{uint16_t rows[20];int16_t grid,row,col;uint8_t lines,finished;}Land;
typedef struct{float soon;int16_t tetrises,lines,singles,died,at20,at50;uint16_t rows[20];}Roll; // soon: Tetrises, each later piece's counting .99 as much. died: after how many pieces, 0 if it didn't. at20, at50: Tetrises by then
static Board boardOf(const uint16_t*rows){Board b={0};for(int y=0;y<20;y++)for(int x=0;x<10;x++)if(rows[y]>>(9-x)&1)flip(&b,y,x);b.horizon=1;return b;}
static void rowsOf(const Board*b,uint16_t*r){for(int y=0;y<20;y++)r[y]=b->rows[y];}
// The simple player's landing: least of 8 x covered gaps + steps between neighbouring columns + a fifth of all heights
static Board simple(const Board*b,int q){Board c[MAXC],best=*b;int m=choices(b,q,c);double low=1e9;best.finished=1;for(int k=0;k<m;k++){if(c[k].finished)continue;int h[10],gaps=0,all=0,steps=0;for(int x=0;x<10;x++)h[x]=bitLength(c[k].cols[x]),all+=h[x],gaps+=h[x]-__builtin_popcount(c[k].cols[x]);for(int x=1;x<10;x++)steps+=abs(h[x]-h[x-1]);double v=8*gaps+steps+.2*all;if(v<low)low=v,best=c[k];}return best;}
static void model(const char*f,const char*p){setPrice(atof(p));initBasis();readNet(f,&s.target);build(&s.target,&slow);refresh();}
static Ask*asks(const char*f,long*n){FILE*g=fopen(f,"rb");assert(g);fseek(g,0,SEEK_END);*n=ftell(g)/sizeof(Ask);rewind(g);Ask*a=malloc(*n*sizeof*a);assert(fread(a,sizeof*a,*n,g)==(size_t)*n);fclose(g);return a;}
int main(int argc,char**argv){
 initTables();assert(argc>3);long n;
 if(!strcmp(argv[1],"list")){Ask*a=asks(argv[2],&n);FILE*f=fopen(argv[3],"wb");for(long i=0;i<n;i++){Board b=boardOf(a[i].rows);int g[MAXC],r[MAXC],c[MAXC],h[10];int32_t m=placements(&b,a[i].piece,g,r,c,h);Board to[MAXC];assert(choices(&b,a[i].piece,to)==m);fwrite(&m,4,1,f);for(int k=0;k<m;k++){Land l={.grid=g[k],.row=r[k],.col=c[k],.lines=to[k].linesCleared,.finished=to[k].finished};rowsOf(to+k,l.rows);fwrite(&l,sizeof l,1,f);}}return fclose(f);}
 if(!strcmp(argv[1],"ask")){model(argv[2],argv[3]);Ask*a=asks(argv[4],&n);FILE*f=fopen(argv[5],"wb");for(long i=0;i<n;i++){Board b=boardOf(a[i].rows),c[MAXC];Base base;Cache k;ready(&b,&s.target,&slow,&base,&k);int32_t m=choices(&b,a[i].piece,c);fwrite(&m,4,1,f);
   for(int j=0;j<m;j++){float o[3]={-1e9f,-1e9f,0};if(!c[j].finished){float risk,q=bothAt(&base,c+j,&s.target,&slow,&risk);o[0]=(c[j].score-b.score+1000.*q-price*exp(risk))/1200;c[j].horizon=1;o[1]=(c[j].score-b.score+aheadBoth(c+j,1))/1200;o[2]=risk;}fwrite(o,4,3,f);}}return fclose(f);}
 if(!strcmp(argv[1],"value")){model(argv[2],argv[3]);Ask*a=asks(argv[4],&n);FILE*f=fopen(argv[5],"wb");for(long i=0;i<n;i++){Board b=boardOf(a[i].rows);Pair p=behind(&b,1);Base base;Cache k;ready(&b,&s.target,&slow,&base,&k);float risk;bothAt(&base,&b,&s.target,&slow,&risk);float o[3]={(1000*p.points-price*p.risk)/1200,p.points/1.2f,risk};fwrite(o,4,3,f);}return fclose(f);}
 if(!strcmp(argv[1],"play")){model(argv[2],argv[3]);ENDLESS(rng,atoi(argv[4]));LongPieces slips={mix64(atoi(argv[4])+0x51199ull)};double slip=atof(argv[6]);long most=atol(argv[5]),died=0,four=0,lines=0;int every=atoi(argv[7]);long col[10]={0};FILE*f=fopen(argv[8],"wb");Board b={0};b.horizon=1;
  for(long t=0;t<most;t++){int q=endlessPiece(&rng);uint64_t z=mix64((uint64_t)atoi(argv[4])*0x9e3779b97f4a7c15ull+t);if(z%every==0){Ask a={.piece=q,.group=t};rowsOf(&b,a.rows);fwrite(&a,sizeof a,1,f);}
   Board a;slips.state+=0x9e3779b97f4a7c15ull;uint64_t u=mix64(slips.state);if((u>>32)*0x1p-32<-slip)a=simple(&b,q);else if((u>>32)*0x1p-32<slip){Board c[MAXC];int m=choices(&b,q,c);if(!m){a=b;a.finished=1;}else a=c[(u&0xffffffff)*m>>32];}else{Base base;Cache k;ready(&b,&s.target,&slow,&base,&k);pick(&b,q,&s.target,&slow,&base,&a);}
   if(a.finished){died++;b=(Board){0};b.horizon=1;continue;}lines+=a.linesCleared;if(a.linesCleared==4){four++;for(int x=0;x<10;x++){int open=0;for(int y=0;y<20;y++)open+=__builtin_popcount(b.rows[y])==9&&!getCell(&b,y,x);if(open>=4){col[x]++;break;}}}b=a;b.linesCleared=b.score=b.tetrises=0;b.horizon=1;}
  printf("%s pieces %ld died %ld rate %.4f by column",argv[2],most,died,4.*four/lines);for(int x=0;x<10;x++)printf(" %.3f",(double)col[x]/four);puts("");return fclose(f);}
 if(!strcmp(argv[1],"roll")){model(argv[2],argv[3]);Ask*a=asks(argv[4],&n);FILE*f=fopen(argv[5],"wb");int games=atoi(argv[6]),far=atoi(argv[7]);double slip=atof(argv[8]);uint64_t salt=strtoull(argv[9],0,10);
  for(long i=0;i<n;i++)for(int g=0;g<games;g++){Board b=boardOf(a[i].rows);Roll o={0};double w=1;LongPieces rng={mix64(mix64(a[i].group+salt*0x9e3779b97f4a7c15ull)+g)};
   for(int t=1;t<=far;t++){w*=.99;int q=nextLongPiece(&rng);uint64_t u=mix64(rng.state+0x51199ull);Board to;if((u>>32)*0x1p-32<-slip)to=simple(&b,q);else if((u>>32)*0x1p-32<slip){Board c[MAXC];int m=choices(&b,q,c);if(!m){to=b;to.finished=1;}else to=c[(u&0xffffffff)*m>>32];}else{Base base;Cache k;ready(&b,&s.target,&slow,&base,&k);pick(&b,q,&s.target,&slow,&base,&to);}
    if(to.finished){o.died=t;break;}o.lines+=to.linesCleared;if(to.linesCleared==4)o.tetrises++,o.soon+=w;else o.singles+=to.linesCleared;b=to;b.linesCleared=b.score=b.tetrises=0;b.horizon=1;if(t==20)o.at20=o.tetrises;if(t==50)o.at50=o.tetrises;}
   if(!o.died)rowsOf(&b,o.rows);fwrite(&o,sizeof o,1,f);}return fclose(f);}
 return 2;}
