exec(open("preferences.py").read())
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc("mentor").replace(',maximum=0,worst=0','').replace('  double until=elapsed()+45.;',''))
rep('net.frequencies();static Band w;w.apply(st,rng,t+TL);', 'net.frequencies();static Band w;w.mentor(st,rng);return 0;')
