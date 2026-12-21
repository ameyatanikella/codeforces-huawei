exec(open('views.py').read())
add(' void solve(State&s,double stop){',inc('folded'))
rep('  net.profile();t=elapsed();','  t=elapsed();')
cut('  static Band w;w.apply(st,rng,t+TL);printf','\n', '''  net.project(st,rng,t+TL);printf("%lld %lld %lld %lld %lld",net.stage,net.cells,net.steps,net.links,net.changed);''')
