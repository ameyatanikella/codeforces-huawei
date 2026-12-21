// Rank possible directed two-edge bridges at a moving gap. The cost of detaching
// a fragment and both new endpoint contacts matter even for long fragments.
static unsigned bridge[505][16],nb[505];
static int bw,bl;static double recv,deleteW,reachW;
static unsigned short ee[505][505];
static void refreshBridges(const State&s,int u){
 int a=s.pos[u]+1,h=s.at(a),n=0;
 if(h<0){nb[u]=0;return;}
 int val[12];unsigned *tab=bridge[u];
 for(int z=0;z<min(PREFN[u],bw);++z){
  int v=PREF[u*24+z]&65535,b=s.pos[v];
  if(b==a||!b||lo[v]>a+6||hi[v]<a-bl-6)continue;
  int p=s.p[b-1];
  int end=b<a?min(a-1,b+bl):min(N-1,b+bl);
  int base=ee[u][v]-int(recv*ee[p][v])-int(reachW*abs(a-b)*32000/N);
  for(int t=b+1;t<=end;t++){
   int w=s.p[t-1],j=s.p[t];
   int key=base+ee[w][h]+int(deleteW*ee[p][j]-recv*ee[w][j])-int(100*(t-b));
   if(n>=12&&key<=val[11])continue;
   int q=min(11,n);
   while(q&&key>val[q-1])val[q]=val[q-1],tab[q]=tab[q-1],--q;
   val[q]=key;tab[q]=v|((t-b)<<16);n=min(n+1,12);
  }
 }
 nb[u]=n;
}
static inline bool bridgeMove(const State&s,RNG&r,Move&m){
 uint64_t x=r.next();
 int u=int(((x>>32)*N)>>32);
 if((x&3)==0&&BADN)u=BADA[((x>>2&65535)*BADN)>>16];
 if(!nb[u])return false;
 unsigned k=1+((x>>19&4095)*nb[u]>>12);
 unsigned e=bridge[u][((x>>9&1023)*k)>>10];
 int a=s.pos[u]+1,b=s.pos[e&65535],c=b+(e>>16);
 if(c>N||a>=b&&a<=c)return false;
 if(a<b)m.a=a,m.b=b,m.c=c-1;
 else m.a=b,m.b=c,m.c=a-1;
 deltaBlock(s,m);
 return true;
}
