exec(open("post36base.py").read())
add('static void anneal(State&s,RNG&rng,double deadline','''static double inflection=atof(envs("BEGIN",".69")),reluc=atof(envs("RELU","-.86"));''')
rep('double frac=(t-start)*invDur;fraction=frac;', 'double frac=inflection+(1-inflection)*(t-start)*invDur;fraction=frac;')
rep('double invT=1.0/T0,adj=0.0;', 'double invT=1.0/T0,adj=reluc;')
rep('  static Band w;w.apply(st,rng,t+TL);printf("%lld %lld %lld %lld %lld",w.calls,w.objects,w.length,w.joined,w.won);','''  net.start=net.next=inflection;
  anneal(st,rng,t+.94*TL);
  double a=val(BEST);st=BEST;
  if(net.n)net.solve(st,t+.988*TL);
  printf("%lld %lld %lld %.10f %.10f",ci,cc,hit,a,val(BEST));
  polish(st,t+TL);''')
