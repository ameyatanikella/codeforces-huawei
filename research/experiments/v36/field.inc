// A sparse set of alternative connections receives a temporary incentive.
// Remove the incentive algebraically on every comparison with a record.
struct Field{
 int n=0,u[505],v[505],delta[505];ll changed=0,hits=0,held=0,rounds=0,live=0;
 bool adverse=false;
 int kind=atoi(envs("FIELD","1")),count=atoi(envs("SIZE","13")),period=atoi(envs("LENGTH","8192"));
 double debt=atof(envs("BON","2.7")),begin=atof(envs("ON",".32")),end=atof(envs("OFF",".92")),spread=atof(envs("DUTY",".57"));
 int extra(const State&s){
  int sum=0;
  for(int h=0;h<n;h++)sum+=delta[h]*(s.pos[u[h]]+1==s.pos[v[h]]);
  return sum;
 }
 template<class Q>void reset(State&s,Q&junction){
  if(!n)return;
  s.Gi-=extra(s);s.syncGE();
  for(int h=0;h<n;h++){
   int a=u[h],b=v[h];
   hits+=s.pos[a]+1==s.pos[b];
   SR[a*N+b]-=delta[h];junction[a][b]-=delta[h];
  }
  n=0;adverse=false;
#ifndef NDEBUG
  ll g,e;fullGEi(s.p,g,e);if(g!=s.Gi||e!=s.Ei)abort();
#endif
 }
} field;
