HX
// Keep one ordered backbone. Free a set of non-overlapping pieces,
// then optimize their order and all insertion points simultaneously.
static void pocket(State&s,RNG&r,double stop){
 constexpr int K=FREE,BM=1<<K;
 struct Piece{int a,b,l,h,need,m;ll o,p;};
 struct Cell{double f;short back;};
 static Cell dp[505][BM][K+1];
 while(elapsed()<stop){
  int L=min(N,SPAN),a=r.range(N-L+1),b=a+L;
  int mark[505]{},idx[505],len[BM]{};
  Piece w[505]{};int n=0;
  ll tokens[BM]{},pref[505]{};
  for(int t=1;t<=K;t++){
   int best=-1,sz=0; double high=-1e50;
   for(int h=0;h<12;h++){
    int i=a+r.range(L),d=min(b-i,1+r.range(MAXLEN));
    int j=i;while(j<i+d&&!mark[j])j++;
    if(j==i)continue;
    auto loss=[&](int k){
     int u=s.at(k-1),v=s.at(k);
     return u<0||v<0?0.:res[u]+bid[v]-sv(u,v)*s.invQG+.002*rv(u,v);
    };
    double f=loss(i)+loss(j)+.00055*r.uni();
    if(f>high)high=f,best=i,sz=j-i;
   }
   if(best<0)return;
   for(int i=best;i<best+sz;i++)mark[i]=t;
  }
  for(int i=a;i<b;){
   int id=mark[i]?mark[i]:K+1+n++;
   Piece&x=w[id];x.a=i;x.h=N;
   do{int u=s.p[i];idx[u]=id;
    x.o+=O[u];x.p+=PIN[u];x.l=max(x.l,lo[u]-i+x.a);x.h=min(x.h,hi[u]-i+x.a);
    i++;
   }while(i<b&&mark[i]&&mark[i]==id);
   x.b=i;
  }
  for(int i=a;i<b;i++){
   int u=s.p[i];auto&x=w[idx[u]];
   for(int v:pred[u])if(s.pos[v]>=a&&idx[v]!=idx[u]){
    int j=idx[v];if(j>K)x.need=max(x.need,j-K);else x.m|=1<<(j-1);
   }
  }
  for(int i=0;i<n;i++)pref[i+1]=pref[i]+w[K+1+i].o;
  for(int m=1;m<BM;m++){
   int j=__builtin_ctz(m)+1,h=m&(m-1);
   tokens[m]=tokens[h]+w[j].o;len[m]=len[h]+w[j].b-w[j].a;
  }
  for(int i=0;i<=n;i++)for(auto&row:dp[i])for(auto&x:row)x.f=-1e50;
  dp[0][0][0].f=0;
  double best=-1e50;int last=-1;
  auto edge=[&](int u,int v){return sv(u,v)*s.invQG-.002*rv(u,v);};
  for(int i=0;i<=n;i++){
   if(!(i&31)&&elapsed()>=stop)return;
   for(int m=0;m<BM;m++){
    int k=a+i+len[m];double bill=(pref[i]+tokens[m])*INV_B;
    for(int t=0;t<=K;t++){
     double f=dp[i][m][t].f;if(f<-1e40)continue;
     int u=t?s.p[w[t].b-1]:i?s.p[w[K+i].b-1]:s.at(a-1);
     if(k==b){double z=f+edge(u,s.at(b));if(z>best)best=z,last=t;continue;}
     for(int j=0;j<=K;j++){
      if(j?m&(1<<(j-1)):i==n)continue;
      auto&x=w[j?j:K+1+i];if(x.need>i||(x.m&~m)||k<x.l||k>x.h)continue;
      double z=f+edge(u,s.p[x.a])-bill*x.p;
      auto&out=dp[i+!j][j?m|(1<<(j-1)):m][j];
      if(z>out.f)out={z,(short)t};
     }
    }
   }
  }
  if(last<0)continue;
  auto p=s.p;int pos=b;
  for(int i=n,m=BM-1;i||m;){
   int t=last;last=dp[i][m][t].back;
   auto&x=w[t?t:K+i];if(t)m^=1<<(t-1);else i--;
   for(int j=x.b;j>x.a;)p[--pos]=s.p[--j];
  }
  if(p!=s.p&&validOrder(p)&&fullCost(p)<=B&&scoreF(p)>s.F()+1e-12)s.init(p),offerBest(s);
 }
}
LX
