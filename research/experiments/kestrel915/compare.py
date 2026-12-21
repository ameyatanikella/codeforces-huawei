from test import *
import math
def compare(tag):
 a={}
 for r in csv.DictReader((d/(tag+'.csv')).open()):a.setdefault(r['solver'],{})[r['case']]=float(r['points'])
 ctrl=a['kagu_min']
 c0={p:(x+a['kagu_min:r'][p])/2 for p,x in ctrl.items() if p in a.get('kagu_min:r',{})}
 print('panel',tag,'versus averaged Kagu | n delta SE win loss median | first group, second group')
 for k in sorted(a):
  v={p:25*(x-c0[p])for p,x in a[k].items()if p in c0}
  if len(v)<2:continue
  h=list(v.values())
  import re
  sets=sorted(set(re.sub('p[0-9].*','',p)for p in v))
  print(f'{k:<22} {len(v):2} {st.mean(h):+.3f} {st.stdev(h)/math.sqrt(len(v)):.3f} {sum(x>1e-6 for x in h):2} {sum(x< -1e-6 for x in h):2} {st.median(h):+.3f}',*(f'{t} {st.mean([v[p] for p in v if p.startswith(t)]):+.3f}' for t in sets))
if __name__=='__main__':
 for tag in sys.argv[1:]:compare(tag)
