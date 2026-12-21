// Rotating three cuts i -> j -> k -> i. Once i and j are fixed, the
// cost change for every valid k is the same linear form on prefix sums.
static double coins[4096];
static int multiK,nShift,rough;
static inline bool fan(const State&s,RNG&r,Move&m,double invT,double price,double slack,double&carry){
 uint64_t a=r.next(),b=r.next();
 int u=int((uint64_t(uint32_t(a))*N)>>32);
 if(!(a&3)&&BADN)u=BADA[((a>>16&65535)*BADN)>>16];
 int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;
 if(!(a>>47&3)&&recent.count>=4){
  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;
  e=v;
 }
 int j=s.pos[v];if(i==j||i-1==j)return false;
 bool side=e>>16&&(a>>40&3)?bool(e>>17):bool(a>>42&1);
 if(side?WindowPenalty::distance(v,i-(i>j))>8:WindowPenalty::distance(u,j-(i<=j))>8)return false;
 int x=i==N?N:s.p[i],y=!j?N:s.p[j-1];
 ll q=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
 double P=INV_B*price*p,Q=INV_B*price*q;
 int gap=(a>>43&7)<3?(side?coalFwd[v]:coalBwd[u]):1+int(((a>>50)*nShift)>>14);
 int mn=i<j?(side?j+1:0):j+1,mx=i<j?(side?N:i-1):i-1;
 if(mn>mx)return false;
 int k=side?min(mx,j+gap):max(mn,i-gap);
 uint32_t l=junction[u][v],h=junction[u][x]+junction[y][v];
 const double scale=s.invQG*.001;
 double th=1/invT,best=0;
 int kept=-1;
 for(int t=0;t<multiK;t++){
  int w=k+(side?t:-t);
  if(w>mx||w<mn)w=side?mn+t-1:mx-t+1;
  if(w<mn||w>mx)break;
  int o=w?s.p[w-1]:N,d=w<N?s.p[w]:N;
  uint32_t ge=l+junction[y][d]+junction[o][x],old=h+junction[o][d];
  int dg=int(ge&524287)-int(old&524287),dr=int(ge>>19)-int(old>>19);
  double coin=coins[b&4095]*th;
  double z=slack+dg*scale-dr*2e-6-(s.PO[w]-s.PO[i])*P+(s.PP[w]-s.PP[i])*Q+coin;
  if(z>best){
   best=z;carry=coin;kept=w;m.dGi=dg;m.dEi=dr;
   if(!rough)break;
  }
  b>>=12;
 }
 if(kept<0)return false;
 k=kept;
 m.a=min({i,j,k});m.c=max({i,j,k})-1;m.b=i+j+k-m.a-m.c-1;
 m.dC=(s.PO[k]-s.PO[i])*p-(s.PP[k]-s.PP[i])*q;
 return true;
}
