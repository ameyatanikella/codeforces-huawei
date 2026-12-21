exec(open('b11.py').read().rsplit('put("lab.cpp")',1)[0])
pre('static int nextK,stepK;', '''static int deepK,deepTrials,shallowK,shallowTrials;static double deepCap;''')
pre(' const int liftR=5;', ''' deepK=atoi(envs("DK","5"));deepTrials=atoi(envs("DT","30"));shallowK=stepK;shallowTrials=nextK;deepCap=atof(envs("CAP","0"));''')
rep('  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],stepK);','''  bool top=depth==prevDepth;
  int topK=top?shallowK:deepK;
  int u=s.p[g-1],v=s.p[g];int limit=min(PREFN[u],topK);''')
rep('  int n=min(invK,nr[v]);','  int n=min(topK,nr[v]);')
rep('  for(int t=0;t<nextK&&span;++t){','''  int attempts=top?shallowTrials:deepTrials;
  for(int t=0;t<attempts&&span;++t){''')
rep('  double bound=depth?-extension-limitR*scal:0.;','  double bound=depth?-extension-(limitR+deepCap*(prevDepth-depth)/layers)*scal:0.;')
rep('  double ceiling=depth?pruneR*scal:0.;','  double ceiling=depth?(pruneR+deepCap*(prevDepth-depth)/layers)*scal:0.;')
put("lab.cpp")
