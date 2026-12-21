// Keep a subsequence of anchors in place relative to one another.
// Move the other pieces through gaps between anchors. A channel can be
// reused as soon as the last placement gap of its old piece has passed.
// Each gap needs only the subset of active channels already inserted and
// the last channel. The emitted length and token sum follow from the subset.
struct Skylift{
 static constexpr int K=8,M=1<<K;
 static constexpr double bad=-1.e30;
 struct Block{
  int at,n,u,v,l,h,ch,g,l0,h0;ll o,p;
 } block[505];
 struct Gap{int a,live,leave,t[K],need[K];} layer[505];
 unsigned char way[505][M][K+1];
 int id[505];
 double dp[M][K+1];
 COUNTERS
 void arrange(const State&s,RNG&r,int width,int span,int chunk,int policy){
  int last[K],g=0;
  fill_n(last,K,-1);
  for(int i=0;i<N;){
   int j=int(min_element(last,last+width)-last);
   bool free=last[j]<g&&r.range(span+width)<width;
   int n=free?min(N-i,1+r.range(chunk)):1;
   if(free&&(policy&1))n=min({N-i,chunk,max(1,coalFwd[s.p[i]])});
   if(free&&(policy&2)){
    n=1;
    auto loss=[&](int h){
     if(h==N)return 10.;
     int u=s.p[h-1],v=s.p[h];
     return res[u]+bid[v]-sv(u,v)*s.invQG+.002*rv(u,v);
    };
    for(int k=2;k<=min(chunk,N-i);k++)if(loss(i+k)>loss(i+n))n=k;
   }
   auto&b=block[i];b={i,n,s.p[i],s.p[i+n-1],0,N-n,free?j:K,g,g,g,0,0};
   for(int k=0;k<n;k++){
    int u=s.p[i+k];id[u]=i;
    b.o+=O[u];b.p+=PIN[u];b.l=max(b.l,lo[u]-k);b.h=min(b.h,hi[u]-k);
   }
   if(free){
    int p=r.range(2*span+1);
    b.l0=max(last[j]+1,g-p);b.h0=last[j]=g+2*span-p;
   }else layer[g++].a=i;
   i+=n;
  }
  layer[g].a=N;block[N]={N,0,-1,-1,0,N,K,g,g,g,0,0};
  count=g;
 }
 int count;
 double solve(const State&s,vector<int>&out,double end,double price){
  for(int g=0;g<=count;g++){
   auto&v=layer[g];v.live=v.leave=0;
   fill_n(v.need,K,0);
  }
  for(int u:s.p)for(int v:succ[u]){
   auto&f=block[id[u]];auto&t=block[id[v]];
   if(&f==&t)continue;
   if(t.ch<K)t.l0=max(t.l0,f.l0+(f.ch==K));
   else if(f.ch<K)f.h0=min(f.h0,t.g);
  }
  for(int i=0;i<N;){
   auto&b=block[i];
   if(b.ch<K){
    b.h0=min(b.h0,count);
    for(int g=b.l0;g<=b.h0;g++){
     layer[g].t[b.ch]=i;
     layer[g].live|=1<<b.ch;
    }
    layer[b.h0].leave|=1<<b.ch;
   }
   i+=b.n;
  }
  for(int u:s.p)for(int v:succ[u]){
   auto&f=block[id[u]];auto&t=block[id[v]];
   if(&f!=&t&&f.ch<K&&t.ch<K)
    for(int g=t.l0;g<=min(f.h0,t.h0);g++)layer[g].need[t.ch]|=1<<f.ch;
  }
  double tail[M];fill_n(tail,M,bad);tail[0]=0;
  int len[M];ll cash[M];len[0]=0;cash[0]=0;
  for(int g=0;g<=count;g++){
   if(!(g&15)&&elapsed()>end)return bad;
   auto&v=layer[g];int live=v.live;
   double e[K+1][K+1];
   int q[K+1];
   for(int j=0;j<K;j++)if(live>>j&1)q[j]=v.t[j];
   q[K]=v.a;
   for(int m=live|(1<<K);m;m&=m-1){
    int y=__builtin_ctz(m),b=block[q[y]].u;
    for(int h=live|(1<<K);h;h&=h-1){
     int x=__builtin_ctz(h),a=block[x==K?(g?layer[g-1].a:N):q[x]].v;
     e[x][y]=sv(a,b)*s.invQG-.002*rv(a,b);
    }
   }
   for(int m=0;;m=(m-live)&live){
    dp[m][K]=tail[m];tail[m]=bad;
    if(m){
     int x=m&(m-1);auto&b=block[q[__builtin_ctz(m)]];
     len[m]=len[x]+b.n;cash[m]=cash[x]+b.o;
    }
    if(m==live)break;
   }
   for(int m=0;;m=(m-live)&live){
    int opt=live^m;
    if(!(v.leave&~m))opt|=1<<K;
    for(;opt;opt&=opt-1){
     int j=__builtin_ctz(opt);auto&b=block[q[j]];
     int pf=-1;double best=bad;
     if(b.l<=len[m]&&len[m]<=b.h&&(j==K||!(v.need[j]&~m))){
      for(int x=m|(1<<K);x;x&=x-1){
       int a=__builtin_ctz(x);
       double y=dp[m][a]+e[a][j];
       if(y>best)best=y,pf=a;
      }
      if(pf>=0)best-=cash[m]*b.p*(price*INV_B);
     }
     if(j==K)tail[m^v.leave]=best;
     else dp[m|(1<<j)][j]=best;
     way[g][j==K?m:m|(1<<j)][j]=pf;
    }
    if(m==live)break;
   }
   auto&b=block[v.a];len[0]+=b.n;cash[0]+=b.o;
   for(int m=v.leave;m;m&=m-1){
    auto&u=block[q[__builtin_ctz(m)]];len[0]+=u.n;cash[0]+=u.o;
   }
  }
  if(tail[0]<=bad/2)return bad;
  int m=0,p=N;
  for(int g=count;g>=0;g--){
   auto&v=layer[g];m|=v.leave;
   for(int j=way[g][m][K];j!=K;){
    auto&b=block[v.t[j]];
    p-=b.n;copy_n(s.p.data()+b.at,b.n,out.data()+p);
    int h=way[g][m][j];m^=1<<j;j=h;
   }
   if(g)out[--p]=block[layer[g-1].a].u;
  }
  TRACE
  return tail[0];
 }
 METHODS
} skylift;
