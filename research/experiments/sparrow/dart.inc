// When swapping two separated pieces, allow a failed join to be reopened.
// There can be four unresolved joins in the first step and three thereafter.
struct Dart{
 int mode=0;
 long long seen=0,eligible=0,tried=0,kept=0,verified=0,levels=0;
 void init(){mode=atoi(envs("MODE","0"));}
 void show(long it,long acc){
  fprintf(stderr,"dart %ld %ld %lld %lld %lld %lld %lld %lld\n",it,acc,seen,eligible,tried,kept,verified,levels);
 }
 double credit(const State&s,const Move&m)const{
  auto cost=[&](int a,int b){
   if(a<0||b==N)return 0.;
   int u=s.p[a],v=s.p[b];unsigned q=junction[u][v];
   return res[u]+bid[v]-(q&524287)*.001*s.invQG+(q>>19)*.000002;
  };
  double first=0.,second=0.;
  auto add=[&](double z){if(z>first)second=first,first=z;else if(z>second)second=z;};
  add(cost(m.a-1,m.j));add(cost(m.b-1,m.c+1));add(cost(m.j-1,m.a));add(cost(m.c,m.b));
  return first*.81+second*(mode&1?.04:mode&2?.75:.42);
 }
 void check(const State&s,const WindowPenalty&w){
  if(!(mode&65536))return;
  ll g,e;fullGEi(s.p,g,e);
  int debt=0;
  for(int k=0;k<N;k++){
   int v=s.p[k];debt+=WindowPenalty::distance(v,k)*w.multiplier[v];
   if(s.pos[v]!=k||s.PO[k+1]!=s.PO[k]+O[v]||s.PP[k+1]!=s.PP[k]+PIN[v])abort();
   for(int x:succ[v])if(s.pos[x]<=k)abort();
  }
  if(debt!=w.total||g!=s.Gi||e!=s.Ei||fullCost(s.p)!=s.cost)abort();
  verified++;
 }
 void turn4(State&s,WindowPenalty&w,const Move&m,int v){
  applyMove(s,m);w.update(s,m,v);check(s,w);
 }
} dart;
