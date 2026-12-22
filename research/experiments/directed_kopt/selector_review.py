"""Analyze the routing switch with the second sample of its chosen parent.

The switch consumes no timing information and no outcomes. Its two paths
are exactly those of P36 and P47. On each case the corresponding parent
and the compiled conditional build constitute two timing replicates.
"""
from selection import *
def comparison(groups):
 seen=set();rows=defaultdict(list)
 for tag in groups:
  h=json.load((g/tag/'info.json').open())
  cases={x['id']:x for x in json.load((g/h['group']/'manifest.json').open())['cases']}
  for (_,c),r in read([tag]).items():
   q=cases[c];assert q['family']not in seen
   seen.add(q['family'])
   def s(n):return 25*float(r[n]['points'])
   a=(.5*(s('dunlin')+s('dunlin~'))+s('spoonbill')+s('judge403035776'))/3
   name=candidate(q);x=s(name)
   if 'pathlk55'in r:
    y=s('pathlk55')
    for m in ['overall',name]:
     rows[m,'P55'].append(y-a)
     rows[m,'P55 vs twin'].append(y-x)
    x=(x+y)*.5
   for m in ['overall',name]:
    rows[m,'switch pooled'].append(x-a)
    rows[m,'vs other'].append(x-s('pathlk36'if name=='pathlk47'else'pathlk47'))
    rows[m,'vs P36'].append(0 if name=='pathlk36'else x-s('pathlk36'))
    rows[m,'vs P47'].append(0 if name=='pathlk47'else x-s('pathlk47'))
 for (name,method),v in sorted(rows.items()):
  if len(v)>1:print(name,method,len(v),'%+.4f se %.3f drop %+.3f +/- %d/%d'%(st.mean(v),st.stdev(v)/math.sqrt(len(v)),st.mean(sorted(v)[:-max(1,len(v)//25)]),sum(t>1e-6 for t in v),sum(t< -1e-6 for t in v)))
if __name__=='__main__':comparison(sys.argv[1:])
