// The union of two directed paths, closed by a dummy depot, is the
// union of two perfect successor matchings. Their symmetric difference
// is a collection of disjoint alternating cycles. Flip whole components
// so every vertex retains one predecessor and one successor.
HX
struct Blend{
 int a[505],b[505],pr[505],who[505],seq[505],tag[505]{},epoch=0;
 int k,count,calls=0,chose=0,matched=0,lim=10;
 double high=0.;long long tries=0;
 int out[505];
 using U=uint64_t;
 bool use(State&s,const int16_t*perm,double stop,RNG&rng){
  ++calls;int x=N,y=N;k=0;
  for(int i=0;i<N;i++){
   int p=s.p[i],q=perm[i];a[x]=p;b[y]=q;pr[p]=x;x=p;y=q;
  }
  a[x]=b[y]=N;pr[N]=x;
  fill_n(who,N+1,63);
  int sizes[252]{};
  for(int i=0;i<=N;i++){
   if(a[i]==b[i]||who[i]!=63)continue;
   if(k==62)return false;
   int j=i;
   do{++sizes[k];who[j]=k;j=pr[b[j]];}while(j!=i);
   ++k;
  }
  if(k<2)return false;
  ++matched;
  high=s.F();
  auto child=[&](U mask){
   ++tries;++epoch;
   int x=N;ll cost=anchorCost,z=0,gi=0,ei=0;
   for(int i=0;i<N;i++){
    int y=((mask>>who[x])&1)?b[x]:a[x];
    if(y==N||i<lo[y]||i>hi[y])return;
    for(int t:pred[y])if(tag[t]!=epoch)return;
    tag[y]=epoch;seq[i]=y;
    cost+=PIN[y]*z;z+=O[y];
    unsigned q=junction[x][y];
    gi+=q&524287;ei+=q>>19;
    x=y;
   }
   if(cost>B)return;
   double f=logq(gi*.001)-cost*INV_B-ei*2.e-6;
   if(f>high+1.e-12)high=f,copy_n(seq,N,out);
  };
  U all=(U(1)<<k)-1;
  if(k<=lim){
   for(U t=1;t<all;t++)child(t);
  }else{
   U major=0;
   for(int i=0;i<k;i++){
    child(U(1)<<i);child(all^(U(1)<<i));
    if(sizes[i]>=10)major|=U(1)<<i;
   }
   for(int t=0;t<min(1<<lim,500);t++){
    U u=rng.next()&all;
    if(t&1)u&=~major;
    child(u);
   }
  }
  if(high>s.F()+1.e-12){
   vector<int>p(out,out+N);
   if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12){
    s.init(p);offerBest(s);++chose;return true;
   }
  }
  return false;
 }
} blend0;
LX
