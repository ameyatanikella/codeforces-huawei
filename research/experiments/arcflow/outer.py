from pathlib import Path
d=Path('research/experiments/arcflow')
s=(d/'flow.inc').read_text().replace(' double freq[M]={};',''' double freq[M]={};
  double fee[505][M],pen[505][M]={},adjust[505][M];
  int rounds=atoi(envs("OUTER","3"));
  double rate=atof(envs("BLEND",".6")),constraint=atof(envs("ARC",".32"));
  for(int u=0;u<N;u++)for(int j=0;j<bins;j++){
   int k=(j*N/bins+(j+1)*N/bins)/2;
   fee[u][j]=(PIN[u]*(blend*s.PO[k]+(1-blend)*double(s.PO[N])*k/N)+O[u]*(blend*(s.PP[N]-s.PP[k])+(1-blend)*double(s.PP[N])*(N-k)/N))*INV_B;
  }
  for(int round=0;round<rounds;round++){''').replace('  for(auto&e:edges)prob', '''  if(round+1>=rounds||elapsed()>stop)break;
  double length[M+1]={},pin[M+1]={};
  for(int u=0;u<N;u++)for(int j=0;j<bins;j++){
   length[j+1]+=O[u]*loc[u][j];pin[j+1]+=PIN[u]*loc[u][j];
  }
  for(int j=0;j<bins;j++)length[j+1]+=length[j],pin[j+1]+=pin[j];
  for(int u=0;u<N;u++){
   double bound[M]={};
   for(int v:pred[u]){
    double p=0;
    for(int j=bins-1;j>=0;--j){bound[j]+=p;p+=loc[v][j];}
   }
   for(int v:succ[u]){
    double p=0;
    for(int j=0;j<bins;j++){bound[j]+=p;p+=loc[v][j];}
   }
   for(int j=0;j<bins;j++){
    double target=(PIN[u]*.5*(length[j]+length[j+1])+O[u]*(pin[bins]-.5*(pin[j]+pin[j+1])))*INV_B;
    double dc=rate*(target-fee[u][j]),db=rate*(bound[j]-pen[u][j]);
    fee[u][j]+=dc;pen[u][j]+=db;
    adjust[u][j]=exp(clamp(-.5*(toll*dc+constraint*unit*db)/T,-8.,8.));
   }
  }
  for(auto&e:edges)for(int j=0;j<bins;j++)e.mass[j]*=adjust[e.a][j]*adjust[e.b][j];
  }
  for(auto&e:edges)prob''')
(d/'outer.inc').write_text(s)
for tool in ('plug','testflow'):
 t=(d/(tool+'.py')).read_text().replace("d/'flow.inc'","d/'outer.inc'").replace('solver_arcflow.cpp','solver_timeflow.cpp').replace('measure.cpp','diagnose.cpp')
 exec(t)

Path('research/sources/former_names/solver_channel.cpp').write_text(Path('research/sources/former_names/solver_timeflow.cpp').read_text().replace('AMP",".62"','AMP",".7"'))
