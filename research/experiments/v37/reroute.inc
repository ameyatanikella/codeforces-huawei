// Change the destinations at k distinct cuts of one route in cyclic
// order. A sequence of cut choices is only a proposal. Until the final
// reconnection, neither the route nor the penalty state is touched.
struct CutSearch{
 static constexpr int D=40,W=32;
 int depth=atoi(envs("MAXCUT","15")),need=atoi(envs("MINCUT","5"));
 int degree=atoi(envs("ARCS37","6")),near=atoi(envs("CLOSE37","2")),width=atoi(envs("LANE37","10"));
 int period=atoi(envs("LOOP37","16384")),dir=atoi(envs("WAY37","2")),span=atoi(envs("RANGE37","150"));
 double start=atof(envs("SEEK37",".18")),stop=atof(envs("LAST37",".95")),jitter=atof(envs("WOBBLE37",".29"));
 double offset=atof(envs("PRICE37",".5")),dist=atof(envs("DIST37",".14"));
 struct Path{short a[D];double score;};
 struct Edge{double score;int child,at;bool operator<(const Edge&t)const{return score>t.score;}};
 struct Plan{int a,b,diff,n,p[505];double val;Move m;};
 int adj[505],later[505],loc[505];
 bool check(const State&s,const WindowPenalty&w,const short*cuts,int n,bool rev,double price,double pressure,double coin,Plan&best){
  int a[D];
  Move m;
  for(int i=0;i<n;i++){
   int x=cuts[i],y=cuts[rev?(i?i-1:n-1):(i+1==n?0:i+1)];
   a[i]=x;adj[x]=y;
   int u=x?s.p[x-1]:N;
   unsigned before=junction[u][x==N?N:s.p[x]],after=junction[u][y==N?N:s.p[y]];
   m.dGi+=int(after&524287)-int(before&524287);
   m.dEi+=int(after>>19)-int(before>>19);
  }
  sort(a,a+n);
  m.a=a[0];m.c=a[n-1]-1;
  for(int i=1;i<n;i++)later[a[i-1]]=a[i];
  int u=a[0];
  ll tokens=s.PO[u];
  for(int i=1;i<n;i++){
   int j=adj[u];if(j==a[n-1])return false;
   u=later[j];
   m.dC+=(tokens-s.PO[j])*(s.PP[u]-s.PP[j]);tokens+=s.PO[u]-s.PO[j];
  }
  if(adj[u]!=a[n-1])return false;
  double gain=deltaF(s,m,1,price)+coin;
  int diff=-w.before(m);
  if(gain-pressure*diff<=best.val)return false;
  int tmp[505],t=u=a[0];
  auto no=[](int){return false;};
  for(int i=1;i<n;i++){
   int j=adj[u];u=later[j];
   if(!w.freeAll&&!w.run(j,u-1,t-j,diff,no))return false;
   if(gain-pressure*diff<=best.val)return false;
   for(int k=j;k<u;k++){
    int v=s.p[k];tmp[t]=v;loc[v]=t++;
   }
  }
  for(int i=m.a;i<=m.c;i++)for(int v:pred[tmp[i]]){
   int b=s.pos[v];if(b>=m.a&&b<=m.c&&loc[v]>=i)return false;
  }
  best.m=m;best.val=gain-pressure*diff;best.n=n;best.diff=diff;
  copy(tmp+m.a,tmp+m.c+1,best.p+m.a);
  return true;
 }
 void commit(State&s,WindowPenalty&w,const Plan&q){
  auto &m=q.m;
  copy(q.p+m.a,q.p+m.c+1,s.p.begin()+m.a);
  s.rebuild(m.a,m.c);
  s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  w.update(s,m,q.diff);
  if(!w.total)offerBest(s);
 }
 bool drive(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double temp){
  bool rev=dir==2?r.range(2):dir;
  int root=BADN&&r.range(2)?s.pos[BADA[r.range(BADN)]]+1:r.range(N+1);
  Path g[W]={},h[W]={};auto*x=g,*y=h;
  Edge edges[W*32];
  x[0].a[0]=root;
  double coin=temp*coins[r.next()&4095],unit=.001+38*min(.01,s.invQG);
  auto arc=[&](int i,int j){
   unsigned e=junction[i?s.p[i-1]:N][j<N?s.p[j]:N];
   return (e&524287)*(.001*s.invQG)-(e>>19)*.000002;
  };
  Plan best{};int labels=1;
  for(int n=1;n<depth&&labels;n++){
   int count=0;
   for(int k=0;k<labels;k++){
    auto &p=x[k];int a=p.a[n-1],u=rev?s.at(a):s.at(a-1);
    int m=u<0?0:min(degree,rev?nr[u]:PREFN[u]);
    double base=arc(a,a);
    for(int j=0;j<m+2*near;j++){
     int v;
     if(j<m){
      v=rev?s.pos[invQ[u][j]]+1:s.pos[PREF[u*24+j]&65535];
      if(abs(v-a)<=near)continue;
     }else v=a+((j-m)&1?1:-1)*(1+(j-m)/2);
     if(v<0||v>N||abs(root-v)>span||find(p.a,p.a+n,v)!=p.a+n)continue;
     int l=rev?v:a,b=rev?a:v;
     if(l==b+1)continue;
     double shift=double(abs(l-b))/max(12,span);
     if(l&&b<N){
      int o=s.p[l-1],t=s.p[b];
      if(isAnc(o,t))continue;
      shift+=.12*min({9,WindowPenalty::distance(o,b-(l<=b)),WindowPenalty::distance(t,l-(l>b))});
     }
     double score=p.score+arc(l,b)-offset*base-(1-offset)*arc(v,v)-dist*unit*shift;
     double draw=score+jitter*temp*shock[r.next()&65535];
     edges[count++]={draw,v,k};
    }
   }
   labels=min(width,count);
   if(count>labels)nth_element(edges,edges+labels,edges+count);
   for(int k=0;k<labels;k++){
    auto &e=edges[k];auto &p=y[k];
    copy_n(x[e.at].a,n,p.a);p.a[n]=e.child;p.score=e.score;
    if(!(n&1)&&n+1>=need)check(s,w,p.a,n+1,rev,price,pressure,coin,best);
   }
   swap(x,y);
  }
  if(!best.n)return false;
  commit(s,w,best);return true;
 }
} cutSearch;
