// Optimize over all linear extensions of the order shared by two
// topological routes. Their common runs can be treated as single jobs.
// A step removes one minimal job and releases new minima through cover
// relations. The emitted set determines both the time and the bill's
// prefix output, so the DP keeps one value per possible next job.
struct JointOrder{
 using U=uint64_t;
 static constexpr int H=1<<19,K=232000,L=1400000;
 static constexpr double bad=-1e18;
 struct Cell{U key;int first,n;};
 struct Arc{double f;int job,next;};
 Cell pool[K];
 Arc path[L];
 int table[H],epoch[H],turn=0,count=0,room=0,cap=K;
 int a[505],e[505],x[505],y[505],q[505],lowest[505],highest[505];
 int indeg[505],front[505],width;
 int16_t send[505][505],span[505];
 ll output[505],price[505];
 U hash[505];
 bool fail=false;
 double rate,slope;
 const vector<int>*base=nullptr;
 double edge(int a,int b)const{
  unsigned z=junction[a][b];
  return (z&524287)*slope-(z>>19)*.000002;
 }
 int visit(U key,int t,ll tokens){
  if(t==N)return 0;
  int j=unsigned(key)>>13;
  while(epoch[j]==turn){
   if(pool[table[j]].key==key)return table[j];
   j=(j+1)&(H-1);
  }
  if(count>=cap||room+width>=L){fail=true;return 0;}
  int id=count++,at=room,old=width;
  epoch[j]=turn;table[j]=id;
  pool[id]={key,at,width};room+=width;
  for(int i=0;i<old;i++){
   int u=front[i];
   auto&z=path[at+i];
   z={bad,u,-1};
   if(t<lowest[u]||t>highest[u])continue;
   front[i]=front[--width];
   for(int l=0;l<span[u];l++){
    int v=send[u][l];if(!--indeg[v])front[width++]=v;
   }
   int to=visit(key^hash[u],t+e[u]-a[u],tokens+output[u]);
   if(fail)return 0;
   for(int l=0;l<span[u];l++)++indeg[send[u][l]];
   width=old;front[old-1]=front[i];front[i]=u;
   int next=-1;
   double value=to?bad:0.;
   auto c=pool[to];
   for(int k=c.first;k<c.first+c.n;k++){
    auto&p=path[k];double f=p.f+edge(y[u],x[p.job]);
    if(f>value)value=f,next=k;
   }
   z.f=value-tokens*price[u]*rate;z.next=next;
  }
  return id;
 }
 int estimate=0;
 bool solve(State&s,const int16_t*other,bool blocks,int limit,double price0=1.){
  int pos[505],m=0;
  for(int i=0;i<N;i++)pos[other[i]]=i;
  for(int i=0;i<N;){
   int j=i+1;
   if(blocks)while(j<N&&pos[s.p[j]]==pos[s.p[j-1]]+1)++j;
   a[m]=i;e[m]=j;x[m]=s.p[i];y[m]=s.p[j-1];q[m]=pos[x[m]];
   lowest[m]=0;highest[m]=N-1;
   for(int l=i;l<j;l++){
    lowest[m]=max(lowest[m],lo[s.p[l]]-(l-i));
    highest[m]=min(highest[m],hi[s.p[l]]-(l-i));
   }
   output[m]=s.PO[j]-s.PO[i];price[m]=s.PP[j]-s.PP[i];
   ++m;i=j;
  }
  if(m<=1)return false;
  // Ideals correspond to decreasing subsequences of the position
  // permutation. Stop counting before the search exceeds its allocation.
  cap=min(K,limit);estimate=1;
  int tree[520]={};
  for(int i=0;i<m;++i){
   int v=1;
   for(int k=N-q[i]-1;k;k-=k&-k)v+=tree[k];
   estimate+=v;if(estimate>cap)return false;
   for(int k=N-q[i];k<=N;k+=k&-k)tree[k]+=v;
  }
  if(estimate<=m+1)return false;
  RNG r(3819173);
  width=0;
  for(int i=0;i<m;i++){
   indeg[i]=span[i]=0;hash[i]=r.next();
   int low=-1;
   for(int j=i-1;j>=0;j--)if(q[j]<q[i]&&q[j]>low){
    low=q[j];send[j][span[j]++]=i;++indeg[i];
    if(low+1==q[i])break;
   }
   if(!indeg[i])front[width++]=i;
  }
  slope=s.invQG*.001;rate=INV_B*price0;
  ++turn;fail=false;count=1;room=0;pool[0]={};
  int id=visit(0,0,0);
  if(fail||!id)return false;
  int k=-1;double high=bad/2;
  for(int t=pool[id].first;t<pool[id].first+pool[id].n;t++)
   if(path[t].f>high)k=t,high=path[t].f;
  vector<int>p;
  p.reserve(N);
  for(;k>=0;k=path[k].next){
   int i=path[k].job;
   p.insert(p.end(),s.p.begin()+a[i],s.p.begin()+e[i]);
   if((int)p.size()>N)return false;
  }
  if((int)p.size()!=N||!validOrder(p)||fullCost(p)>B||scoreF(p)<=s.F()+1e-12)return false;
  s.init(p);return true;
 }
} jointOrder;
