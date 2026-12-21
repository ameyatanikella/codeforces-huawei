"""Check whether relative local scores among tested programs have moved
with their relative judge totals. The Codeforces side is one displayed
total per version. This is a retrospective consistency check. It does not
fit or feed into any contest solver."""
from roster import *
from leader import results
import math
def complete():
 labels=['spinnaker']+[name for score,name,sid in results()]
 scores={'spinnaker':913.059,**{name:float(score)for score,name,sid in results()}}
 seen=set();groups=set()
 for p in sorted(d.glob('b*.sh')):
  for l in p.read_text().splitlines():
   if 'bench.py ' not in l:continue
   tag,root,seed,tl,*arms=l.split('bench.py ')[1].split()
   if tag in seen or tag=='gateB' or not root.startswith('@'):continue
   path=d/(tag+'.csv');folder=root.split('/')[-1]
   if not path.exists()or not (Path('bin/sparrow')/folder/'manifest.json').is_file():continue
   if tl=='default' or float(tl)<float(os.getenv('LOW','1.22')):continue
   seen.add(tag)
   # Do not count an in-flight trial, where the candidate pairs
   # may have seen different subsets of the shuffled panel.
   with path.open()as handle:observations=list(csv.DictReader(handle))
   tests={r['case']for r in observations}
   versions={r['name']for r in observations}
   if not tests or len(observations)!=len(tests)*len(versions):continue
   tb=defaultdict(lambda:defaultdict(list))
   for r in observations:
    k=r['name'].removesuffix(':r').removesuffix('_min')
    if k not in labels or abs(float(r['time'])-float(tl))>.12 or float(r['points'])<=0:continue
    tb[r['case']][k].append(float(r['points']))
   for c,m in tb.items():
    if len(m)<3 or 'spinnaker' not in m:continue
    yield (folder,c[:3]),{k:25*(st.mean(v)-st.mean(m['spinnaker'])) for k,v in m.items()}
def compare():
 a=defaultdict(lambda:defaultdict(list))
 series=list(complete())
 for key,g in series:
  for k,x in g.items():a[k][key].append(x)
 known={name:float(q)-913.059 for q,name,sid in results()}
 print('program       families  local   SE   judge')
 for name,q in known.items():
  t=[st.mean(v)for v in a[name].values()]
  if not t:continue
  print('%-15s%4d %+.3f %.3f  %+.3f'%(name,len(t),*summary(t),q))
 def pairs(names):
  y=[]
  for i,u in enumerate(names):
   r=a[u]
   for v in names[:i]:
    common=defaultdict(list)
    for k,g in series:
     if u in g and v in g:common[k].append(g[u]-g[v])
    keys=list(common)
    if len(keys)<20:continue
    diff,err=summary([st.mean(common[k]) for k in keys])
    actual=known[u]-known[v]
    y.append([diff,actual,err])
  if not y:return
  print('pairs',len(y),'agreement','%.1f'%(st.mean(x*z>0 for x,z,_ in y)*100),'mean abs(local, judge)','%.3f %.3f'%(st.mean(abs(x)for x,z,_ in y),st.mean(abs(z)for x,z,_ in y)))
  for it in [1,2,3]:
   h=[x*z>0 for x,z,r in y if abs(x)>it*r]
   if h:print(it,'SE',sum(h),'/',len(h))
 pairs(list(known))
 pairs([t for t in known if t in ('harrier','osprey','kestrel','peregrine','linnet','goshawk','siskin','shrike','hawk','oriole')])
if __name__=='__main__':compare()
