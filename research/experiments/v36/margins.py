exec(open('interleave.py').read())
exec(open('margnet.py').read())
exec(open('margapply.py').read())
rep('  static Band w;w.apply(st,rng,t+TL);', '''  FILE*archiveFile=fopen(getenv("BATCHFILE"),"rb");
  if(!archiveFile||fread(&net.n,sizeof(int),1,archiveFile)!=1||net.n<1||net.n>=net.M)return 4;
  if(fread(net.p,sizeof(net.p[0]),net.n+1,archiveFile)!=(unsigned)net.n+1)return 5;
  fclose(archiveFile);
  for(int i=net.n/12;i<net.n;i+=max(1,net.n/7)){
   State p;p.init(vector<int>(net.p[i],net.p[i]+N));memory0.update(p);
  }
  State init;init.init(vector<int>(net.p[net.n],net.p[net.n]+N));
  double tt=elapsed();net.solve(init,tt+1.);
  double prep=elapsed()-tt;
  if(abs(init.F()-st.F())>1e-7||!net.complete)return 7;
  t=elapsed();
  static Band w;w.apply(st,rng,t+TL);
  printf("%lld %lld %lld %lld %.8f %.8f ",w.changed,w.extensions,w.setsMatched,w.closeCount,w.advanced,prep);''')
rep(' int width=level(20,200,382,675),degree=level(21,10,17,24)', ' int width=atoi(envs("WIDTH","375")),degree=atoi(envs("DEG","16"))')
