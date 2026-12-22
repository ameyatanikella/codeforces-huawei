from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace(' int brk[505]={};',''' int brk[505]={};
 int low[505],high[505],support[505][505]={};
 int spread=atoi(envs("SPREAD","4")),seen=0;
 double bonus=atof(envs("PRIOR",".3")),strength=atof(envs("BOUND",".75"));
 bool limit=false;
 void learn(const State&s){
  for(int i=0;i<N;i++)low[s.p[i]]=high[s.p[i]]=i;
  int from=max(0,net.n-atoi(envs("SAMPLE","720")));
  for(int i=net.n-1;i>=from;i-=11){
   seen++;
   for(int j=0;j<N;j++){
    int a=net.p[i][j];low[a]=min(low[a],j);high[a]=max(high[a],j);
    if(j+1<N)support[a][net.p[i][j+1]]++;
   }
  }
 }
 double vote(int a,int b)const{return a==N||b==N||!seen?0:double(support[a][b])/seen;}
 ''')
s=s.replace('mix*memory0.strength(a,b);','mix*(.5*memory0.strength(a,b)+.5*vote(a,b));')
s=s.replace('    int u=s.p[k];own[u]=i;low=max(low,lo[u]-k+a);high=min(high,hi[u]-k+a);','''    int u=s.p[k];own[u]=i;low=max(low,lo[u]-k+a);high=min(high,hi[u]-k+a);
    if(limit){
     low=max(low,min(k,this->low[u]-spread)-k+a);
     high=min(high,max(k,this->high[u]+spread)-k+a);
    }''')
s=s.replace('    double z=delta-disp*unit', '''    int t0=d.last,t1=job[j].from;
    double z=delta+unit*bonus*(rev?vote(t1,t0):vote(t0,t1))-disp*unit''')
s=s.replace('  while(elapsed()<stop){\n   auto [l,r]=select(s,rng);', '''  learn(s);
  int phase=0;
  while(elapsed()<stop){
   limit=rng.uni()<strength;
   width=min(768,atoi(envs("W","24"))<<(phase++%4));
   auto [l,r]=select(s,rng);''')
Path('research/sources/former_names/solver_v64.cpp').write_text(s)
