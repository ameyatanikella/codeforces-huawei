exec(open('watchearlier.py').read())
add('static void anneal(State&s,RNG&rng,double deadline',inc('../v37/interleave'))
add(' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);',' RNG weaveRng(rng.s^0x9137581ULL);')
add('   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);','''   if(soft&&weave.period&&frac>=weave.start&&frac<weave.stop&&!(iters&(weave.period-1)))
    accepted+=weave.drive(s,&win,weaveRng,price,pressure,1./invT);''')
add(' int tracks=atoi(envs("TRACKS","5")),style=atoi(envs("GROUP","2"));',' long long calls=0,cells=0,wins=0,branches=0,across=0;')
rep('  if(search(price,pressure)<=bad/2)return false;', '  calls++;cells+=size;if(search(price,pressure)<=bad/2)return false;')
add('  int q[505],a=l;', '''  int broken=0,widest=0;
  for(int i=0;i<m;i++){
   broken+=i?path[i]!=1+path[i-1]:path[i]!=0;
   widest=max(widest,abs(path[i]-i));
  }
  wins++;branches+=broken;across+=broken>=5&&widest>=3;''')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"WEAVE %lld %lld %lld %lld %lld\n",weave.calls,weave.cells,weave.wins,weave.branches,weave.across);''')
