// For each triple containing the best solution, compare against using
// the same three solutions in any pair. Recheck sequence and every term
// against the original data, including after reversing the sweep.
static void triples(const State&s){
 FILE *fp=fopen(getenv("PAIRFILE"),"r");if(!fp)abort();
 int q;if(fscanf(fp,"%d",&q)!=1)abort();
 vector<State> pool(q);
 for(auto&z:pool){
  auto p=s.p;
  for(int&u:p){if(fscanf(fp,"%d",&u)!=1)abort();--u;}
  if(!validOrder(p)||fullCost(p)>B)abort();
  z.init(p);
 }
 fclose(fp);
 sort(pool.begin(),pool.end(),[](const State&a,const State&b){return a.F()>b.F();});
 auto pts=[](double f){return 100*exp(f)/U;};
 double base=pool.front().F(),high=base,avg=0,overpairs=0,pairmax=base;
 vector<vector<double>> sol(q,vector<double>(q));
 for(int i=0;i<q;i++)for(int j=0;j<i;j++){
  auto &a=pool[i],&b=pool[j];
  double&score=sol[i][j];score=b.F();
  for(int rev:{0,1})for(double price:{1.,1.35,2.}){
   vector<int> v;
   fringe.solve(a.p,b.p,b.invQG,price,rev,v);
   if(v.empty()||!validOrder(v))abort();
   if(fullCost(v)>B)continue;
   score=max(score,scoreF(v));break;
  }
  pairmax=max(pairmax,score);
 }
 double ts=elapsed();
 int sets=0,better=0,over=0,accepted=0,uncapped=0;
 for(int i=2;i<q;i++)for(int j=1;j<i;j++){
  auto &a=pool.front(),&b=pool[i],&c=pool[j];
  if(a.p==b.p||a.p==c.p||b.p==c.p)continue;
  ++sets;
  double best=base,both=max({sol[i][0],sol[j][0],sol[i][j]});
  int cap=prism.hit;
  for(int rev:{0,1})for(double price:{1.,1.35,2.}){
   vector<int> v;
   double got=prism.solve(a.p,b.p,c.p,a.invQG,price,rev,v);
   if(v.empty()||!validOrder(v))abort();
   State z;z.init(v);
   double ref=z.G*a.invQG-.002*z.E-(z.cost-anchorCost)*INV_B*price;
   if(abs(got-ref)>1.e-8)abort();
   if(z.cost>B)continue;
   ++accepted;best=max(best,z.F());break;
  }
  if(prism.hit==cap)uncapped++;
  avg+=pts(best)-pts(base);overpairs+=pts(best)-pts(both);
  over+=best>both+1.e-10;better+=best>base+1.e-10;
  high=max(high,best);
 }
 fprintf(stderr,"prismAudit %d %d %d %d %d %lld %d %d %.7f %.12g %.12g %.12g %.12g %.12g %.12g\n",sets,uncapped,better,over,accepted,prism.states,prism.calls,prism.hit,elapsed()-ts,avg,overpairs,pts(base),pts(pairmax)-pts(base),pts(high)-pts(base),max(0.,pts(high)-pts(pairmax)));
}
