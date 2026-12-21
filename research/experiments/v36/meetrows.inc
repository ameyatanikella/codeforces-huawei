struct JointRows{
 using Tag=uint64_t;
 static constexpr int K=64,H=256,Z=1400000;
 struct Back{double value;int link,parent;unsigned short tail;};
 struct Queue{
  short next[506],prev[506];
  int head[506],col;ll output;
  Tag extra;
 } list[K];
 struct Group{
  Tag key;ll output;
  int incoming,actions;
 };
 struct Choice{int v,q,dest,next;};
 Back arcs[Z];int end0,ct;
 Group group[K];
 Choice act[K*2+1];
 Tag key[505];int tags[H]={},index[H],stamp=0;
 int x[K][505],ref[505];
 vector<int> solution;
 int span=atoi(envs("SPAN","500")),lists=atoi(envs("QUEUES","18")),pick=atoi(envs("PICK","0"));
 double start=atof(envs("START","0"));
 ll runs=0,scans=0,cells=0,paths=0,valid=0,records=0,wide=0;
 JointRows(){RNG r(773357);for(auto&k:key)k=r.next();}
 int init(int m,int keep){
  // The total number of vertical and horizontal transitions is the
  // sum of m + 2 inversions. Bound inversions using the footrule.
  int ub=1;
  int rank[505];
  for(int k=0;k<m;k++)rank[ref[k]]=k;
  for(int h=0;h<keep;h++){
   int cost=m;
   auto&b=list[h];
   int v=N;for(int k=0;k<m;k++){
    int u=x[h][k];cost+=2*abs(rank[u]-k);
    b.prev[u]=v;b.next[v]=u;b.head[u]=-1;v=u;
   }
   b.next[v]=N;b.prev[N]=v;b.head[N]=-1;
   if(ub+cost>=Z)return h;
   ub+=cost;
  }
  return keep;
 }
 double solve(const State&s,int l,int r,int cnt,bool rev,double stop){
  ++runs;
  int m=r-l;
  cnt=init(m,cnt);
  int a=l?s.p[l-1]:N,b=r<N?s.p[r]:N;
  if(rev)swap(a,b);
  list[0].head[list[0].next[N]]=0;
  arcs[0]={0,-1,-1,(unsigned short)a};ct=1;end0=-1;
  double rate=.001*s.invQG;
  auto edge=[&](int u,int v){auto e=rev?junction[v][u]:junction[u][v];return (e&524287)*rate-(e>>19)*.000002;};
  solution.clear();
  ll po=0;
  int order[K];
  for(int i=0;i<m;i++){
   if(!(i&31)&&elapsed()>stop)return -1.e50;
   int u=ref[i],n=cnt;
   for(int h=0;h<n;h++){
    order[h]=h;auto&q=list[h];q.col=q.next[N];q.extra=0;q.output=po;
   }
   for(int k=i;n;k++){
    int used=0,actions=0,carry=0;
    int pos=rev?r-1-k:l+k;
    ++stamp;scans+=n;
    for(int j=0;j<n;j++){
     int h=order[j];auto&q=list[h];int v=q.col;
     int t=int((q.extra*0x9ddfea08eb382d69ULL)>>56);
     while(tags[t]==stamp&&group[index[t]].key!=q.extra)t=(t+1)&(H-1);
     bool fresh=tags[t]!=stamp;
     if(fresh){
      tags[t]=stamp;index[t]=used;
      group[used++]={q.extra,q.output,-1,-1};
     }
     auto&g=group[index[t]];
     auto include=[&](int w,int dest){
      if(lo[w]>pos||hi[w]<pos)return;
      for(int z=g.actions;z>=0;z=act[z].next)if(act[z].v==w)return;
      act[actions]={w,h,dest,g.actions};g.actions=actions++;
     };
     if(fresh)include(u,u==v?q.next[v]:v);
     int cur=q.head[v];
     q.head[v]=-1;
     if(cur!=-1){
      if(g.incoming!=-1){
       int last=cur;while(arcs[last].link>=0)last=arcs[last].link;
       arcs[last].link=g.incoming;
      }
      g.incoming=cur;
     }
     if(v!=u){
      include(v,q.next[v]);
      order[carry++]=h;
      q.col=q.next[v];q.extra^=key[v];q.output+=rev?PIN[v]:O[v];
     }
    }
    n=carry;cells+=used;
    for(int g=0;g<used;g++){
     auto&t=group[g];
     for(int z=t.actions;z>=0;z=act[z].next){
      auto&step=act[z];int v=step.v;
      double best=-1.e50;int id=-1;
      for(int p=t.incoming;p!=-1;p=arcs[p].link){
       double f=arcs[p].value+edge(arcs[p].tail,v);
       if(f>best)best=f,id=p;
      }
      if(id<0)continue;
      auto&to=step.dest==N?end0:list[step.q].head[step.dest];
      arcs[ct]={best-t.output*(rev?O[v]:PIN[v])*INV_B,to,id,(unsigned short)v};
      to=ct++;
     }
    }
   }
   po+=rev?PIN[u]:O[u];
   for(int h=0;h<cnt;h++){
    auto&q=list[h];q.next[q.prev[u]]=q.next[u];q.prev[q.next[u]]=q.prev[u];
   }
  }
  paths+=ct;
  double best=-1.e50;int last=-1;
  for(int k=end0;k!=-1;k=arcs[k].link){
   double f=arcs[k].value+edge(arcs[k].tail,b);
   if(f>best)last=k,best=f;
  }
  if(last<0)return best;
  ++valid;solution=s.p;
  for(int k=m-1;k>=0;k--){
   if(last<=0)abort();
   solution[rev?r-1-k:l+k]=arcs[last].tail;last=arcs[last].parent;
  }
  if(last!=0)abort();
  return best;
 }
 void optimize(State&s,RNG&rng,double stop){
  if(!net.n)return;
  while(elapsed()<stop){
   int m=min(span,N);
   if(span<500)m=max(2,min(N,m/2+rng.range(m+1)));
   int l=rng.range(N-m+1),r=l+m;
   bool rev=rng.range(2);
   for(int k=0;k<m;k++)ref[k]=s.p[rev?r-1-k:l+k];
   int first=min(net.n-1,int(net.n*start));
   for(int h=0;h<lists;h++){
    int j=0,which=rng.range(net.n-first);
    if(pick==1)which=min(which,rng.range(net.n-first));
    if(pick==2)which=max(which,rng.range(net.n-first));
    auto p=net.p[first+which];
    for(int k=0;k<N;k++){
     int v=p[rev?N-1-k:k];if(l<=s.pos[v]&&s.pos[v]<r)x[h][j++]=v;
    }
   }
   solve(s,l,r,lists,rev,stop);
   if(solution.empty()||solution==s.p)continue;
   if(!validOrder(solution))abort();
   if(fullCost(solution)<=B&&scoreF(solution)>s.F()+1.e-12){
    int dist=0;for(int k=l;k<r;k++)dist=max(dist,abs(k-s.pos[solution[k]]));
    records++;wide+=dist>25;
    s.init(solution);offerBest(s);
   }
  }
 }
} meet;
