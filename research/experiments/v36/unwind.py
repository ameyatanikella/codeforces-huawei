exec(open('counter.py').read())
add('static void anneal(State&s,RNG&rng,double deadline',inc('relaxation'))
rep(' const double grantW=0.76,startCredit=origin+.01,gateW=1,radiusW=1.5;', ''' ProgressClock allocation;
 origin=atof(envs("ORIGIN",".469"));
 const double grantW=0.76,gateW=1,radiusW=1.5;''')
rep('fraction>=startCredit','fraction>=origin+.01')
rep('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;
   if(mainPass&&shortlist){
    frac=allocation.progress(frac);
    if(!(iters&16383))allocation.observe(s,win.total,price,soft?pressure:0.,invT);
   }
   fraction=frac;''')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"WARP %.7f %.7f %.7f %.7f %.7f %.7f %.7f %d\n",allocation.reached[0],allocation.reached[1],allocation.reached[2],allocation.reached[3],allocation.minRate,allocation.maxRate,origin,allocation.count);''')
