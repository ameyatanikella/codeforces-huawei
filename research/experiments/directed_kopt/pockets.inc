// A disjoint set of short chains is lifted out of the order. The complement
// stays ordered. Reconnect any subset of lifted chains between any successive
// pair of retained jobs. Every reachable DP state is a precedence ideal.
// In the original order, these edits can involve several alternating cycles.
HX
struct Pockets{
 static constexpr int K=7,L=505,T=(1<<K);
 struct Piece{int a,b,v,w,early,late,len,need,after;ll o,p;};
 Piece fixed[L],mobile[K+1];
 int owner[L],pos[L];
 int size[T];ll load[T];
 struct Line {double val[K+1];};
 Line layer[2][T];
 unsigned char parent[L][T][K+1];
 int count,mode=0;
 double bridge[L][K+1],incoming[L][K+1],direct[K+1][K+1];
 int solveCalls=0,hits=0,big=0,lastSteps=0;
 Near near;
 const State*state;
 bool mark(int a,int b){
  if(a<0||b>N||b<=a||count==K)return false;
  for(int i=a;i<b;i++)if(owner[i])return false;
  int id=++count;
  mobile[id].a=a;mobile[id].b=b;for(int i=a;i<b;i++)owner[i]=id;
  return true;
 }
 void prep(const State&s,Piece&p,int a,int b,int id){
  p.a=a;p.b=b;p.v=s.p[a];p.w=s.p[b-1];p.len=b-a;p.o=s.PO[b]-s.PO[a];p.p=s.PP[b]-s.PP[a];
  p.early=0;p.late=N-p.len;p.need=p.after=0;
  for(int k=a;k<b;k++){
   int u=s.p[k];p.early=max(p.early,lo[u]-k+a);p.late=min(p.late,hi[u]-k+a);
   for(int y:pred[u]){
    int q=s.pos[y],d=owner[q];
    if(!d){if(id)p.after=max(p.after,pos[q]);}
    else if(d!=id)p.need|=1<<(d-1);
   }
  }
 }
 bool solve(State&s,bool check){
  if(!count)return false;
  ++solveCalls;
  ll prefix[L];prefix[0]=0;int n=0;
  fixed[0].w=-1;
  for(int i=0;i<N;i++)if(!owner[i]){
   pos[i]=++n;prep(s,fixed[n],i,i+1,0);prefix[n]=prefix[n-1]+O[s.p[i]];
  }
  for(int i=1;i<=count;i++)prep(s,mobile[i],mobile[i].a,mobile[i].b,i);
  int all=(1<<count)-1;
  for(int m=1;m<=all;m++){
   int r=m&(m-1),h=__builtin_ctz(m)+1;size[m]=size[r]+mobile[h].len;load[m]=load[r]+mobile[h].o;
  }
  double slope=.001*s.invQG;
  auto gain=[&](int i,int j){unsigned q=sr(i,j);return (q&131071)*slope-.000002*(q>>17);};
  for(int u=1;u<=count;u++)for(int v=1;v<=count;v++)
   direct[u][v]=gain(mobile[u].w,mobile[v].v);
  for(int j=0;j<=n;j++){
   if(j)bridge[j][0]=gain(fixed[j-1].w,fixed[j].v);
   for(int u=1;u<=count;u++){
    if(j)bridge[j][u]=gain(mobile[u].w,fixed[j].v);
    incoming[j][u]=gain(fixed[j].w,mobile[u].v);
   }
  }
  const double none=-1e30;int full=count+1;
  double high=none;int best=0;
  long long work=0;
  for(int j=0;j<=n;j++){
   Line*now=layer[j&1],*before=layer[(j+1)&1];
   int allow=0;for(int h=1;h<=count;h++)if(mobile[h].after<=j)allow|=1<<(h-1);
   for(int m=0;m<=all;m++){
    auto&u=now[m];int off=j+size[m];ll context=prefix[j]+load[m];
    auto step=[&](const Piece&p,int prev,int end,const Line&from){
     if(p.need&~prev||off-p.len<p.early||off-p.len>p.late)return;
     double v=from.val[0]+(end?incoming[j][end]:bridge[j][0]);int t=0;
     for(int z=prev;z;z&=z-1){
      int w=__builtin_ctz(z)+1;
      double y=from.val[w]+(end?direct[w][end]:bridge[j][w]);
      if(y>v)t=w,v=y;
     }
     u.val[end]=v-(context-p.o-s.PO[p.a])*p.p*INV_B;
     parent[j][m][end]=t;++work;
    };
    fill_n(u.val,full,none);
    if(!j&&!m)u.val[0]=0;
    if((m&~allow)!=0)continue;
    if(j)step(fixed[j],m,0,before[m]);
    for(int x=m;x;x&=x-1){
     int h=__builtin_ctz(x)+1,y=m^(x&-x);
     step(mobile[h],y,h,now[y]);
    }
   }
   if(j==n)for(int h=0;h<=count;h++){
    double q=now[all].val[h];if(q>high)high=q,best=h;
   }
  }
  lastSteps+=work;
  double original=0;
  for(int i=1;i<N;i++)if(!owner[i]||owner[i]!=owner[i-1])original+=gain(s.p[i-1],s.p[i]);
  if(high<original-1e-10&&check)abort();
  if(high<original+1e-12&&!check)return false;
  vector<int>route(N);
  int j=n,m=all,k=N;
  while(j||m){
   int t=parent[j][m][best];
   auto&p=best?mobile[best]:fixed[j];
   k-=p.len;copy(s.p.begin()+p.a,s.p.begin()+p.b,route.begin()+k);
   if(best)m^=1<<(best-1);else --j;
   best=t;
  }
  State y;y.init(route);
  if(check){
   double delta=(y.G-s.G)*s.invQG-(y.E-s.E)*.002-(y.cost-s.cost)*INV_B;
   if(abs(delta-high+original)>1e-9||!validOrder(route)||k)abort();
  }
  if(y.cost>B||y.F()<=s.F()+1e-12)return false;
  int moves=0;
  for(int i=0;i<N;i++)moves+=y.at(i+1)!=s.at(s.pos[y.p[i]]+1);
  ++hits;big=max(big,moves);s=std::move(y);return true;
 }
 void pick(const State&s,RNG&r,const State&donor,int target){
  count=0;fill_n(owner,N,0);
  int start=r.range(N),x=start;
  for(int k=0;k<target*4&&count<target;k++){
   if(mode&1)x=r.range(N);
   else if(!k){
    for(int a=0;a<5;a++){
     int y=r.range(N);
     auto cost=[&](int i){return near.gap[i?s.p[i-1]:N][s.p[i]];};
     if(cost(y)>cost(x))x=y;
    }
   }
   if(mode&8)x=clamp(start+int(r.range(31))-15,0,N-1);
   int len=mode&2?1:1+r.range(3);
   if(mode&4){
    len=1;
    while(x+len<N&&len<8&&near.gap[s.p[x+len-1]][s.p[x+len]]<.12&&r.range(4))++len;
   }
   mark(x,min(N,x+len));
   if(mode&1)continue;
   int u=s.p[x],next=-1;
   if(mode&16){
    int i=donor.pos[u];next=donor.at(i+(r.range(2)?1:-1));
   }else{
    auto&row=r.range(2)?near.next[u]:near.prev[u];
    if(row.m)next=row.at[r.range(min(5,row.m))];
   }
   x=next<0||next==N?r.range(N):s.pos[next];
   if(mode&32)x=clamp(x+(r.range(2)?1:-1),0,N-1);
  }
 }
};
