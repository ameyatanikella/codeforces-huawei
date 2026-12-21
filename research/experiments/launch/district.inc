// Adapt the move threshold by local successor turnover. The full
// schedule still uses a common objective and one incumbent.
struct District{
 double activity[505],gain[505],average=0;
 int past[505],span,form;
 double rate,amp;
 void reset(const State&s){
  span=atoi(envs("SPAN","25"));amp=atof(envs("AMP",".34"));form=atoi(envs("FORM","0"));
  rate=atof(envs("RATE",".12"));
  for(int i=0;i<N;i++){
   past[s.p[i]]=s.at(i+1);activity[i]=0;gain[i]=1;
  }
 }
 void observe(const State&s,double f){
  double used[505]={},count[505]={},g=0;
  for(int i=0;i<N;i++){
   int u=s.p[i],id=(form&1)?u:i/span;
   int v=s.at(i+1);
   used[id]+=v!=past[u];g+=v!=past[u];past[u]=v;
   ++count[id];
  }
  average+=rate*(g/N-average);
  for(int i=0;i<N;i++)if(count[i]){
   activity[i]+=rate*(used[i]/count[i]-activity[i]);
   double prior=.025+.25*average;
   double x=log((prior+average)/(prior+activity[i]));
   gain[i]=exp(clamp(amp*x,-.49,.49));
  }
 }
 double threshold(const State&s,const Move&m){
  if(form&1){
   auto get=[&](int k){return gain[s.p[k]];};
   return (get(m.a)+get(m.b<0?m.c:m.b)+get(m.c))/3.;
  }
  return (gain[m.a/span]+gain[(m.b<0?m.c:m.b)/span]+gain[m.c/span])/3.;
 }
} localTemp;
