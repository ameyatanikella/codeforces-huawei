// The two halves of an agent are linked by a mandatory edge and contracted in
// Prim's algorithm. Prices still distinguish the incoming and outgoing halves.
// A one-tree adds one start and one finish arc incident to the dummy vertex.
// The projection guides proposals only. It has no role in the reported score.
struct Near{
 static constexpr int L=505,W=32;
 struct List{
  int m=0,at[W];
  float val[W];
  void add(int x,float q){
   if(m==W&&val[W-1]<=q)return;
   int t=min(m,W-1);
   while(t&&q<val[t-1])val[t]=val[t-1],at[t]=at[t-1],--t;
   at[t]=x;val[t]=q;m=min(W,m+1);
  }
 } next[L],prev[L];
 double pi[L],mu[L],p0[L],m0[L],unit;
 float cost[L][L],gap[L][L];
 int deg[L],indeg[L];
 double price(int u,int v)const{return cost[u][v]+pi[u]+mu[v];}
 double tree(bool save){
  double best[L];int parent[L],order[L];bool used[L]={};
  fill_n(deg,N+1,0);fill_n(indeg,N+1,0);
  fill_n(best,N,1e30);best[0]=0;
  int a=0;double w=0;
  for(int k=0;k<N;k++){
   order[k]=a;used[a]=true;
   w+=best[a]-pi[a]-mu[a];
   if(k){
    int b=parent[a];
    if(price(a,b)<price(b,a))++deg[a],++indeg[b];
    else ++deg[b],++indeg[a];
    if(save)for(int j=0;j<k;j++){
     int v=order[j];gap[a][v]=gap[v][a]=v==b?float(best[a]):max(float(best[a]),gap[b][v]);
    }
   }
   int h=-1;double low=1e33;
   for(int b=0;b<N;b++)if(!used[b]){
    double q=min(price(a,b),price(b,a));
    if(q<best[b])best[b]=q,parent[b]=a;
    if(best[b]<low)low=best[b],h=b;
   }
   a=h;
  }
  int x=0,y=0;
  for(int b=1;b<N;b++){
   if(price(N,b)<price(N,x))x=b;
   if(price(b,N)<price(y,N))y=b;
  }
  ++indeg[x];++deg[y];++deg[N];++indeg[N];
  if(save)for(int i=0;i<N;i++)gap[N][i]=price(N,x),gap[i][N]=price(y,N);
  return w+price(N,x)+price(y,N);
 }
 void build(const State&s,int rounds,double local,double mix){
  unit=.001+38*s.invQG;
  int lower[L],upper[L];
  for(int u=0;u<N;u++){
   lower[u]=lo[u];upper[u]=hi[u];
   for(int v:pred[u])lower[u]=max(lower[u],s.pos[v]+1);
   for(int v:succ[u])upper[u]=min(upper[u],s.pos[v]-1);
  }
  auto reach=[&](int u,int j){
   return min(1.,.18*max(0,max(lower[u]-j,j-upper[u])));
  };
  for(int u=0;u<=N;u++){
   pi[u]=mu[u]=0;
   next[u].m=prev[u].m=0;
   for(int v=0;v<=N;v++){
    double c=1e8;
    if(u==N){if(v<N&&lo[v]==0&&pred[v].empty())c=0;}
    else if(v==N){if(hi[u]+1==N&&succ[u].empty())c=0;}
    else if(canBeAdj(u,v)){
     int i=s.pos[u]+1,j=s.pos[v];
     ll o=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
     double a=clamp((o*PIN[u]-p*O[u])*INV_B/unit,-.5,2.)+reach(u,j-(i<=j));
     double b=clamp((p*O[v]-o*PIN[v])*INV_B/unit,-.5,2.)+reach(v,i-(i>j));
     c=(-sv(u,v)*s.invQG+.002*rv(u,v))/unit+local*(min(a,b)+.45*abs(i-j)/N);
    }
    cost[u][v]=float(c);
   }
  }
  double upperBound=cost[N][s.p[0]]+cost[s.p.back()][N];
  for(int i=1;i<N;i++)upperBound+=cost[s.p[i-1]][s.p[i]];
  double high=-1e35,eta=1.1;
  for(int t=0;t<=rounds;t++){
   double w=tree(false);
   if(w>high){
    high=w;copy_n(pi,N+1,p0);copy_n(mu,N+1,m0);
   }
   int size=0;
   for(int i=0;i<N;i++)size+=(deg[i]-1)*(deg[i]-1)+(indeg[i]-1)*(indeg[i]-1);
   if(!size||w>=upperBound)break;
   double step=min(.21,eta*(upperBound-w)/size);
   for(int u=0;u<N;u++){
    pi[u]+=step*(deg[u]-1);mu[u]+=step*(indeg[u]-1);
   }
   eta*=.91;
  }
  copy_n(p0,N+1,pi);copy_n(m0,N+1,mu);
  tree(true);
  for(int u=0;u<=N;u++)for(int v=0;v<=N;v++){
   if(cost[u][v]>1e6){gap[u][v]=1e8;continue;}
   double q=price(u,v);
   float d=gap[u][v]=float(max(0.,q-gap[u][v]));
   next[u].add(v,float(d+mix*q));prev[v].add(u,float(d+mix*q));
  }
 }
};
