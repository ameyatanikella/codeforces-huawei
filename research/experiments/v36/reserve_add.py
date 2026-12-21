def reserve_rule(diag=True):
    code=inc('reserve')
    if not diag:
        code=code.replace(',average=0,tight=0,excess=0,inc=0','').replace(',samples=0,jumps=0,changes=0,epochs=0','').replace('  double old=pool;','').replace('  ++epochs;','')
        code=code[:code.index('  tight+=')]+code[code.index('  previous=count;prior=at;'):]
    rep('static double coins[4096];','static double coins[4096];\n'+code)
    rep('  double coin=coins[b&4095]*th;', '  double coin=reserve0.offer(coins[b&4095]*th);')
    rep(' carry=max(0.,ss);return true;', ' carry=reserve0.offer(max(0.,ss));return true;')
    rep('   double coin=carry>=0?carry:coins[rng.next()&4095]/invT;', '   double coin=carry>=0?carry:reserve0.offer(coins[rng.next()&4095]/invT);')
    add('  if((iters&255)==0){','''  if(reserve0.live&&accepted!=reserve0.previous)
   reserve0.moved(s,win,price,pressure,invT,accepted);''')
    rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   bool priorLive=reserve0.live;
   reserve0.reset(soft,frac,s,win,price,pressure,accepted);
   if(reserve0.live){
    if(!priorLive||!(iters&(reserve0.period-1)))reserve0.renew(invT);
    else reserve0.extra=reserve0.mix*reserve0.pool/invT;
   }''')
    add('  extension=recovery/invT;', '''  if(reserve0.live&&(iters&255)&&!(iters&(reserve0.period-1)))reserve0.renew(invT);'''+('''
  if(reserve0.live&&!(iters&63)){++reserve0.samples;reserve0.average+=reserve0.pool;}'''if diag else ''))
    if diag:
        add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist)fprintf(stderr,"RESERVE %ld %ld %ld %.8f %.8f %.8f %.8f\n",reserve0.epochs,reserve0.changes,reserve0.samples,reserve0.average,reserve0.tight,reserve0.excess,reserve0.inc);''')
