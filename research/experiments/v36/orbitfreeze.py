# Use the center of each coordinate unless explicitly overridden.
def fixorbit(params={},presetparams={},diagnostics=True):
 global s
 from orbitparams import names
 cut('static int level(', 'static double blend=')
 def sub(m):
  j=int(m[1]); key=names[j]
  return str(params.get(key,params.get(j,m[3])))
 s=re.sub(r'(?:level|set0)\((\d+),([-\d.]+),([-\d.]+),([-\d.]+)\)',sub,s)
 assert 'level(' not in s and 'set0(' not in s
 frozen(presetparams)
 if not diagnostics:
  rep('static long long cc=0,ci=0,hit=0;', '')
  rep('cc++;ci+=depth==prevDepth;', '')
  rep(' cc=ci=hit=0;', ' ')
  rep('hit++;++accepted;','++accepted;')
  rep('    double oldscore=BEST_F,tm=elapsed();','    double tm=elapsed();')
  s=re.sub(r'^.*fprintf\(stderr,"(?:LOOP|NET|SCAN)[^\n]*\n','',s,flags=re.M)
  rep('static Band w;double now=BEST_F;', 'static Band w;')
