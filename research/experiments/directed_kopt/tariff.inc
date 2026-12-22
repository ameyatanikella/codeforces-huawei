// Opportunity to lower the ordered token bill. Hold all other jobs in the
// current sequence and precompute the displacement cost to each gap. Hard
// legality is evaluated separately, after these estimates rank an exchange.
struct Opportunity{
 int plan=0;
 int left[505],right[505],toward[505];
 float fee[505][505],weight[505][505];
 double spent=0;
 int updates=0;
 double factor=0,extra=0;
 void learn(const State&s,double frac,double unit){
  if(!plan)return;
  auto begin=elapsed();
  ++updates;
  factor=(plan&4?.89:plan&2?.19:.48)*(plan&8?-1.:1.);
  extra=plan&16?.18:plan&32?-.18:plan&64?.57:plan&128?-.57:0.;
  double cool=clamp((.956-frac)*7.,0.,1.);
  factor*=cool;extra*=cool;
  double scale=INV_B/unit;
  for(int u=0;u<N;u++){
   int at=s.pos[u],lo0=lo[u],hi0=hi[u]+1;
   if(!(plan&512)){
    for(int v:pred[u])lo0=max(lo0,s.pos[v]+1);
    for(int v:succ[u])hi0=min(hi0,s.pos[v]);
   }
   left[u]=min(lo0,at);right[u]=max(hi0,at+1);
   float best=0;
   toward[u]=at;
   for(int j=0;j<=N;j++){
    double delta=((s.PO[j]-s.PO[at])*PIN[u]-(s.PP[j]-s.PP[at])*O[u])*scale;
    int dist=max(left[u]-j,j-right[u]);
    if(dist>0)delta=max(0.,delta)+min(1.,.085*dist);
    fee[u][j]=delta;
    if(fee[u][j]<best){toward[u]=j;best=fee[u][j];}
   }
   for(int j=0;j<=N;j++)fee[u][j]-=best;
  }
  auto possible=[&](int u,int v){
   int a=toward[u],b=toward[v],t=(a+b+1)/2;
   auto sum=[&](int p){return fee[u][p]+fee[v][p];};
   float d=min({fee[v][a],fee[u][b],sum(t)});
   if(plan&256){
    d=min(sum(s.pos[u]+1),sum(s.pos[v]));
   }else if(plan&1024){
    int m=max(0,max(left[u],left[v])),p=min(N,min(right[u],right[v]));
    if(m>p)d=1.f;
    else d=min({d,sum(m),sum(p),sum(clamp(t,m,p))});
   }
   return min(d,1.1f);
  };
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   float d=(plan&2048?min(1.1,tax[u][v]/unit):possible(u,v));
   weight[u][v]=unit*d;
  }
  spent+=elapsed()-begin;
 }
 double taxOf(int u,int v)const{
  return (plan&4096)?0.:factor*weight[u][v];
 }
} opportunity;
