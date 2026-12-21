"""Paired score effects and confidence intervals, grouped by synthetic input."""
from panel import *
def effect(tags,n,ref):
 events=defaultdict(list)
 for tag in tags.split(','):
  g=read(tag)
  m=max(len(r)for r in g.values())
  for row,v in g.items():
   if len(v)<m:continue
   def value(k):
    vs=[float(r['points'])for h,r in v.items() if h in (k,k+':r')or(h.split('@')[0]==k and float(r['tl'])==float(v[k]['tl']))]
    return st.mean(vs)
   if n not in v or any(k not in v for k in ref):continue
   events[row].append(25*(value(n)-st.mean(value(k)for k in ref)))
 x=[st.mean(q)for q in events.values()]
 if len(x)<2:return
 N=len(x);se=st.stdev(x)/N**.5;avg=st.mean(x)
 families=defaultdict(list)
 for t,xs in events.items():families[t.split('/')[0].rstrip('0123456789')].append(st.mean(xs))
 med=st.median(x)
 y=sorted(x)
 wins=sum(v>1e-7 for v in y)
 e=max(1,N//10)
 print(f'{n:14} {N:4} {avg:+.3f} {se:.3f} {med:+.3f} {st.mean(y[e:N-e]):+.3f} {wins}/{sum(v< -1e-7 for v in y)}',*('%s %+.2f'%(f,st.mean(vals)) for f,vals in sorted(families.items())))
if __name__=='__main__':
 print('method count delta SE median trimmed wins/losses contrast per family')
 for name in sys.argv[3:]:effect(sys.argv[1],name,sys.argv[2].split(','))
