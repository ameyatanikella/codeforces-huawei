exec(open("reach.py").read())
add('static void anneal(State&s,RNG&rng,double deadline',inc('gap')) if False else add('static Trellis net;',inc('gap'))
rep('    if((iters&8191)==0)updateCoalitions(s,rng);', '''    if((iters&8191)==0)updateCoalitions(s,rng);
    if(mainPass&&fraction>.035&&(iters&(recall.period-1))==0)recall.update(s,rng);''')
rep('  }else if(shortlist && (rng.s>>60)<(unsigned)mode){','''  }else if(recall.n&&int(rng.s>>24&15)<recall.ntry){
   if(!recall.draw(s,rng,m))continue;
  }else if(shortlist && (rng.s>>60)<(unsigned)mode){''')
add(' BADN=0;\n}', ''' if(recall.week)fprintf(stderr,"MEM %d %lld %lld %lld\\n",recall.week,recall.total,recall.cnt,recall.aligned);''')
