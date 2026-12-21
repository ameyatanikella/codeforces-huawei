inject('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){','''
static double launch=atof(envs("SKIP","0")),endTemp=atof(envs("FREEZE","0")),rateFactor=atof(envs("RATE","1")),extraP=atof(envs("COST","1")),maxAdj=atof(envs("MAX","1")),finishAt=atof(envs("END",".82"));
static int spins=atoi(envs("SPINS","0"));''')
change('double cutoff=.82;', 'double cutoff=finishAt;')
change('double frac=(t-start)*invDur;fraction=frac;', '''double frac=(t-start)*invDur;
   frac+=launch*(1-frac);
   fraction=frac;
   if(spins&&frac>.5&&!(iters&65535)&&!BEST.p.empty()&&BEST_F>s.F()+spins/invT){
    s=BEST;win.total=0;win.init(s);
   }''')
change('price=1.0+initprice','price=1.0+extraP*initprice')
change('double target=factor','double target=rateFactor*factor')
change('adj=clamp(adj+step,-1.8,1.0);','adj=clamp(adj+step,-1.8,maxAdj-endTemp*max(0.,(frac-.63)/.37));')
change(' BADN=0;\n}', ' fprintf(stderr,"cycles %ld %ld\\n",iters,accepted);\n BADN=0;\n}')
