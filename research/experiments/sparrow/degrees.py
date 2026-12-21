"""Exploratory comparisons by precedence density. Compute means for a
complete matched matrix, with a fixed cutoff of one arc per vertex."""
from predict import *
import json
b=Path('bin/sparrow')
def matrix(tags,keys):
 out={}
 for t in tags:
  fd=next(l.split('bench.py ')[1].split()[1].split('/')[-1]for p in d.glob('b*.sh')for l in p.read_text().splitlines()if 'bench.py '+t+' 'in l)
  meta={q['id']:q for q in json.load((b/fd/'manifest.json').open())['cases']}
  h=panel(t,keys)
  assert len(h)==25
  for name,row in h.items():
   r=meta[name]
   assert all(k in row for k in keys),(t,name,set(keys)-set(row))
   out[t,name]=(r['arcs']/r['n'],{k:v[0]for k,v in row.items()})
 return out
def compare(tags,lo,hi):
 order=order0();names=list(order)[lo:hi];assert len(names)==hi-lo
 m=matrix(tags,names+['spinnaker','dunlin','v36d','v38_original'])
 y=[order[k]for k in names]
 def effect(q):
  fields=[25*t for t in q]
  return '%+.3f (%.3f)'%(st.mean(fields),st.stdev(fields)/len(fields)**.5)
 print(*tags,lo+1,hi)
 print('group n  Dunlin - Spinnaker   - v38      - v36d       r    rank    pairs / total')
 groups={}
 for part,ok in [('all',lambda r:1),('sparse',lambda r:r<=1),('dense',lambda r:r>1),('empty',lambda r:r==0),('2.8+',lambda r:r>=2.8)]:
  rows=[h for r,h in m.values() if ok(r)]
  if len(rows)<3:continue
  v=[25*st.mean(h[z]for h in rows) for z in names];groups[part]=v
  w,q=concord(v,y)
  print('%-6s %3d '%(part,len(rows)),*[effect([h['dunlin']-h[k]for h in rows])for k in ['spinnaker','v38_original','v36d']],'%+.3f %+.3f %4d/%4d  %.1f%%'%(corr(v,y),corr(ranks(v),ranks(y)),w,q,100*w/q))
 a,b0=groups['sparse'],groups['dense']
 print('sparse vs dense %.3f'%corr(a,b0))
 if lo==0 and hi>22:
  for name in ['all','sparse','dense']:
   x=groups[name]
   res=lambda v: [t-st.mean(v[:22]if i<22 else v[22:])for i,t in enumerate(v)]
   print('%-7s shift %.3f centered r %+.3f'%(name,st.mean(x[22:])-st.mean(x[:22]),corr(res(x),res(y))))
 return groups
if __name__=='__main__':
 if len(sys.argv)>1:compare(sys.argv[3:],int(sys.argv[1]),int(sys.argv[2]))
 else:
  compare(['wakeF','wakeD'],0,51)
  early=compare(['rowanP','rowanT'],22,50)
  late=compare(['wakeF','wakeD','juniperV','juniperM'],22,50)
  print('across local panels',[(k,round(corr(early[k],late[k]),3))for k in early])
