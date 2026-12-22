"""One decision fixed from the 125-case analysis. Validate only on unseen inputs."""
from common import *
from collections import defaultdict
development=['lkteacher_21','lkgather_a','lkconveyor_a','lkrelink_a','lkbasin_a']
def candidate(case):
 return 'pathlk36' if case['arcs']<case['n'] or case['n']>415 else 'pathlk47'
def group(x):
 return ('large' if x['n']>415 else 'other')+('_sparse'if x['arcs']<x['n']else '_regular')
def survey(tags):
 past=set()
 for t in development:
  a=read([t])
  for line in a.values():past.add(line['dunlin']['family'])
 seen=set()
 comparison=defaultdict(list)
 for tag in tags:
  h=json.load((g/tag/'info.json').open())
  cases={x['id']:x for x in json.load((g/h['group']/'manifest.json').open())['cases']}
  for (_,c),r in read([tag]).items():
   q=cases[c];assert q['family']not in seen
   if tags!=development:assert q['family']not in past and tag!='lkcontract_a'
   seen.add(q['family'])
   def score(u):return 25*float(r[u]['points'])
   ref=(.5*(score('dunlin')+score('dunlin~'))+score('spoonbill')+score('judge403035776'))/3
   gained=score(candidate(q))-ref
   for label in ('all',group(q),candidate(q)):
    comparison[label].append([gained,score('pathlk36')-ref,score('pathlk47')-ref,score('pathlk49')-ref if 'pathlk49'in r else math.nan])
 print('group  n  choose 36 47 49  vs36 SE vs47 SE')
 for name,r in sorted(comparison.items()):
  def diff(i):
   a=[v[0]-v[i] for v in r]
   return '%+.3f ±%.3f'%(st.mean(a),st.stdev(a)/len(a)**.5 if len(a)>1 else 0)
  print(name,len(r),*['%+.3f'%st.mean(col)for col in zip(*r)],diff(1),diff(2))
if __name__=='__main__':survey(sys.argv[1:] or development)
