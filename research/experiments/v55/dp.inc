static void frontierDP(State&s,double stop,int W){
 using U64=uint64_t;
 struct Node{double f;U64 mask;int last,from;};
 vector<Node>a{{0,0,-1,0}},b;
 vector<pair<short,short>>path(N*W);
 const int H=1<<20;
 static int seen[H],stamp[H],epoch;
 U64 active=0;
 int id[64];
 for(int k=0;k<N;k++){
  if(elapsed()>stop)return;
  U64 due=0,add=0,pre[64]={};
  for(int u=0;u<N;u++)if(lo[u]==k){
   if(!~active)return;
   int i=__builtin_ctzll(~active);id[i]=u;
   add|=1ULL<<i;active|=1ULL<<i;
  }
  for(U64 t=active;t;t&=t-1){
   int i=__builtin_ctzll(t);
   if(hi[id[i]]==k)due|=1ULL<<i;
   for(U64 z=active;z;z&=z-1){
    int j=__builtin_ctzll(z);
    if(isAnc(id[j],id[i]))pre[i]|=1ULL<<j;
   }
  }
  b.clear();++epoch;
  for(int h=0;h<(int)a.size();h++){
   auto [f,m,x,r]=a[h];m|=add;
   U64 must=m&due;
   if(must&(must-1))continue;
   for(U64 z=must?must:m;z;z&=z-1){
    int i=__builtin_ctzll(z),u=id[i];
    if(m&pre[i])continue;
    U64 nm=m^(1ULL<<i);
    ll bill=0;
    for(U64 t=nm;t;t&=t-1){
     int v=id[__builtin_ctzll(t)];
     if(s.pos[v]<s.pos[u])bill+=O[u]*PIN[v]-O[v]*PIN[u];
    }
    double g=f+sv(x,u)*s.invQG-.002*rv(x,u)-bill*INV_B-bid[u]-(x<0?0:res[x]);
    U64 key=(nm*11995408973635179863ULL+u*7046029254386353131ULL)>>44;
    while(stamp[key]==epoch&&(b[seen[key]].mask!=nm||b[seen[key]].last!=u))key=(key+1)&(H-1);
    if(stamp[key]!=epoch){
     stamp[key]=epoch;seen[key]=b.size();b.push_back({g,nm,u,h});
    }else if(g>b[seen[key]].f)b[seen[key]]={g,nm,u,h};
   }
  }
  if(b.empty())return;
  if(b.size()>size_t(W)){
   nth_element(b.begin(),b.begin()+W,b.end(),[](auto&x,auto&y){return x.f>y.f;});
   b.resize(W);
  }
  for(int i=0;i<(int)b.size();i++)path[k*W+i]={b[i].last,b[i].from};
  active^=due;a.swap(b);
 }
 for(int i=0;i<(int)a.size();i++){
  auto p=s.p;
  for(int k=N-1,h=i;k>=0;k--){auto t=path[k*W+h];p[k]=t.first;h=t.second;}
  if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F())s.init(p);
 }
 offerBest(s);
}
