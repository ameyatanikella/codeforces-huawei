// From two topological orders, remove the first remaining job of either.
// A remaining set is the intersection of two suffixes and is determined
// by their two first jobs. Its length and total output are path independent.
// Enumerate only inversions and ties. Each column stores its most recent row.
struct PrefixPair{
 int plan=0;
 struct Mark{int job,parent;};
 struct Label{double value;int first,rec;};
 struct Set{Label a,b;int count;ll mass;};
 Mark path[255030];Set column[506];
 int before[505],after[505],prev[506],next[506],place[505];
 long calls=0,nodes=0,won=0,records=0,audit=0,novel=0,changed=0;
 double duration=0.;
 bool fuse(State&s,WindowPenalty&w,const int*other,double price,double pressure){
  ++calls;
  int count=0;
  for(int j=0;j<=N;j++){prev[j]=j-1;next[j]=j+1;if(j<N)place[other[j]]=j;}
  for(int i=0;i<N;i++){
   int j=place[s.p[i]],b=before[i]=prev[j],a=after[i]=next[j];
   if(b>=0)next[b]=a;
   prev[a]=b;
  }
  Label stop{0.,N,-1};
  column[N]={stop,stop,0,0};
  double scale=.001*s.invQG,bill=price*INV_B;
  bool rebate=(plan&32)&&relief.strength;
  auto link=[&](int a,int b){
   auto e=junction[a][b];
   return (e&524287)*scale-(e>>19)*.000002+(rebate?relief.rebate[a][b]:0.);
  };
  auto take=[&](int u,int slot,ll prior,const Set&d){
   double l=d.a.value+link(u,d.a.first),r=d.b.value+link(u,d.b.first);
   int p=(l>=r?d.a:d.b).rec;
   int distance=w.distance(u,slot);
   double f=distance>8?-1.e50:max(l,r)-double(prior*PIN[u])*bill-distance*w.multiplier[u]*pressure;
   path[count]={u,p};return Label{f,u,count++};
  };
  for(int i=N-1;i>=0;i--){
   int u=s.p[i],j=place[u],h=after[i];
   prev[h]=j;prev[j]=before[i];
   auto&tail=column[h];int left=tail.count+1;
   ll mass=tail.mass+O[u];
   auto one=take(u,N-left,s.PO[N]-mass,tail);
   column[j]={one,one,left,mass};
   for(int k=before[i];k>=0;k=prev[k]){
    int v=other[k];mass+=O[v];++left;
    ll prior=s.PO[N]-mass;
    auto byA=take(u,N-left,prior,column[k]);
    auto byB=take(v,N-left,prior,column[j]);
    column[k]={byA,byB,left,mass};
    j=k;
   }
  }
  nodes+=count;
  auto x=column[0].a,y=column[0].b;
  Label ans=x.value>=y.value?x:y;
  int pay=0,tail=N,different=0;
  vector<int>p;p.reserve(N);
  double delta=0;
  for(int i=0,t=ans.rec;i<N;++i){
   int v=path[t].job;
   int u=s.p[i];
   p.push_back(v);different+=v!=u;
   pay+=w.distance(v,i)*w.multiplier[v];
   delta+=link(tail,v)-link(i?s.p[i-1]:N,u);
   t=path[t].parent;tail=v;
  }
  if(plan&65536){
   ++audit;
   State ref;ref.init(p);int ia=0,ib=0;
   for(int i=0;i<N;i++){
    int v=p[i];
    if(ref.pos[v]!=i||w.distance(v,i)>8)abort();
    while(ia<N&&ref.pos[s.p[ia]]<i)ia++;
    while(ib<N&&ref.pos[other[ib]]<i)ib++;
    if(ia==N||ib==N||(v!=s.p[ia]&&v!=other[ib]))abort();
    for(int q:pred[v])if(ref.pos[q]>=i)abort();
   }
   double baseline=0;
   for(int i=0;i<N;i++)baseline+=link(i?s.p[i-1]:N,s.p[i])-bill*(s.PO[i]*PIN[s.p[i]]);
   if(count>N*N||abs(ans.value-baseline-delta+(ref.cost-s.cost)*bill+pay*pressure)>1.e-7||
    ans.value+1.e-8<baseline-pressure*w.total)abort();
   if(different&&!equal(p.begin(),p.end(),other))++novel;
  }
  if(!different)return false;
  State q;q.init(p);
  if(q.cost>B)return false;
  double prior=BEST_F;if(!pay)offerBest(q);records+=BEST_F>prior+1.e-12;
  if(q.F()-s.F()-(q.cost-s.cost)*(price-1.)*INV_B<=pressure*(pay-w.total)+1.e-13)return false;
  ++won;changed+=different;
  s=q;w.init(s);w.total=pay;
  if(pay)for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  tide.record(s);
  return true;
 }
 bool draw(State&s,WindowPenalty&w,RNG&r,double price,double pressure){
  double start=elapsed();
  int p[505];
  if(!net.n||(plan&1)||(!(plan&2)&&r.range(3)==0)){
   if(BEST.p.empty())return false;
   copy_n(BEST.p.data(),N,p);
  }else{
   int span=min(net.n,plan&4?net.n:plan&8?95:813);
   copy_n(net.p[net.n-1-r.range(span)],N,p);
  }
  bool ok=fuse(s,w,p,price,pressure);
  duration+=elapsed()-start;
  return ok;
 }
} pairPrefix;
