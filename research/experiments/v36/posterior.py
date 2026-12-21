exec(open("adjusted.py").read())
coefs=Path('posterior_weights.txt').read_text().strip().splitlines()
assert len(coefs)==12
add('static void rerank(const State&s,int u)', '''static float advice0[505][505]={};
static double policyMix=atof(envs("PUSH",".36"));''')
add('  int k=count++;\n  while(k&&key[k-1]<value){', '  value+=policyMix*advice0[u][v];')
add("static bool chainStep",inc('posterior').replace('static Posterior book0;',''))
add('static void anneal(State&s,RNG&rng,double deadline',inc('distribution').replace("COEFFICIENTS",',\n'.join('{'+a+'}'for a in coefs)))
add('   if(mainPass&&shortlist)net.save(s,frac);','''   if(mainPass&&shortlist&&!(iters&(draw0.period-1))){
    draw0.observe(s,frac,shortlist);
   }''')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ', ''' if(mainPass&&shortlist)fprintf(stderr,"DISTR %d %d %lld %lld %lld %.5f\\n",draw0.h.seen,draw0.updates,draw0.candidates,draw0.newOut,draw0.newIn,draw0.total);''')
