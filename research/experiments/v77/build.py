from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
def edit(a,b):
 global s
 assert s.count(a)==1,a
 s=s.replace(a,b)
edit('static inline bool quick(','''static int zone[505],nz;
static void selectZone(const State&s,RNG&r,int size,int graph){
 bool seen[505]={};
 auto add=[&](int v){if(v>=0&&v<N&&!seen[v]&&nz<size)seen[v]=true,zone[nz++]=v;};
 nz=0;add(BADA[r.range(BADN)]);
 for(int j=0;j<nz&&nz<size;j++){
  int u=zone[j],i=s.pos[u];
  add(s.at(i+1));add(s.at(i-1));
  for(int k=0;k<graph;k++)add(tableQ[u][r.range(32)]&65535);
 }
}
static inline bool quick(''')
for a in ['a','r']:
 edit(f' if(int({a}>>56&15)<activeP&&na)u=active',f' if(nz&&({a}>>61)<6)u=zone[({a}>>16&65535)*nz>>16];\n else if(int({a}>>56&15)<activeP&&na)u=active')
edit(' double nextMerge=.625;', ''' RNG local(rng.s^74589);
 int radius=atoi(envs("SIZE","48")),graph=atoi(envs("GRAPH","1"));
 double amp=atof(envs("AMP","0.4")),temp=1;
 double nextMerge=.625;''')
edit('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   if(soft&&BADN&&!(iters&16383)){
    nz=0;temp=1;
    if(frac>.38&&frac<.94&&!(iters&32768)){
     selectZone(s,local,min(radius,N),graph);
    }
   }
   temp=nz?1+amp*(1-(iters&16383)/16384.):1.;
   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj)*temp);''')
Path('research/sources/former_names/solver_v77.cpp').write_text(s)
