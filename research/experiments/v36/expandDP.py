def expand(diagnostic=False):
 add('struct Trellis{',inc('projection'))
 add(' void solve(State&s,double stop){',inc('shelfrows'))
 rep('  copy_n(s.p.data(),N,p[n]);int r=n+1;','  copy_n(s.p.data(),N,p[n]);int r=expose(s,n+1);')
 if diagnostic:
  add('  fill_n(bits,r,0);fill_n(trace,r,0);','''  for(int j=0;j<r;j++){
   bool used[505]={};
   for(int k=0;k<N;k++){
    int u=p[j][k];if(u>=N||u<0||used[u])abort();
    for(int z:pred[u])if(!used[z])abort();
    used[u]=true;
   }
  }''')
