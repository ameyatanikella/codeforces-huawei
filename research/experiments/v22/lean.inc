static int choices[505][64],pick[25][64];
static uint64_t margin[505][505];
static double coinCost[4096];
static int history=4,focus=4,window=1,randomize=0,cap=6;
static inline void refresh(int u,int K){
 int n=min(K,PREFN[u]);
 for(int i=0;i<64;++i)choices[u][i]=n?PREF[u*24+pick[n][i]]:u;
}
static void prepare(int K){
 history=atoi(envs("HIST","4"));focus=atoi(envs("FOCUS","4"));window=atoi(envs("WINDOW","1"));cap=atoi(envs("CAP","6"));randomize=atoi(envs("RANDOM","2"));
 for(int i=0;i<4096;++i)coinCost[i]=-log((i+.5)/4096.);
 for(int n=1;n<=K;++n){
  double p=0;int j=0;
  for(int i=0;i<n;++i){
   for(int l=i+1;l<=n;++l)p+=1./(l*n);
   while(j<64&&j+.5<64*p)pick[n][j++]=i;
  }
 }
 for(int i=0;i<N;++i){
  refresh(i,K);
  for(int j=0;j<N;++j){
   uint32_t w=sr(i,j);
   margin[i][j]=(w&131071)+((w>>17)<<20);
  }
 }
}
// Unsigned modular arithmetic. Low 20 bits contain the signed gain change.
// Bias before shifting so a borrow in gain can never spill into risk.
static inline bool chooseFast(const State&s,RNG&rng,Move&m){
 uint64_t r=rng.next();
 int u=int(((r&0xffffffff)*N)>>32);
 if(int((r>>32)&15)<focus&&BADN)u=BADA[((r>>46)*BADN)>>18];
 int i=s.pos[u]+1,e=choices[u][(r>>36)&63];
 int q=int((r>>42)&15);
 if(q<history&&recent.count==16){
  e=recent.next[u][(r>>52)&15];if(e<0)return false;
 }else if(q>=16-randomize)e=int(((r>>46)*N)>>18);
 int v=e&65535,j=s.pos[v];
 if(i==j||i==j+1)return false;
 bool side=(e>>16)&&((r>>56)&3)?bool(e>>17):bool(r>>58&1);
 int d=1+((unsigned(r>>46)&1023)*cap>>10);
 if(((r>>59)&7)<3)d=side?coalFwd[v]:coalBwd[u];
 bool lt=i<j;
 if(window){
  int a=side?v:u,h=side?i-!lt:j-lt;
  if(h<lo[a]-8||h>hi[a]+8)return false;
 }
 int t=side?j+d:i-d;
 int a=m.a=lt?max(0,min(i,t)):j,b=m.b=lt?(side?j:i):max(j+1,min(i-1,t)),c=lt?min(N,max(j,t)):i;
 m.c=c-1;
 int x=a?s.p[a-1]:N,y=s.p[b-1],z=s.p[c-1],A=s.p[a],B0=s.p[b],C=c==N?N:s.p[c];
 uint64_t sum=524288u+margin[x][B0]+margin[y][C]+margin[z][A]-margin[x][A]-margin[y][B0]-margin[z][C];
 m.dGi=int(sum&1048575)-524288;
 m.dEi=int((sum>>20)&8191)-int(((sum>>32)&1)<<13);
 m.dC=(s.PO[c]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[c]-s.PP[b])*(s.PO[b]-s.PO[a]);
 return true;
}
