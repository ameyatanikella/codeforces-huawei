// Resample a complete path through prefix sets visited by the current
// walk. Each observed transition is stored once. Backward values bound
// the total loss still affordable after committing to each next job.
struct Paths {
 static constexpr int R=192;
 struct Arc {int u,to,next;double value;};
 Arc a[505][R];
 int head[505][R],m[505];
 bool draw(State&s,WindowPenalty&w,RNG&r,double price,double pressure,
           double temp,int rows,double keep,double heat,double stop){
  double slope=s.invQG*.001;
  auto edge=[&](int u,int v){
   uint32_t g=junction[u][v];return int(g&524287)*slope-int(g>>19)*.000002;
  };
  uint64_t sig[R]={},key[512];
  ll tokens[R]={};
  int prev[R]={},id[512],horizon=min(net.n,HORIZON);
  m[0]=1;
  for(int k=0;k<N;k++){
   if(!(k&31)&&elapsed()>stop)return false;
   fill_n(id,512,-1);fill_n(head[k],m[k],-1);
   int n=0,c=0;
   for(int j=0;j<rows;j++){
    int u=j?net.p[net.n-1-(j-1)*(horizon-1)/max(1,rows-2)][k]:s.p[k];
    int h=prev[j];
    sig[j]^=net.key[u];
    int t=(sig[j]*11400714819323198485ULL)>>55;
    while(id[t]>=0&&key[t]!=sig[j])t=(t+1)&511;
    if(id[t]<0)key[t]=sig[j],id[t]=n++;
    prev[j]=id[t];
    int i=head[k][h];
    while(i>=0&&a[k][i].u!=u)i=a[k][i].next;
    if(i<0){
     double cost=tokens[j]*PIN[u]*INV_B*price+
                 pressure*w.multiplier[u]*WindowPenalty::distance(u,k);
     a[k][c]={u,id[t],head[k][h],-cost};head[k][h]=c++;
    }
    tokens[j]+=O[u];
   }
   m[k+1]=n;
  }
  // The prefix set fixes the output bill. Only the last job changes
  // the value of the transition into a suffix.
  for(int k=N-2;k>=0;k--){
   if(!(k&31)&&elapsed()>stop)return false;
   for(int h=0;h<m[k];h++)for(int z=head[k][h];z>=0;z=a[k][z].next){
    auto&x=a[k][z];double best=-1e30;
    for(int i=head[k+1][x.to];i>=0;i=a[k+1][i].next){
     auto&y=a[k+1][i];best=max(best,edge(x.u,y.u)+y.value);
    }
    x.value+=best;
   }
  }
  double loss=coins[r.next()&4095]*temp;
  double room=0,origin=0;
  for(int k=0;k<N;k++){
   int u=s.p[k];
   origin+=edge(k?s.p[k-1]:N,u)-s.PO[k]*PIN[u]*INV_B*price;
  }
  origin-=w.total*pressure;
  vector<int> p(N);
  for(int k=0,h=0,last=N;k<N;k++){
   int pick=-1;double top=-1e30,v=-1e30,expect=-1e30;
   for(int i=head[k][h];i>=0;i=a[k][i].next){
    auto&y=a[k][i];double z=edge(last,y.u)+y.value;
    expect=max(expect,z);
   }
   if(k==0)room=loss+(1.-keep)*(expect-origin);
   for(int i=head[k][h];i>=0;i=a[k][i].next){
    auto&y=a[k][i];double z=edge(last,y.u)+y.value;
    if(expect-z>room+1e-12)continue;
    double key=z+temp*heat*shock[r.next()&65535];
    if(key>top)top=key,pick=i,v=z;
   }
   if(pick<0)return false;
   auto&x=a[k][pick];
   p[k]=last=x.u;h=x.to;
   // Opportunity losses telescope along the selected path.
   room-=expect-v;
  }
  if(p==s.p)return false;
  int pay=0;
  for(int k=0;k<N;k++){
   int u=p[k];
   int e=WindowPenalty::distance(u,k);
   if(e>8)return false;
   pay+=w.multiplier[u]*e;
  }
  int pos[505];fill_n(pos,N,-1);
  for(int k=0;k<N;k++){
   int u=p[k];if(pos[u]>=0)return false;
   for(int x:pred[u])if(pos[x]<0)return false;
   pos[u]=k;
  }
  State t;t.init(p);
  if(!pay)offerBest(t);
  if(t.cost>B||t.F()-s.F()-(price-1)*(t.cost-s.cost)*INV_B+pressure*(w.total-pay)+loss<=0)return false;
  s=std::move(t);
  w.init(s);w.total=pay;
  if(pay)for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  return true;
 }
} paths;
