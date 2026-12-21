exec(open("minimize.py").read())
def resolve(text,code,values={}):
 assert len(code)==22
 def choose(m):
  id=int(m[1])
  v=m[2+int(code[id])]
  return str(values.get(id,v))
 return re.sub(r'(?:level|set0)\((\d+),([\d.]+),([\d.]+),([\d.]+)\)',choose,text)
def clean(keep=0):
 global s
 trimbench()
 eliminate()
 # The new search replaces the historical splice and nested chart.
 cut('static State stash[64];','// Feedback is based on')
 rep('recent.save(peak);if(!(iters&524287))stash[ns++%64]=peak;', 'recent.save(peak);')
 cut('// Parse nested block reversals','static void mergeChains')
 cut('    const double f=.966;', '  State s=BEST.p.empty()', '   }\n  }\n')
 rep('   int loops=0;','')
 rep(',until=.974;', ';')
 rep('   int len=24,cap=2,skip=1;', '')
 rep('    w.apply(cur,rng,TL*.961);','    w.apply(cur,rng,TL*.98);')
 rep('   if(!validOrder(p))abort();','   if(!validOrder(p))return;')
 if not keep:
  rep('static long long cc=0,ci=0,hit=0;', '')
  rep('cc++;ci+=depth==prevDepth;', '')
  rep(' cc=ci=hit=0;', ' ')
  rep('hit++;++accepted;','++accepted;')
  rep('    double oldscore=BEST_F,tm=elapsed();','    double tm=elapsed();')
  s=re.sub(r'^.*fprintf\(stderr,"(?:LOOP|NET)[^\n]*\n','',s,flags=re.M)
  rep(' int iter', ' int iter') if False else None
def preset(code,values={},params={}):
 global s
 cut('static int level(', 'static inline bool quick')
 s=resolve(s,code,values)
 frozen(params)
