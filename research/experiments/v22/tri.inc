struct Tri {
 unsigned short u,v,code;
};
static Tri T[505][8];
static int TLEN[505];
static int KT,DT,NR,CM,BI;
static void triangle(const State&s,int u){
 int i=s.pos[u]+1;
 double key[8];int n=0;
 double scale=.001+40*s.invQG;
 for(int h=0;h<min(KT,PREFN[u]);++h){
  int v=PREF[u*24+h]&65535;
  int j=s.pos[v];
  if(i==j||i-1==j)continue;
  for(int dir=0;dir<2;dir++){
   int gap=i<j?(dir?N-j:i):i-j-1;
   int p=dir?v:u,where=dir?i-1+(i<=j):j-(i<=j);
   int win=max(0,max(lo[p]-where,where-hi[p]));
   if(win>8)continue;
   int a=min(i,j),c=max(i,j);
   for(int d=1;d<=min(gap,DT);d++){
    int k=dir?j+d:i-d;
    Move m;m.a=min(a,k);m.b=clamp(k,a,c);m.c=max(c,k)-1;
    int p=s.p[dir?j+d-1:i-d];
    int q=dir?where+d-1:where+1-d;
    if(max(lo[p]-q,q-hi[p])>8)break;
    deltaBlock(s,m);
    double w=m.dGi*.001*s.invQG-.000002*m.dEi-m.dC*INV_B-.08*scale*win;
    if(n>=NR&&w<=key[n-1])continue;
    if(CM&&!precedenceBlock(s,m))continue;
    int r=min(n,NR-1);
    while(r&&key[r-1]<w){T[u][r]=T[u][r-1];key[r]=key[r-1];--r;}
    key[r]=w;T[u][r]={static_cast<unsigned short>(u),static_cast<unsigned short>(v),static_cast<unsigned short>(2*d+dir)};
    n=min(n+1,NR);
   }
  }
 }
 TLEN[u]=n;
}
static inline bool tryTri(const State&s,RNG&rng,Move&m){
 uint64_t z=rng.next();
 int u=int(((z&0xffffffff)*N)>>32);
 if(BADN&&(z&7)<2)u=BADA[(((z>>32)&65535)*BADN)>>16];
 int n=TLEN[u];if(!n)return false;
 auto t=T[u][((z>>48)*n)>>16];
 int i=s.pos[u]+1,j=s.pos[t.v];
 if(i==j||i-1==j)return false;
 int k=t.code&1?j+(t.code>>1):i-(t.code>>1);
 if(k<0||k>N||(i>j&&(k<=j||k>=i)))return false;
 int a=min(i,j),c=max(i,j);
 m.a=min(a,k);m.b=clamp(k,a,c);m.c=max(c,k)-1;
 deltaBlock(s,m);return true;
}
