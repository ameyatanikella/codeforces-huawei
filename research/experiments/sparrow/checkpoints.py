"""At what stage does a local run start predicting Codeforces scores?
The best legal state may still equal the initial path. Avoid assigning
large weight to delayed first progress by also ranking each checkpoint."""
from progress_results import *
def info(tags,prefix='observe_'):
 groups=collect(tags,prefix)
 for tag,h in groups.items():
  for case,rows in h.items():
   for k,row in rows.items():
    p=b/tag/(case+'_'+prefix+k+'.log')
    z=next(l for l in p.read_text().splitlines()if l.startswith('observe ')).split()[1:]
    row['seed']=float(z[11])*25;row['threeq']=float(z[15])*25
    assert row['middle']<=row['threeq']<=row['late']
 return groups
def study(tags,prefix='observe_',start=22,end=63):
 groups=info(tags,prefix);a=order0();keys=list(a)[start:end];y=[a[k]for k in keys]
 points=['early','third','middle','threeq','late','walk','finish']
 assert all(all(k in c for k in keys)for h in groups.values()for c in h.values())
 print('Checkpoint percentages   12      32      55      76      90      before polish    final')
 for tag,h in groups.items():
  data=[h[c][v]for c in h for v in keys]
  print(tag,len(data),'runs')
  for title,fn in [('no gain %',lambda m,t:100*(m[t]<=m['seed']+1e-6)),
      ('mean gap',lambda m,t:m['finish']-m[t]),('gap if gained',lambda m,t:(m['finish']-m[t]) if m[t]>m['seed']+1e-6 else 0)]:
   print('%-18s'%title,*['%7.3f'%st.mean(fn(m,t) for m in data if title!='gap if gained'or m[t]>m['seed']+1.e-6)for t in points])
  gap=[(m['late']-m['middle'],m['seed']+1e-6>=m['middle']) for m in data]
  print('Share of the 55 to 90 gain with no gain at 55: %.2f%%'%(100*sum(z for z,n in gap if n)/sum(z for z,n in gap)))
 print(len(keys),'releases',keys[0],keys[-1])
 print('checkpoint   points     rank  Spearman  rank panels    r by panel    control work   pairs')
 def vals(t,op):
  return [list(map(st.mean,zip(*(op([row[k][t]for k in keys]) for row in h.values()))))for h in groups.values()]
 def mean(v):return list(map(st.mean,zip(*v)))
 effort=mean(vals('steps',lambda x:x))
 for f in points:
  scores=mean(vals(f,lambda x:x));p,q=vals(f,ranks);level=mean([p,q])
  print('%-10s'%f,*['  %+.3f'%e for e in (corr(scores,y),corr(level,y),corr(ranks(level),ranks(y)),corr(p,q),corr(p,y),corr(q,y),corr(adjust(level,effort),adjust(y,effort)))],'%d/%d'%concord(level,y))
if __name__=='__main__':
 if 'fixed' in sys.argv:
  study(['equalL','equalM'],'equal_',start=0,end=22)
  study(['equalL','equalM'],'equal_')
 else:
  study(['observeL','observeM'])
  study(['observeL','observeM'],start=0,end=22)
