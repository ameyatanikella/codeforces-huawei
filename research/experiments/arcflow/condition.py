from pathlib import Path
d=Path('research/experiments/arcflow')
s=Path('research/sources/former_names/solver_channel.cpp').read_text()
s=s.replace('static int useMap;', '''static int useMap;
static float positionMass[505][505][24],spread[505];
static double orient,offsetMass;
static int posBin[505];''')
s=s.replace(' model.infer(s,stop);',''' model.infer(s,stop);
 orient=atof(envs("ORIENT","1.6"));offsetMass=atof(envs("OFFSET",".4"));
 for(int i=0;i<N;i++)posBin[i]=i*model.bins/N;
 for(auto&e:model.edges){
  int u=e.a,v=e.b;
  double q=0;for(int t=0;t<model.bins;t++)q=max(q,e.mass[t]);
  for(int t=0;t<model.bins;t++){
   double z=e.mass[t]+(t?e.mass[t-1]*.28:0)+(t+1<model.bins?e.mass[t+1]*.28:0);
   positionMass[u][v][t]=sqrt(z/(q+.035));
  }
 }
 for(int u=0;u<N;u++){
  double mix=0;for(int t=0;t<model.bins;t++)mix+=model.loc[u][t]*model.loc[u][t];
  spread[u]=sqrt(mix);
 }''')
s=s.replace('  int entry=((penV<=penU?2:1)<<16)|v;', '''  auto *q=positionMass[u][v];
  double toU=q[posBin[i]],toV=q[posBin[j]];
  int entry=((penV-penU<=orient*model.unit*(toU-toV)?2:1)<<16)|v;''')
s=s.replace('if(useMap&2)value+=amp*priorLink[u][v];','''if(useMap&2)value+=amp*priorLink[u][v]+offsetMass*(max(toU,toV)-.45*spread[v]);''')
Path('research/sources/former_names/solver_conditional.cpp').write_text(s)
