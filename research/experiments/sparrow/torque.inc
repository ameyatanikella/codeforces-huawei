// Relative token charge of a job at the moment of a proposed join,
// compared with coherent insertions into recent prefixes.
struct Torque{
 OPTIONS
 ll low[505];bool reversed=false;
 void update(const State&s){
  if(!mode)return;
  reversed=mirrored;
  UPDATE
  for(int u=0;u<N;u++){
   int left=lo[u],right=hi[u]+1;
   if(!(mode&32)){
    for(int x:pred[u])left=max(left,s.pos[x]+1);
    for(int x:succ[u])right=min(right,s.pos[x]);
   }
   auto bill=[&](int k){return PIN[u]*s.PO[k]-O[u]*s.PP[k];};
   ll val=bill(s.pos[u]);
   for(int k=left;k<=right;k++)val=min(val,bill(k));
   low[u]=val;
   LOWCHECK
  }
 }
 double stress(int x,int y,ll length,ll price)const{
  // The same prefix (after x, before y) works for both endpoints
  // because each self term is exactly zero.
  if(x==N||y==N||!mode)return 0.;
  ll a=max(0LL,PIN[x]*length-O[x]*price-low[x]);
  ll b=max(0LL,PIN[y]*length-O[y]*price-low[y]);
  ll r=mode&64?min(a,b):mode&128?a+b:max(a,b);
  double v=clamp(r*INV_B,0.,scal*(mode&256?.8:.46));
  return (mode&8?.75:mode&16?.18:.39)*v;
 }
 double hypothetical(const State&s,int a,int b,int c,int k,int x,int y){
  int at=k==a?a:k==b?c:b;
  ll l=s.PO[at],p=s.PP[at];
  if(k==c){
   l=s.PO[a]+s.PO[c]-l;
   p=s.PP[a]+s.PP[c]-p;
  }
  CHECK
  return stress(x,y,l,p);
 }
} torque;
