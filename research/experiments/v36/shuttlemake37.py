def shuttle37(track=True):
    add('static void anneal(State&s,RNG&rng,double deadline',inc('../v37/shuttle'))
    add(' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);',' RNG stepRng(rng.s^0x38b14acce7ULL);')
    add('   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);','''   if(soft&&shuttle.period&&frac>=shuttle.start&&frac<shuttle.stop&&!(iters&(shuttle.period-1)))
    accepted+=shuttle.drive(s,win,stepRng,price,pressure,1./invT);''')
    if track:
        add(' int period=atoi(envs("SHPERIOD","8192"));',' long long seen=0,usable=0,won=0,over=0,longer=0,multi=0,distance=0;')
        add('  if(solve(s,w,l,l+size,side,p,price,pressure,heat*temp,r.next())<bad/2)return false;','  seen++;')
        rep('  return (p||parts)&&apply(s,w,price,pressure,temp*coins[r.next()&4095]);','''  ++usable;
  bool changed=(p||parts)&&apply(s,w,price,pressure,temp*coins[r.next()&4095]);
  if(changed)++won,over+=parts>0,longer+=parts>=2,multi+=parts>=3,distance+=z-index;
  return changed;''')
        add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"SHUTTLE %lld %lld %lld %lld %lld %lld %lld\n",shuttle.seen,shuttle.usable,shuttle.won,shuttle.over,shuttle.longer,shuttle.multi,shuttle.distance);''')
