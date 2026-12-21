def dynamics():
 add('static void anneal(State&s,RNG&rng,double deadline',inc('onset'))
 rep(' const double grantW=0.76,startCredit=origin+.01,gateW=1,radiusW=1.5;', ''' static Flow flow;
 origin=flow.style?flow.last:flow.idle;
 const double grantW=0.76,gateW=1,radiusW=1.5;''')
 rep('if(fraction>=startCredit&&','if(fraction>=origin+.01&&')
 add('   if(mainPass&&shortlist)net.save(s,frac);','   if(mainPass&&shortlist&&!(iters&16383))flow.observe(s,frac);')
 rep('    if(ema<0)ema=ratio;', '''    if(mainPass&&shortlist)ratio*=flow.response;
    if(ema<0)ema=ratio;''')
 add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"TRIGGER %.7g %.7g %.7g %d\n",origin,flow.nov,flow.turn,flow.periods);''')
