exec(open("post36base.py").read())
add('int main(int argc,char**argv){',inc("unionwalk"))
rep('  static Band w;w.apply(st,rng,t+TL);printf("%lld %lld %lld %lld %lld",w.calls,w.objects,w.length,w.joined,w.won);','''  joint.optimize(st,rng,t+TL);
  printf("%lld %lld %lld %lld %lld %lld %lld",joint.runs,joint.scans,joint.recur,joint.valid,joint.records,joint.moved,joint.wide);''')
