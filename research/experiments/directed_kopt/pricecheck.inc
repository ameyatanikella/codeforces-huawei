// Independent forced-link one-tree verifier via Kruskal, not the production Prim/path-max logic.
static int checkNear(){
 vector<int> p(N);for(int&v:p)v=readInt()-1;
 if(!validOrder(p))abort();
 State s;s.init(p);
 static Near q;
 double t=elapsed();q.build(s,17,.51,.15);double sec=elapsed()-t;
 double w=q.tree(false);
 int n=0;double hi=0,b=0;
 struct E{int u,v;double c;};
 vector<E> e;
 double start=1e8,end=1e8,off=0;
 for(int i=0;i<N;i++){
  start=min(start,q.price(N,i));end=min(end,q.price(i,N));off+=q.pi[i]+q.mu[i];
  if(q.cost[i][s.at(s.pos[i]+1)<0?N:s.at(s.pos[i]+1)]>1e6)abort();
  for(int j=i+1;j<N;j++)e.push_back({i,j,min(q.price(i,j),q.price(j,i))});
  for(auto l:{&q.next[i],&q.prev[i]}){
   if(!l->m)abort();
   for(int k=1;k<l->m;k++)if(l->val[k]<l->val[k-1])abort();
  }
 }
 sort(e.begin(),e.end(),[](E a,E b){return a.c<b.c;});
 auto fit=[&](int u,int v){
  int r[505],cnt=0;iota(r,r+N,0);
  auto root=[&](int a){while(r[a]!=a)a=r[a]=r[r[a]];return a;};
  double cost=(u==N?q.price(u,v):start)+(v==N?q.price(u,v):end)-off;
  if(u<N&&v<N)r[u]=v,cnt++,cost+=q.price(u,v);
  for(auto c:e){
   if(cnt==N-1)break;
   int a=root(c.u),b=root(c.v);
   if(a!=b)r[a]=b,cnt++,cost+=c.c;
  }
  double err=abs(cost-w-q.gap[u][v]);
  if(err>5.e-5||q.gap[u][v]<0||cnt!=N-1)abort();
  hi=max(hi,err);n++;
 };
 RNG gen(5771+N);
 for(int h=0;h<160;h++){
  int i=gen.range(N+1),k=gen.range(q.next[i].m);
  fit(i,q.next[i].at[k]);
  int y=gen.range(N);
  if(q.cost[i][y]<1e6)fit(i,y);
 }
 fit(N,p[0]);fit(p.back(),N);
 for(int i=0;i+1<N;i++){
  int u=p[i],v=p[i+1];
  b+=q.cost[u][v];
 }
 if(w>b+1.e-4)abort();
 printf("%d %.12g %.6f %.7f\n",n,hi,sec,b-w);return 0;
}
