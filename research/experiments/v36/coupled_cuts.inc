// A promising connection u->v can only appear when both the present
// outgoing boundary of u and the present incoming boundary of v are open.
// Price the two boundaries jointly by graph total variation.
struct Related{
 static constexpr int M=505,K=24;
 struct Pair{int i,j;double cost,dual;};
 Pair edges[M*K];
 int count=0;
 int width=atoi(envs("CONTACTS","9")),rounds=atoi(envs("PASSES","4"));
 double scale=atof(envs("TARIFF",".23")),bonus=atof(envs("REWARD",".6"));
 double heat=atof(envs("DEGREE",".13")),spread=atof(envs("DRIFT",".24"));
 double stay=atof(envs("TRUST",".06")),preserve=atof(envs("NUDGE",".03"));
 int mode=atoi(envs("MODEL","1"));
 vector<int> saved;
 void build(const State&s){
  if(s.p==saved)return;
  saved=s.p;count=0;
  double unit=.001+38*min(.01,s.invQG);
  for(int i=1;i<N;i++){
   int u=s.p[i-1],top=min(width,int(preferred[u].size()));
   double sum=.25;int b=count;
   for(int k=0;k<top;k++){
    int v=preferred[u][k],j=s.pos[v];
    if(i==j||!j)continue;
    double q=(sv(u,v)*s.invQG-.002*rv(u,v)-res[u]-bid[v]-.15*tax[u][v])/unit;
    q-=spread*double(abs(j-i))/N;
    q-=stay*(memory0.strength(u,s.p[i])+memory0.strength(s.p[j-1],v));
    double v0=exp(clamp(q/heat,-7.,4.));
    edges[count++]={i,j,v0,0.};sum+=v0;
   }
   for(int k=b;k<count;k++)edges[k].cost*=scale/sum;
  }
 }
 void relax(double*value){
  for(int k=0;k<count;k++){
   auto&e=edges[k];e.dual=0;
   value[e.i]-=bonus*e.cost;value[e.j]-=bonus*e.cost;
  }
  for(int pass=0;pass<rounds;++pass){
   for(int h=0;h<count;++h){
    auto&e=edges[(pass&1)?count-1-h:h];
    double u=clamp(e.dual+.5*(value[e.i]-value[e.j]),-e.cost,e.cost),d=u-e.dual;
    value[e.i]-=d;value[e.j]+=d;e.dual=u;
   }
  }
 }
 void adjust(const State&s,double*value){
  if(!mode)return;
  build(s);
  double first[M];copy_n(value+1,N-1,first+1);
  relax(value);
  for(int i=1;i<N;i++)value[i]+=preserve*(first[i]-value[i]);
 }
} related;
