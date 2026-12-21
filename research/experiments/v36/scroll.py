exec(open('adjusted.py').read())
add('static void anneal(State&s,RNG&rng,double deadline',inc('scroll'))
add('  extension=recovery/invT;', '''  if(soft){
   if((iters&(scroll.arrive-1))==0)scroll.save(s);
   if((iters&(scroll.period-1))==7&&fraction>=scroll.begin&&fraction<scroll.end){
    if(scroll.run(s,rng,win,pressure,price,invT)){
     ++accepted;double prev=BEST_F;if(!win.total)offerBest(s);
     scroll.marked+=BEST_F>prev;
    }
    continue;
   }
  }''')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ', ''' if(mainPass)fprintf(stderr,"SCROLL %lld %lld %lld %lld %lld %lld %lld\\n",scroll.calls,scroll.probes,scroll.wins,scroll.good,scroll.changes,scroll.wins6,scroll.marked);''')
