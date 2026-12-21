exec(open("counter.py").read())
add('static void anneal(State&s,RNG&rng,double deadline',inc("corridor"))
add(' for(;;iters++){', ''' Corridor corridor;
 RNG junctionRNG(rng.s^0x5c083aUL);''')
add('   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);','''   if(soft&&!win.freeAll&&frac>=corridor.begin&&frac<corridor.end&&!(iters&(corridor.stride-1))){
    if(corridor.step(s,win,junctionRNG,price,pressure,invT)){
     ++accepted;
     if(!win.total)offerBest(s);
    }
   }''')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"JUMP %lld %lld %lld %lld %lld %lld\n",corridor.calls,corridor.probes,corridor.viable,corridor.chosen,corridor.freeing,corridor.travelled);''')
