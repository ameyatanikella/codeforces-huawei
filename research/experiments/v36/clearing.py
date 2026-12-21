exec(open("adjusted.py").read())
add('static void rerank(const State&s,int u)',inc('clearing'))
rep('  int k=count++;\n  while(k&&key[k-1]<value){','''  value+=-clearing.weight*clearing.fee[u][v]+clearing.prior*min(1.,fee);
  int k=count++;
  while(k&&key[k-1]<value){''')
add('    if((iters&511)==0){','    if((iters&(clearing.interval-1))==0)clearing.update(s);')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ', ''' if(mainPass&&shortlist)fprintf(stderr,"TRADE %lld %lld %lld\\n",clearing.frames,clearing.pairs,clearing.bad);''')
