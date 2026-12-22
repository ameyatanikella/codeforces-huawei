"""Comparable exposure to three solver families in every predictive contrast.

Freeze the candidate, panel list and local summary before getting another
judge result. Synthetic inputs pair locally, official rows by judge number.
No correspondence between local and judge test numbers is assumed.
"""
from common import *
from collections import defaultdict
from scoreboard import dataset
from datetime import datetime,timezone
def check_timing(panels):
 noisy={'lkmix_a','lkcarrier_a'}
 assert not noisy.intersection(panels),'Use as diagnostic only, machine speed shifted within panel'
def observe(arm,panels):
 seen=set();cells=defaultdict(list);snap={}
 for panel in panels:
  meta=json.load((g/panel/'info.json').open())
  assert len(meta['inputs'])==25
  assert meta['exes'][arm]==digest(g/arm)
  snap[panel]=dict(index=digest(g/panel/'info.json'),table=digest(f/(panel+'.csv')))
  for (tag,c),r in read([panel]).items():
   h=meta['inputs'][c]
   assert h not in seen
   seen.add(h)
   s=lambda name:float(r[name]['points'])
   def v(q):return st.mean(s(t)for t in (q,q+'~')if t in r)
   ref=[v(n)for n in ['dunlin','spoonbill','judge403035776']]
   d=[v(arm)-z for z in ref]
   comp=st.mean((x>1.e-7)-(x< -1.e-7)for x in d)
   base=[s(t)for t in ['dunlin','dunlin~','spoonbill','judge403035776']]
   z=st.mean(d)/(.012+st.pstdev(base))
   cells[r[arm]['family']].append([25*st.mean(d),z,comp,*[25*x for x in d]])
 obs=[list(map(st.mean,zip(*c)))for c in cells.values()]
 d,z,comp,du,spoon,variant=map(list,zip(*obs))
 v=[st.mean(col) for col in [d,z,comp,du,spoon,variant]]
 summary=dict(zip('points scaled vote dunlin spoonbill grouped'.split(),v))
 summary.update(families=len(obs),inputs=len(seen),se=st.stdev(d)/len(obs)**.5,drop=st.mean(sorted(d)[:-max(1,len(obs)//25)]),positive=sum(t>1.e-6 for t in d),negative=sum(t< -1.e-6 for t in d))
 return dict(source=digest(root/'versions/compact'/(arm+'.cpp')),panels=snap,estimate=summary)
def book(arm,panels,note='pending'):
 check_timing(panels)
 dst=k/'forecasts';dst.mkdir(exist_ok=True)
 file=dst/(arm+'.json')
 data=observe(arm,panels)
 if note=='pending':
  assert arm not in dataset()
  from preflight import checkrelease
  checkrelease(arm)
 record=dict(arm=arm,created=datetime.now(timezone.utc).isoformat(),status_at_creation=note,**data)
 if not file.exists():
  with file.open('x')as out:json.dump(record,out,indent=1)
 else:
  old=json.load(file.open())
  for x,y in data.items():assert old[x]==y
 print(arm,' '.join('%s=%.4g'%(x,y)for x,y in data['estimate'].items()))
def report_lab():
 scores=dataset()
 ref=[st.mean(v)for v in zip(*(scores[n]['v']for n in ('dunlin','dunlin00a','spoonbill','spoonbillb','403035776','403036636')))]
 rows=[]
 for file in sorted((k/'forecasts').glob('*.json')):
  d=json.load(file.open());arm=d['arm']
  if arm in scores:
   p=[q-z for q,z in zip(scores[arm]['v'],ref)]
   y=sum(p)
  else:y=''
  status=d['status_at_creation']
  verdict=scores.get(arm,{}).get('shown','')
  if not verdict:
   from preflight import prior
   old=[a for a in prior(arm)if a[1] and a[0]!=arm]
   if old:verdict='duplicate of '+old[0][0]+' #'+old[0][1][0]
  rows.append(dict(arm=arm,when=status,**d['estimate'],official=y,verdict=verdict))
 if not rows:return
 with (k/'comparison_log.csv').open('w')as output:
  w=csv.DictWriter(output,fieldnames=rows[0].keys());w.writeheader();w.writerows(rows)
 for q in rows[-8:]:
  print(q['arm'],q['when'],q['families'],'local %+.3f +/- %.3f'%(q['points'],q['se']),'CF %+.3f'%q['official'] if q['official']!='' else 'pending',q['verdict'])
if __name__=='__main__':
 if len(sys.argv)>1:book(sys.argv[1],sys.argv[2:])
 report_lab()
