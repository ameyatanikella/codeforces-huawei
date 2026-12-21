exec(open("adjusted.py").read())
add('static void anneal(State&s,RNG&rng,double deadline',inc('twopath'))
rep('  if(shortlist&&iters%GRate==0){','''  if(soft&&(iters&(pair0.period-1))==59&&fraction>pair0.begin&&fraction<pair0.finish){
   if(pair0.run(s,rng,win,price,pressure,invT)){
    ++accepted;double prev=BEST_F;if(!win.total)offerBest(s);
    pair0.records+=BEST_F>prev;
   }
   continue;
  }
  if(shortlist&&iters%pair0.old==0){''')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ', ''' if(mainPass&&shortlist)fprintf(stderr,"PAIR %lld %lld %lld %lld %lld %lld %lld\\n",pair0.scans,pair0.distinct,pair0.accept,pair0.double0,pair0.far,pair0.better,pair0.records);''')
rep('const int chance=8, GRate=256;', 'const int chance=8;')
