// The pieces of src/goals.c's and src/tenplay.c's game g, as far as no ending changes them.
static double dealUniform(uint32_t *s){*s+=0x6D2B79F5u;uint32_t a=*s,t=(a^a>>15)*(1|a);t=(t+(t^t>>7)*(61|t))^t;return (t^t>>14)/4294967296.;}
static void dealGame(int g,uint8_t *p,int n){uint64_t z=g+0x7e4ull;z=(z^z>>30)*0xbf58476d1ce4e5b9ull;z=(z^z>>27)*0x94d049bb133111ebull;uint32_t s=(uint32_t)(z^z>>31);for(int i=0;i<n;i++)p[i]=(uint8_t)(dealUniform(&s)*7);}
