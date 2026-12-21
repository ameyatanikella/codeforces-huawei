exec(open("adjusted.py").read())
add('static void rerank(const State&s,int u)', inc('clearing'))
rep('  int k=count++;\n  while(k&&key[k-1]<value){','''  value-=clearing.weight*clearing.fee[u][v];
  int k=count++;
  while(k&&key[k-1]<value){''')
rep('envs("WEIGHT","1.7")','envs("WEIGHT","1.02")')
rep('envs("BASE","0")','envs("BASE",".68")')
add('static void anneal(State&s,RNG&rng,double deadline',inc('locale'))
add('    if((iters&511)==0){','    if(mainPass&&frac>=exchange0.next)exchange0.update(s,rng,frac,shortlist);')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ', ''' if(mainPass&&shortlist)fprintf(stderr,"MKT %lld %lld %lld %lld %lld\\n",exchange0.cycles,exchange0.arcs,exchange0.banned,exchange0.changed,exchange0.total);''')
