exec(open('v37base.py').read())
exec(open('observe37.py').read())
add('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){',inc('../v37/excursion'))
add(' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);',' Excursion exc;')
add('   if(soft&&dual.mode&&frac>=dual.start','   if(soft)exc.finish(s,win,iters,frac>=stopsoft);')
rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft)exc.open(s,win,iters,frac,price,pressure,invT);''')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"PATH %lld %lld %lld %lld %lld %lld %.8f %.8f\n",exc.total,exc.commit,exc.good,exc.changes,exc.flips,exc.deep,exc.gain,exc.net);''')
