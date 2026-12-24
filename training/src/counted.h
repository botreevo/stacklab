// Counts out the end of a ten with two or three Tetrises to make, up to a limit of boards. For tenplay.c (COUNT), tenexact.c and tencount.c. The rule in fours() is explained in tenexact.c
typedef struct{uint64_t a,b;float v;}Seen;static Seen*seen;static uint64_t seenMask,used;
static int fours(const uint16_t*r){ // four rows, r[0] the lowest
 int all=~(r[0]|r[1]|r[2]|r[3])&1023;
 for(;all;all&=all-1){int w=all&-all,e[4],good=1;for(int i=0;i<4;i++)e[i]=~r[i]&1023&~w;
  while(good&&(e[0]|e[1]|e[2]|e[3])){int s[4]={0},i=0;while(!e[i])i++;s[i]=e[i]&-e[i];for(;;){int same=1;for(i=0;i<4;i++){int t=(s[i]|s[i]<<1|s[i]>>1|(i?s[i-1]:0)|(i<3?s[i+1]:0))&e[i];same&=t==s[i];s[i]=t;}if(same)break;}int c=0;for(i=0;i<4;i++)c+=__builtin_popcount(s[i]),e[i]&=~s[i];if(c&3)good=0;}
  if(good)return 1;}
 return 0;}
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
// the exact chance with n to come and m Tetrises to make, the last piece an I and the others even. Once more than `most` boards are tried, over is set and it means nothing
static double low(const uint16_t*r,int n,int m){
 if(over||m>n)return 0;if(m==1){uint64_t k=(uint64_t)n<<40;for(int y=0;y<4;y++)k|=(uint64_t)r[y]<<(10*y);assert(n<=tenDepth);for(uint64_t at=tenHash(k)&tenMask;tenKeys[at];at=(at+1)&tenMask)if(tenKeys[at]==k)return tenValues[at];return 0;}
 if(m==2&&__builtin_popcount(r[0])==9&&r[1]==r[0]&&r[2]==r[0]&&r[3]==r[0]&&!fours(r+4))return 0;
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
// every landing's chance with n to come, to u if it's given. The best one's, or -1 if they can't all be counted
static double counted(const Board*a,int m,int n,float*u){
 if(n>8||m<1)return -1;for(int j=0;j<m;j++)if(!a[j].finished){int c=4*n;for(int i=0;i<20;i++)c+=__builtin_popcount(a[j].rows[i]);if(c>120)return -1;} // four or more to make
 countAfresh();double top=0,v[MAXC];for(int j=0;j<m&&!over;j++){v[j]=a[j].finished?0:tally(a+j,n);if(v[j]>top)top=v[j];}
 if(over)return -1;if(u)for(int j=0;j<m;j++)u[j]=v[j];return top;}
