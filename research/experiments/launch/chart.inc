// Parse an interval as a binary tree of adjacent ranges. Every split
// permits concatenation in either direction if dependencies allow it.
// A subtree exposes only its two end jobs and the interval of legal
// starting positions. The token charge between two children is independent
// of the internal permutations, so we store only the excess over the input.
struct Parse{
 static constexpr int K=10,M=38;
 struct Node{
  int a,b,l,h;
  double key,f;
  Node *x,*y;
 };
 struct Cell{
  Node p[K];int n;
  void put(Node u,int width){
   int z=0;
   while(z<n&&(p[z].a!=u.a||p[z].b!=u.b))++z;
   if(z<n){if(p[z].key>=u.key)return;}
   else if(n==width){if(p[n-1].key>=u.key)return;--z;}
   else ++n;
   while(z&&p[z-1].key<u.key)p[z]=p[z-1],--z;
   p[z]=u;
  }
 } chart[M][M];
 int edgeLow[M],perm[505],split[M],jobs[M],z0,z1,head,tail,total=0,applied=0,rounds=0;
 double left[M],right[M],slope,sc,noise,price,prior;
 int width;
 void unpack(const Node&q,int&k){
  if(!q.x){perm[k++]=q.a;return;}
  unpack(*q.x,k);unpack(*q.y,k);
 }
 double link(int x,int y){
  return sv(x,y)*slope-.002*rv(x,y);
 }
 void join(Cell&v,Cell&x,Cell&y,int l,int h,int len,double cost,RNG&r,bool top){
  for(int i=0;i<x.n;i++){
   auto&a=x.p[i];
   if(a.h<l||a.l>h)continue;
   for(int j=0;j<y.n;j++){
    auto&b=y.p[j];
    int mn=max(a.l,b.l-len),mx=min(a.h,b.h-len);
    if(mn>mx||mn>h||mx<l)continue;
    double f=a.f+b.f+link(a.b,b.a)-cost;
    double weight=top?link(head,a.a)+link(b.b,tail):prior*(bid[a.a]+res[b.b]);
    double rank=f+weight+(noise?r.uni()*noise:0.);
    if(v.n<width||rank>v.p[v.n-1].key)v.put({a.a,b.b,mn,mx,rank,f,&a,&b},width);
   }
  }
 }
 bool parse(State&s,int base,int n,RNG&r){
  if(n<3)return false;
  head=s.at(base-1);tail=s.at(base+n);slope=s.invQG;
  double old=0.;
  for(int i=0;i<n;i++){
   int t=base+i,u=s.p[t];auto&c=chart[i][i+1];
   c.n=1;c.p[0]={u,u,lo[u],hi[u],0.,0.,nullptr,nullptr};
   edgeLow[i]=INT32_MAX;for(int z:succ[u])edgeLow[i]=min(edgeLow[i],s.pos[z]);
   old+=link(s.at(t-1),u);
  }
  old+=link(s.p[base+n-1],tail);
  for(int d=2;d<=n;d++)for(int a=0;a+d<=n;a++){
   int b=a+d;Cell&out=chart[a][b];out.n=0;
   int stop=N+1;
   for(int k=a+1;k<b;k++){
    stop=min(stop,edgeLow[k-1]);
    Cell&x=chart[a][k];Cell&y=chart[k][b];
    if(!x.n||!y.n)continue;
    join(out,x,y,base,base+n-d,k-a,0.,r,d==n);
    if(stop<base+b)continue;
    int i=base+a,j=base+k,e=base+b;
    ll cost=(s.PO[e]-s.PO[j])*(s.PP[j]-s.PP[i])-(s.PP[e]-s.PP[j])*(s.PO[j]-s.PO[i]);
    join(out,y,x,base,base+n-d,b-k,cost*(price*INV_B),r,d==n);
   }
  }
  ++total;auto&out=chart[0][n];
  if(!out.n)return false;
  Node&last=out.p[0];
  if(last.key<=old+1.e-13)return false;
  int pos=0;unpack(last,pos);if(equal(perm,perm+pos,s.p.data()+base))return false;
  auto order=s.p;copy_n(perm,pos,order.data()+base);
  if(getenv("VERIFY")&&(!validOrder(order)||pos!=n))abort();
  if(fullCost(order)>B)return false;
  if(!noise&&price==1.&&scoreF(order)<=s.F()+1.e-13)return false;
  s.init(order);++applied;offerBest(s);return true;
 }
 void build(State&s,RNG&r,double end){
  int n=min({atoi(envs("SPAN","14")),N,M-1});
  width=clamp(atoi(envs("CAP","4")),1,K);
  sc=.001+38./QG_EST;
  prior=atof(envs("DUAL",".72"));
  double amount=atof(envs("CHAOS",".12"));
  int count=atoi(envs("STEPS","1000"));
  if(n<3)return;
  State t=s;
  while(rounds<count&&elapsed()<end){
   noise=rounds%4==2?amount*sc:0.;
   price=noise?1.22:1.;
   for(int a=-r.range(n);a<N&&elapsed()<end;a+=n)
    parse(t,max(0,a),min(N,a+n)-max(a,0),r);
   if(++rounds%8==0)t=BEST;
  }
  if(!BEST.p.empty())s=BEST;
 }
} parser;
