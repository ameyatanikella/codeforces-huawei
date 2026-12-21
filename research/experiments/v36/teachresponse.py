exec(open('teachposterior.py').read())
rep('void inspect(string name',inc('response')+'\nvoid inspect(string name')
rep(' h.seen=0;h.base();',' h.seen=0;h.base();memset(&boot,0,sizeof boot);')
rep('int a,b;Posterior::Feature f;', 'int a,b;array<float,43> f;')
rep('  auto cur=s.p;s.init(cur);','''  for(int j=boot.seen;j<k;j+=28)boot.add(t,j,min(k,j+28));
  for(int i=0;i<N;i++)for(int j=0;j<N;j++)boot.a[i][j].warm=boot.a[i][j].cold=0;
  for(int h=0;h<k;h++)for(int x=0;x<N-1;x++){
   auto&d=boot.a[t[h].id[x]][t[h].id[x+1]];
   if(2*h<k)d.warm++;else d.cold++;
  }
  auto cur=s.p;s.init(cur);''')
rep('   edges.push_back({u,v,h.feature(s,u,v)});','''   auto f=h.feature(s,u,v);
   Item e{u,v,{}};copy(f.begin(),f.end(),e.f.begin());boot.attach(e.f,u,v,stage*.01);edges.push_back(e);''')
rep('fwrite(edges[a].f.data(),4,h.dim,target)','fwrite(edges[a].f.data(),4,43,target)')
