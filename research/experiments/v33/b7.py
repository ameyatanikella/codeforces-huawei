exec(open('b6.py').read().rsplit('put()',1)[0])
pre('static void makeCandidates(){',Path('transport.inc').read_text())
pre(' const double lose=2.4;', ''' const double fracT=atof(envs("TAU",".07")),mass=atof(envs("MASS",".8"));
 const int rounds=atoi(envs("PASSES","8"));''')
pre('     if(use&1){makeCandidates();for(int u=0;u<N;u++){rerank(s,u);fillQ(u,shortlist);}}','     balance(fracT*scal,mass,rounds);')
put()
