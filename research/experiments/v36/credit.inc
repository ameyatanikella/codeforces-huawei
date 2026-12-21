// Estimate utility from appearances after an interval, including requests
// that were not proposed explicitly but did survive other edits.
struct Priorities{
 struct State0{
  int epoch,context;
  float count,holds,hits,spent;
 };
 State0 score[505][505];
 int epoch=0;
 double benefit=atof(envs("REWARD",".38")),novelty=atof(envs("EARLY",".8")),cost=atof(envs("CROWD",".46")),keep=atof(envs("LIFE0","0"));
 double fade=atof(envs("FORGET",".93")),eps=atof(envs("PSEUDO","1.42"));
 int reset=atoi(envs("CONTEXT","1")),scope=atoi(envs("SUPPORT","1"));
 double lg[1025],q[26];
 ll moved=0,recur=0,reshuffle=0,total=0;
 Priorities(){
  for(int i=0;i<=1024;i++)lg[i]=log1p(.125*i);
  for(int i=0;i<=24;i++)q[i]=1./(1.+i*.75);
 }
 void update(const State&s){
  ++epoch;
  for(int k=0;k+1<N;k++){
   auto&a=score[s.p[k]][s.p[k+1]];
   if(a.epoch!=epoch-1){a.hits++;moved++;recur+=a.epoch>0;}
   a.holds++;a.epoch=epoch;
  }
 }
 double val(const State&s,int u,int v){
  auto&a=score[u][v];
  int c=1+((s.at(s.pos[u]+1)+1)<<10)+s.at(s.pos[v]-1)+1;
  if(reset&&a.context!=c){a.context=c;a.spent=0;reshuffle++;}
  ++total;
  a.hits*=fade;a.holds*=fade;a.spent*=fade;a.count*=fade;
  double t=scope?a.count:a.spent;
  auto l=[&](double z){return lg[min(1024,int(8*z))];};
  double bonus=novelty/sqrt(1.+a.spent);
  return bonus+benefit*l(a.hits*2.5/(eps+.25*t))+keep*l(a.holds)-cost*l(t);
 }
 void issued(const State&s,int u,int size){
  for(int j=0;j<min(size,PREFN[u]);j++){
   int v=PREF[24*u+j]&65535;
   auto&a=score[u][v];a.count+=q[j];a.spent+=q[j];
  }
 }
} charges;
