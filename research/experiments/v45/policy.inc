// In the graph of sampled prefixes each observed row supplies one arc
// per layer. Sharing the same set after k jobs lets any incoming arc
// connect to any outgoing one. The value of a turn is the best prefix
// entering it plus its reward plus the best suffix leaving it.
struct Policy{
 static const int R=192;
 struct Arc{int job,prev,next;double forward,backward;};
 Arc a[505][R];
 int count[505],idx[505][R],tail[505][R],head[505][R];
 int stamp[505][505]={},gen=0,seen[505][505];
 double merit[505][505],bias[505][505];
 int focus[505],nf=0;
 void solve(const State&s,const WindowPenalty&w,double price,double pressure,int rows){
  ++gen;
  double slope=.001*s.invQG;
  auto edge=[&](int u,int v){
   uint32_t g=junction[u][v];
   return int(g&524287)*slope-int(g>>19)*.000002;
  };
  uint64_t sig[R]={},key[512];
  ll token[R]={};
  int prev[R]={},id[512];
  head[0][0]=-1;count[0]=1;
  for(int k=0;k<N;k++){
   fill_n(id,512,-1);
   int m=0,c=0;
   int last[R];fill_n(last,R,-1);
   for(int j=0;j<rows;j++){
    int u=j?net.p[net.n-1-(j-1)*(net.n-1)/max(1,rows-2)][k]:s.p[k];
    int h=prev[j];
    sig[j]^=net.key[u];
    int t=(sig[j]*11400714819323198485ULL)>>55;
    while(id[t]>=0&&key[t]!=sig[j])t=(t+1)&511;
    if(id[t]<0)key[t]=sig[j],id[t]=m,head[k+1][m++]=-1;
    prev[j]=id[t];
    int z=last[h];
    if(z<0||a[k][z].job!=u){
     for(z=head[k+1][id[t]];z>=0&&a[k][z].job!=u;z=a[k][z].prev){}
     if(z<0){
      z=c++;
      double f=k?-1e30:0;
      for(int i=head[k][h];i>=0;i=a[k-1][i].prev){
       auto&p=a[k-1][i];f=max(f,p.forward+edge(p.job,u));
      }
      double pay=token[j]*PIN[u]*INV_B*price+
                 pressure*w.multiplier[u]*WindowPenalty::distance(u,k);
      a[k][z]={u,head[k+1][id[t]],h,f-pay,-pay};
      head[k+1][id[t]]=z;
     }
     last[h]=z;
    }
    token[j]+=O[u];
   }
   count[k+1]=m;idx[k][0]=c;
  }
  double high=-1e30;
  for(int k=N-1;k>=0;k--){
   for(int i=0;i<count[k];i++)tail[k][i]=-1;
   for(int j=0;j<idx[k][0];j++){
    Arc&b=a[k][j];
    if(k+1==N)high=max(high,b.forward);
    int h=b.next;b.next=tail[k][h];tail[k][h]=j;
    if(!k)continue;
    for(int i=head[k][h];i>=0;i=a[k-1][i].prev){
     Arc&c=a[k-1][i];int u=c.job,v=b.job;
     double f=c.forward+edge(u,v)+b.backward;
     if(stamp[u][v]!=gen)stamp[u][v]=gen,merit[u][v]=f,seen[u][v]=1;
     else merit[u][v]=max(merit[u][v],f),++seen[u][v];
    }
   }
   if(k)for(int i=0;i<count[k];i++)for(int j=head[k][i];j>=0;j=a[k-1][j].prev){
    auto&c=a[k-1][j];double best=-1e30;
    for(int z=tail[k][i];z>=0;z=a[k][z].next){
     auto&b=a[k][z];best=max(best,edge(c.job,b.job)+b.backward);
    }
    c.backward+=best;
   }
  }
  update(s,high);
 }
 void update(const State&s,double high){
  double scale=1./(scal*WIDTH);
  nf=0;
  for(int u=0;u<N;u++){
   int current=s.at(s.pos[u]+1);
   double top=-1e30;
   for(int v=0;v<N;v++)if(stamp[u][v]==gen&&v!=current)top=max(top,merit[u][v]);
   double mid=top>-1e25?high+REL*(top-high):high;
   if(current>=0&&top>=merit[u][current]-1./scale)focus[nf++]=u;
   for(int v=0;v<N;v++){
    double b=stamp[u][v]==gen?1./(1.+max(0.,(mid-merit[u][v])*scale)):0;
    bias[u][v]=b;
   }
  }
 }
} advice;
