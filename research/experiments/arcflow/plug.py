from pathlib import Path
d=Path('research/experiments/arcflow')
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('struct LinkHistory{',(d/'flow.inc').read_text().replace('"TAU",".14"','"TAU",".065"')+'''
static double priorLink[505][505],amp;
static int useMap;
static void guide(const State&s,double stop){
 if(!useMap)return;
 model.infer(s,stop);
 for(int u=0;u<N;u++){
  for(int v=0;v<N;v++)priorLink[u][v]=sqrt(model.prob[u][v]);
  if(useMap&2){
   auto &row=preferred[u];
   auto z=[&](int v){return weight[u][v]-alpha*bid[v]+amp*model.unit*priorLink[u][v];};
   sort(row.begin(),row.end(),[&](int a,int b){return z(a)>z(b);});
   copy(row.begin(),row.end(),PREF.begin()+24*u);
  }
 }
}
struct LinkHistory{''')
s=s.replace('  int k=count++;\n  while(k&&key','  if(useMap&2)value+=amp*priorLink[u][v];\n  int k=count++;\n  while(k&&key')
s=s.replace('double x=weight[u][v]-alpha*res[u];','double x=weight[u][v]-alpha*res[u]+((useMap&2)?amp*model.unit*priorLink[u][v]:0.);')
s=s.replace('   anneal(cur,rng,TL*(N<50?', '''   if(N>=50&&cur.cost<=B){
    useMap=atoi(envs("GUIDE","3"));amp=atof(envs("AMP",".62"));
    guide(cur,TL*.24);
    if(useMap&1){
     for(double f:{.0,.09,.35,.85,1.7}){
      int k=0;
      auto p=listSchedule([&](int last,int v){
       int j=min(model.bins-1,k*model.bins/N);
       double bonus=last<0?0:priorLink[last][v]+.22*(sv(last,v)/QG_EST-.002*rv(last,v))/model.unit;
       return f*(bonus+.12*sqrt(model.loc[v][j]))-1.9*model.centroid[v]/N-.65*max(0.,model.centroid[v]-k)/N;
      },[&](int u){++k;});
      if(validOrder(p)&&fullCost(p)<=B&&scoreF(p)>cur.F())cur.init(p);
     }
    }
   }
   anneal(cur,rng,TL*(N<50?''')
s=s.replace('  bins=min(M,','  bins=min(N,min(M,').replace('envs("BINS","16")));','envs("BINS","16"))));')
Path('research/sources/former_names/solver_arcflow.cpp').write_text(s)
