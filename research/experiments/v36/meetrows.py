exec(open('post36base.py').read())
add('int main(int argc,char**argv){',inc('meetrows'))
rep('  static Band w;w.apply(st,rng,t+TL);printf("%lld %lld %lld %lld %lld",w.calls,w.objects,w.length,w.joined,w.won);','''  meet.optimize(st,rng,t+TL);
  printf("%lld %lld %lld %lld %lld %lld %lld",meet.runs,meet.scans,meet.cells,meet.paths,meet.valid,meet.records,meet.wide);''')
