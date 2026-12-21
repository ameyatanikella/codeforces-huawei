exec(open('base.py').read())
pre(' const double lose=2.4;', ''' double when=atof(envs("WHEN",".34")),mix=atof(envs("MIX","1")),direct=atof(envs("DIRECT","1"));
 const int use=atoi(envs("USE","3"));''')
pre('    if((iters&8191)==0)updateCoalitions(s,rng);','''    if(mainPass&&frac>when){
     when=2;
     double observed=max(1.,s.G+Qsum);
     double priorG=max(1.,QG_EST);
     edgePrices(direct/(mix*observed+(1-mix)*priorG));
     if(use&1){makeCandidates();for(int u=0;u<N;u++){rerank(s,u);fillQ(u,shortlist);}}
     if(use&2)prepareIncoming();
    }''')
put()
