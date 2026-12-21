// Non-submission experiment. Every candidate must pass the full score
// and feasibility checks, in either orientation, before it contributes.
static void auditPairs(const State&s){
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
 auto pts=[](double f){return 100*exp(f)/U;};
 int pairs=0,count=0,recorded=0,up=0,mixed=0;
 double now=elapsed(),base=-1.e20,top=-1.e20,gain=0.,duo=0.;
 for(auto&z:pool)base=max(base,z.F());
 for(int i=0;i<q;i++)for(int j=0;j<i;j++){
  auto &a=pool[i],&b=pool[j],&winner=a.F()>b.F()?a:b;
  if(a.p==b.p)continue;
  pairs++;
  double high=winner.F();
  for(int d=0;d<2;d++){
   vector<int> ans;
   for(double price:{1.,1.35,2.0}){
    double v=fringe.solve(a.p,b.p,winner.invQG,price,d,ans);
    if(ans.empty()||!validOrder(ans))abort();
    State live;live.init(ans);
    double check=live.G*winner.invQG-.002*live.E-(live.cost-anchorCost)*INV_B*price;
    if(abs(v-check)>1.e-8)abort();
    if(live.cost>B)continue;
    ++count;mixed+=ans!=a.p&&ans!=b.p;
    if(live.F()>high)high=live.F();
    if(live.F()>base+1.e-10)++recorded;
    break;
   }
  }
  top=max(top,high);
  up+=high>winner.F()+1.e-10;
  if(i==1&&j==0)duo=pts(high)-pts(winner.F());
  gain+=pts(high)-pts(winner.F());
 }
 top=max(top,base);
 fprintf(stderr,"fringeAudit %d %d %d %d %d %lld %d %.6f %.12g %.12g %.12g %.12g\n",pairs,count,mixed,up,recorded,fringe.states,fringe.calls,elapsed()-now,gain,duo,pts(base),pts(top)-pts(base));
}
