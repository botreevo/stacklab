// Counts out the end of a ten with two or three Tetrises to make, up to a limit of boards. For tenplay.c (COUNT), tenexact.c and tencount.c. The rule in fours() is explained in tenexact.c
typedef struct{uint64_t a,b;float v;}Seen;static Seen*seen;static uint64_t seenMask,used;
static uint64_t most;static int over;
// The boards piece q makes of the twelve lowest rows r (r[0] the bottom, bit 9 the left), none higher than H=4m, with no row filled or a Tetris (made). As land2 in app-luck/ten-luck.js
typedef struct{uint16_t r[12];int made;}Low;
static int lands(const uint16_t*r,int q,int H,Low*out){
 int T=FIRST[q*4+3]+1,k=0;uint32_t w[24],fit[4][18],reach[4][18];for(int y=-4;y<H+4;y++)w[y+4]=y<0?0xffff:y<H?r[y]<<3|0xE007:0xE007; // three walls on each side
 for(int t=0;t<T;t++){int g=GRIDS[q*4+t];for(int R=0;R<H+4;R++){uint32_t bad=0;for(int i=0;i<4;i++){int s=g>>(12-4*i)&15;uint32_t line=w[H+7-R-i];for(int c=0;c<4;c++)if(s>>c&1)bad|=line>>c;}fit[t][R]=~bad&0x1fff;}fit[t][H+4]=0;}
 for(int R=0;R<H+4;R++){
  for(int t=0;t<T;t++)reach[t][R]=R?fit[t][R]&reach[t][R-1]:fit[t][0];
  for(int more=1;more;){more=0;for(int t=0;t<T;t++){uint32_t F=fit[t][R],a=reach[t][R],was=a,b;if(T>1)a|=(reach[(t+1)%T][R]|reach[(t+T-1)%T][R])&F;do{b=a;a|=(a<<1|a>>1)&F;}while(a!=b);if(a!=was)reach[t][R]=a,more=1;}}
  for(int t=0;t<T;t++)for(uint32_t e=reach[t][R]&~fit[t][R+1];e;e&=e-1){
   int c=__builtin_ctz(e),g=GRIDS[q*4+t],ok=1,full=0;Low*o=out+k;memcpy(o->r,r,24);
   for(int i=0;i<4;i++){int s=g>>(12-4*i)&15,y=H+3-R-i;if(!s)continue;if(y>=H){ok=0;break;}o->r[y]|=s<<c>>3;full+=o->r[y]==1023;}
   if(!ok||(full&&full!=4))continue;o->made=full>0;if(full){int z=0;for(int y=0;y<12;y++)if(o->r[y]!=1023)o->r[z++]=o->r[y];while(z<12)o->r[z++]=0;}k++;
  }}
 return k;}
// Can 4m rows still be filled with m upright I pieces, each finishing four rows that touch by then, and pieces of four for the rest? If not, no m Tetrises.
// Every other piece lies within one empty area, where rows are neighbours (by) if they touch now or once some of those fours are gone. e: the cells still empty, bottom row first. at: the rows left
static int regions(const int*e,const int*by,int h){
 int left[12],any=0;for(int y=0;y<h;y++)any|=left[y]=e[y];
 for(int y=0;any;){while(y<h&&!left[y])y++;if(y==h)break;int p[12]={0},todo=1<<y,c=0;p[y]=left[y]&-left[y];
  while(todo){int i=__builtin_ctz(todo);todo&=todo-1;int t=p[i];for(int b=0;b!=t;){b=t;t|=(t<<1|t>>1)&left[i];}p[i]=t;for(int u=by[i]&~(1<<i);u;u&=u-1){int j=__builtin_ctz(u),more=t&left[j]&~p[j];if(more)p[j]|=more,todo|=1<<j;}}
  for(int i=y;i<h;i++)c+=__builtin_popcount(p[i]),left[i]&=~p[i];if(c&3)return 0;}
 return 1;}
