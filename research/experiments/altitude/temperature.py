# Temperatures estimated by how many different neighbors each node
# has occupied, not by a global step count. Penalize highly volatile links
# and let the rigid parts of a route move even at low aggregate mobility.
sub('static void anneal(','''struct Field {
 int last[505],prev[505],period,mode;
 double change[505],inc[505],heat[505],back[505],mean=0,beta,gain;
 void init(const State&s){
  mode=atoi(envs("RULE","0"));
  period=atoi(envs("INTERVAL","1024"));
  gain=atof(envs("GAIN","1.0"));beta=atof(envs("BETA",".06"));
  for(int i=0;i<N;i++){
   int u=s.p[i];last[u]=s.at(i+1);prev[u]=s.at(i-1);
   heat[u]=back[u]=1;change[u]=inc[u]=0;
  }
 }
 void update(const State&s,double frac){
  double total=0;
  for(int i=0;i<N;i++){
   int u=s.p[i],x=s.at(i+1),v=s.at(i-1);
   change[u]+=beta*((last[u]!=x)-change[u]);
   inc[u]+=beta*((prev[u]!=v)-inc[u]);
   last[u]=x;prev[u]=v;total+=change[u];
  }
  mean=total/N;
  double k=gain*min(1.,min(frac*7,(1.-frac)*8))/(mean+.027);
  for(int i=0;i<N;i++){
   heat[i]=clamp((mean-change[i])*k,-.75,1.);
   back[i]=clamp((mean-inc[i])*k,-.75,1.);
  }
 }
 double rate(const State&s,const Move&m)const{
  auto h=[&](int k){
   return (k?heat[s.p[k-1]]:0)+(k==N?0:back[s.p[k]]);
  };
  double x=h(m.a),y=h(m.b),z=h(m.c+1);
  if(mode==1)return 1.+max({x,y,z})*.5;
  if(mode==2)return 1.+min({x,y,z})*.5;
  return 1.+(x+y+z)*(1./6);
 }
} field;
static void anneal(''')
sub(' double nextMerge=.625;', ' double nextMerge=.625;field.init(s);')
sub('   if(soft&&dual.mode', '   if(soft&&!(iters&(field.period-1)))field.update(s,frac);\n   if(soft&&dual.mode')
sub('   // The widening gate', '''   if(!m.type)coin*=field.rate(s,m);
   // The widening gate''')
