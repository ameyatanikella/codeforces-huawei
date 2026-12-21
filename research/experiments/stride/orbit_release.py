exec((Path(__file__).parent/'orbit2.py').read_text())
a=s.index(' // Run several walks')
b=s.index(' double at=-1.',a)
s=s[:a]+'''
 // Orbit: split the warm trajectory into two competing walkers. Each gets
 // independent position, feasibility and temperature feedback. Both see
 // the same prefix trellis and the best links found by the other walker.
 struct Walker{
  State route;
  WindowPenalty w;
  double best=-1e20,feedback=0.,smooth=-1.,weight=1.;
  int prev[505],goal[505];
 };
 static Walker runners[2];
 int active=0,count=soft&&N>=80?2:1;
 constexpr double split=.80,join=.75,begin=.39,attraction=.35,exchange=4.;
'''+s[b:]
change('    invT*=1+((active==0?1:-1)*biasT);','')
change('atof(envs("CUT",".914"))','.914')
change('if(mate&&exchange>0&&b.best>a.best+exchange*scal&&frac>at+.08){','''// Reseed a trailing walker at most once per 8% of the schedule.
       if(mate&&b.best>a.best+exchange*scal&&frac>at+.08){''')
change('if(mate&&!m.type){','''// Give a small temporary bonus for net links restored. The true
  // incumbent uses only original, unmodified contest scores.
  if(mate&&!m.type){''')