static int wells(int*e,int*by,int*at,int m,int h){
 if(!m)return regions(e,by,h);
 for(int k=0;k<=4*m-4;k++){int a=e[at[k]]&e[at[k+1]]&e[at[k+2]]&e[at[k+3]];if(!a)continue;
  int rest[12];for(int i=0,j=0;i<4*m;i++)if(i<k||i>k+3)rest[j++]=at[i];int x=k?at[k-1]:-1,y=k<4*m-4?at[k+4]:-1,bx=0,b2=0;if(x>=0&&y>=0){bx=by[x];b2=by[y];by[x]|=1<<y;by[y]|=1<<x;}
  int ok=0;for(;a&&!ok;a&=a-1){int w=a&-a;for(int i=0;i<4;i++)e[at[k+i]]&=~w;ok=wells(e,by,rest,m-1,h);for(int i=0;i<4;i++)e[at[k+i]]|=w;}
  if(x>=0&&y>=0)by[x]=bx,by[y]=b2;if(ok)return 1;}
 return 0;}
// the exact chance with n to come and m Tetrises to make, the last piece an I and the others even. Once more than `most` boards are tried, over is set and it means nothing
static double low(const uint16_t*r,int n,int m){

#ifdef TEN_SOLVES
 if(m==1&&!over){uint16_t b[20]={0};for(int y=0;y<4;y++)b[19-y]=r[y];return tenSolves(b,n);}
#endif
 if(over||m>n)return 0;if(m==1){uint64_t k=(uint64_t)n<<40;for(int y=0;y<4;y++)k|=(uint64_t)r[y]<<(10*y);assert(n<=10);for(uint64_t at=tenHash(k)&tenMask;tenKeys[at];at=(at+1)&tenMask)if(tenKeys[at]==k)return tenValues[at];return 0;}
 {int e[12],by[12],at[12];for(int y=0;y<4*m;y++)e[y]=~r[y]&1023,by[y]=1<<y|(y?1<<(y-1):0)|(y<4*m-1?1<<(y+1):0),at[y]=y;if(!wells(e,by,at,m,4*m))return 0;}
 uint64_t a=(uint64_t)n<<60,c=0;for(int i=0;i<6;i++)a|=(uint64_t)r[i]<<10*i,c|=(uint64_t)r[i+6]<<10*i;
 uint64_t at=tenHash(a^tenHash(c+1))&seenMask;while(seen[at].a){if(seen[at].a==a&&seen[at].b==c)return seen[at].v;at=(at+1)&seenMask;}
 if(used>=most){over=1;return 0;}
 double s=0;for(int q=0;q<7;q++){Low l[256];int k=lands(r,q,4*m,l);double top=0;for(int j=0;j<k&&!over;j++){double u=low(l[j].r,n-1,m-l[j].made);if(u>top)top=u;}s+=top;}
 if(over)return 0;at=tenHash(a^tenHash(c+1))&seenMask;while(seen[at].a)at=(at+1)&seenMask;seen[at]=(Seen){a,c,s/7};used++;return s/7;
}
static double tally(const Board*b,int n){
 float v;if(over)return 0;if(tenKnown(b,n,&v))return v;int cells=4*n;uint16_t r[12];for(int i=0;i<20;i++)cells+=__builtin_popcount(b->rows[i]);for(int y=0;y<12;y++)r[y]=b->rows[19-y];
 assert(cells<=120);return low(r,n,cells/40);}
static void countUpTo(int bits,uint64_t limit){seenMask=(1ull<<bits)-1;most=limit;assert(most<seenMask*3/4);free(seen);seen=calloc(seenMask+1,sizeof*seen);assert(seen);}
static void countAfresh(void){memset(seen,0,(seenMask+1)*sizeof*seen);used=0;over=0;}
// every landing's chance with n to come, to u if it's given. The best one's, or -1 if they can't all be counted. With 9 to come only if there's more than one Tetris to make before the landing
static int countFrom=9;
static double counted(const Board*a,int m,int n,float*u){
 if(n>countFrom||m<1)return -1;int cells=0;for(int j=0;j<m;j++)if(!a[j].finished){int c=4*n;for(int i=0;i<20;i++)c+=__builtin_popcount(a[j].rows[i]);if(c>cells)cells=c;}
 if(cells>120||(n>8&&cells==40))return -1; // four or more to make, or one
 countAfresh();double top=0,v[MAXC];for(int j=0;j<m&&!over;j++){v[j]=a[j].finished?0:tally(a+j,n);if(v[j]>top)top=v[j];}
 if(over)return -1;if(u)for(int j=0;j<m;j++)u[j]=v[j];return top;}
