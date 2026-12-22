"""Contrast the step between generations against changes inside a generation.
The schedule is the bundle with 3.9% onset and the .34 scan and .82 credit limits.
It is impossible to separate all of its components using official receipts.
Matched generator ablations of the first two new cores are reported separately.
"""
from predict import *
from collections import Counter,defaultdict
import re
def features(k):
 src=Path('research/sources/former_names/solver_'+k+'.cpp').read_text()
 vals={}
 for v in ['origin','weightR','limitR','recovery','initprice']:
  q=re.findall(r'\b'+v+r'\s*=\s*([0-9.]+)\s*[,;]',src);vals[v]=float(q[-1]) if q else None
 return dict(schedule=vals['origin']==.039 and vals['weightR']==.82 and vals['limitR']==.34,
  cache='reply.write' in src and 'memo.mark' in src,relief='relief.local' in src,screen='filter0.select' in src,
  **vals)
def summarize(vec):
 se=st.stdev(vec)*5
 return '%+.4f  %.4f  %d/%d/%d  %+.4f'%(sum(vec),se,sum(x>1e-9 for x in vec),sum(x< -1e-9 for x in vec),sum(abs(x)<=1e-9 for x in vec),sum(vec)-max(vec))
def official(n=51):
 a=receipts(n)
 y=order0();order=list(a)
 f={k:features(k) for k in order}
 if n>=51:assert all(f[k]['schedule']==(i>=22)for i,k in enumerate(order[:51]))
 def group(title,new,old):
  l=lambda vs:[st.mean(u)for u in zip(*(a[k]for k in vs))]
  e=[x-y for x,y in zip(l(new),l(old))]
  print('%-25s %2d/%2d  '%(title,len(new),len(old))+summarize(e))
 def contrast(title,name,keys):
  plus=[k for k in keys if f[k][name]]
  minus=[k for k in keys if k not in plus]
  if plus and minus:group(title,plus,minus)
 print('Fixed first',n,'G++23 versions. All differences use unrounded test points.')
 print('comparison                 n+/n-    total   SEcase  W/L/T  excl best case')
 contrast('schedule all','schedule',order)
 contrast('schedule w both caches','schedule',[k for k in order if f[k]['cache']])
 contrast('screen early','screen',order[:22])
 contrast('screen later','screen',order[22:])
 contrast('caches early','cache',order[:22])
 contrast('relief early','relief',order[:22])
 group('Falcon vs Harrier',['falcon'],['harrier'])
 group('Eagle vs Linnet',['eagle'],['linnet'])
 group('two schedule changes',['falcon','eagle'],['harrier','linnet'])
 group('after Eagle vs first two',order[24:],order[22:24])
 group('after Loon vs earlier',order[36:],order[22:36])
 x=[int(f[k]['schedule'])for k in order];z=[y[k]for k in order]
 print('binary schedule correlation %+.3f, fraction of total variance %.3f'%(corr(x,z),corr(x,z)**2))
 for label,r in [('all before',order[:22]),('earliest of new',order[22:36]),('Loon onward',order[36:])]:
  u=[y[k]for k in r];print(label,len(u),'mean %.4f  sd %.4f'%(st.mean(u),st.stdev(u)))
def ablations():
 print('Within paired generator experiments, average over all pairs differing only in that choice.')
 for tag in ('aimB','aimX'):
  by=defaultdict(lambda:defaultdict(dict))
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   g,_,idx=r['name'].partition(':')
   if g not in ('aimH','aim'):continue
   by[g][r['case']][int(idx)]=float(r['points'])
  effects={1:'history',2:'price',4:'onset',8:'recovery',16:'scan',32:'credit',64:'expiry',128:'depth',256:'history ramp',512:'price ramp',63:'first six'}
  for g,m in by.items():
   labels=[]
   for bit,name in effects.items():
    vs=[]
    for case in m.values():
     diffs=[25*(case[i+bit]-p) for i,p in case.items() if not i&bit and i+bit in case]
     if diffs:vs.append(st.mean(diffs))
    if vs:labels.append('%s(%d) %+.3f +-%.3f'%(name,len(diffs),st.mean(vs),st.stdev(vs)/len(vs)**.5))
   print(tag,g,' '.join(labels))
if __name__=='__main__':official(*map(int,sys.argv[1:]));ablations()
