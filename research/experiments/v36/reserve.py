exec(open("islands.py").read())
add('static void polish(State&s,double deadline){',inc('reserve'))
rep('  static Band w;w.apply(st,rng,t+TL);','  static Reserve w;w.apply(st,rng,t+TL);')
rep('w.calls,w.objects,w.length,w.joined,w.won','w.calls,w.attempt,w.legal,w.all,w.won')
