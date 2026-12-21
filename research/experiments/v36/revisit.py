exec(open("reach.py").read())
add("static Trellis net;",inc("revisit"))
rep('envs("PAST","-.74")','envs("PAST","2.7")')
rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));', '''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&!(iters&2047)&&revisit.move(s,rng,win,iters,frac,price,pressure,1./invT)){
    for(int k=0;k<N;k++)hist[s.p[k]]=s.at(k+1);
    updateCoalitions(s,rng);refreshBad(s);
   }''')
add('    double oldscore=BEST_F,tm=elapsed();','''    fprintf(stderr,"VISITS %d %d %lld %lld %g %g\\n",revisit.rounds,revisit.moved,revisit.volume,revisit.totalAge,revisit.diff,revisit.merc);''')
