"""Paired effects of responding to survival in opposite directions.
The unchanged variant still collects counters. For the control and for
each lag, compare mean ratios of successes vs expected survivals."""
from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 groups=defaultdict(dict)
 for tag in tags:
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   n=r['name'];c=r['case'];score=float(r['points'])
   assert score>0,(tag,n,c)
   if not n.startswith('maturity:'):continue
   v=next(l.split()[1:]for l in (b/tag/(c+'_'+n+'.log')).read_text().splitlines()if l.startswith('mature '))
   it,ac,events,starts,kept,expect,bias,fx=map(float,v)
   assert 0<ac<=it and starts>=kept>=0 and expect>0 and events>8,(c,n,v)
   key=int(n.split(':')[1])
   groups[tag,c][key]=[25*score,100*math.log(it),100*math.log(ac),100*kept/max(1,starts),100*expect/max(1,starts),bias/events,fx/events]
 modes=set(next(iter(groups.values())))
 assert all(set(m)==modes for m in groups.values())
 def diff(i,j):
  v=[[a-b for a,b in zip(q[i],q[j])]for q in groups.values()]
  return list(map(st.mean,zip(*v))),st.stdev(x[0]for x in v)/len(v)**.5
 print(len(groups),'cases',len(modes),'options')
 print('high   low   score    SE   proposals   accepted  survive%  expect% meanLogRatio meanLogControl')
 for m in sorted(modes):
  if m==8192 or m&64 or m|64 not in modes:continue
  v,e=diff(m,m|64)
  print('%4d %5d %+.4f %.4f'%(m,m|64,v[0],e),*['%+.4f'%q for q in v[1:]])
 for i in [8192,0,64,1,2,16,2048,2112,6720]:
  if i not in modes:continue
  v,e=diff(i,8192)
  u=list(map(st.mean,zip(*(q[i]for q in groups.values()))))
  print('%4d relative to neutral %+.4f (%.4f) fraction kept %.2f expect %.2f'%(i,v[0],e,u[3],u[4]))
 assess(tags,['bunting_min','redwing_min','brant_min','kagu_min','dunlin_min','spinnaker','v36d','v38_original','maturity:8192'])
if __name__=='__main__':analyze(sys.argv[1:])
