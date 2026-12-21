exec(open("islands.py").read())
cut(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){','};\n\nstatic void polish',inc('alternating'))
rep('  int n=min({N,126,span/2+rng.range(span)});','  int n=2*min((N-1)/2,number)+1;')
rep('w.calls,w.objects,w.length,w.joined,w.won','w.calls,w.visits,w.checked,w.joined,w.won')
