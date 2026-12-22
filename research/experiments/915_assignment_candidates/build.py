from pathlib import Path

d = Path(__file__).parent
base = Path('research/sources/former_names/solver_pathlk65_memo1024.cpp').read_text()
base = base.replace('static vector<int>assignment(', 'static double coverRegret[505][505];\nstatic vector<int>assignment(')
base = base.replace(' return p;\n}\nCW static vector<int>cycleCoverPath',''' for(int a=0;a<n;++a)for(int b=0;b<n;++b)
  coverRegret[a][b]=max(0.,sign*w[(size_t)a*n+b]-u[a+1]-v[b+1])/QG_EST;
 return p;
}
CW static vector<int>cycleCoverPath''')
common = base.replace(' makeCandidates();\n vector<pair', ' vector<pair')
common = common.replace(' if(N>10)jointSeeds',' makeCandidates();\n if(N>10)jointSeeds')
common = common.replace('return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];',
    '''auto rank=[&](int z){
   return weight[a][z]-alpha*bid[z]-.67*min(.012,mirrored?coverRegret[z][a]:coverRegret[a][z]);
  };
   return rank(x)>rank(y);''')
forcing = """ // Forcing a -> b displaces the currently matched owner of b.
 // Price the cheapest alternating return on a sparse reduced-cost graph.
 vector<vector<pair<int,double>>> incoming(n);
 for(int a=0;a<n;++a){
  int closest[20],count=0;
  for(int b=0;b<n;++b){
   if(p[b+1]-1==a||w[(size_t)a*n+b]<-.5e7)continue;
   double q=coverRegret[a][b];
   if(count==20&&q>=coverRegret[a][closest[19]])continue;
   int j=min(count++,19);
   count=min(count,20);
   while(j&&q<coverRegret[a][closest[j-1]])closest[j]=closest[j-1],--j;
   closest[j]=b;
  }
  for(int j=0;j<count;++j){
   int b=closest[j];
   incoming[p[b+1]-1].push_back({a,coverRegret[a][b]});
  }
 }
 for(int a=0;a<n;++a){
  double dist[505];
  fill(dist,dist+n,.012);
  using Label=pair<double,int>;
  priority_queue<Label,vector<Label>,greater<Label>> queue;
  queue.push({dist[a]=0.,a});
  while(!queue.empty()){
   auto [value,from]=queue.top();
   queue.pop();
   if(value!=dist[from])continue;
   for(auto [to,cost]:incoming[from]){
    double candidate=value+cost;
    if(candidate<dist[to])queue.push({dist[to]=candidate,to});
   }
  }
  for(int b=0;b<n;++b)coverRegret[a][b]+=.75*dist[p[b+1]-1];
 }
"""
for arm,src in [('reduced',common),('forcing',common.replace(' vector<int>nxt(n);',forcing+' vector<int>nxt(n);',1))]:
    (d/(arm+'.cpp')).write_text(src)
    cpu=src.replace(' if(!CPU_BUDGET)return wall;\n double cpu=double(clock()-CPU_START)/CLOCKS_PER_SEC;\n return max(cpu,wall*(4.75/4.82));',' return double(clock()-CPU_START)/CLOCKS_PER_SEC;')
    (d/(arm+'_cpu.cpp')).write_text(cpu)
