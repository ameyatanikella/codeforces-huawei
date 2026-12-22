"""Aggregate paired improvements beyond the strongest *same-case* reference answer."""
from common import *
from collections import defaultdict
def frontier(tags,arms):
 pool={a:[]for a in arms}
 for tag in tags:
  data=read([tag])
  for i,r in data.items():
   def score(x):return float(r[x]['points'])
   old=[score(x)for x in ['dunlin','dunlin~','spoonbill','judge403035776','pathlk36','pathlk47','pathlk55','pathlk61']]
   for a in arms:
    if a not in r:continue
    val=score(a)
    pool[a].append((val-max(old),val-st.mean(old)))
 for a,rows in pool.items():
  if not rows:continue
  d,v=zip(*rows);positive=[t for t in d if t>1.e-7]
  print(a,len(v),'avg %+.3f se %.3f win %d loss %d gain-if-free %.3f ex-top %.3f'%(st.mean(v)*25,st.stdev(v)*25/math.sqrt(len(v)),len(positive),sum(t< -1e-7 for t in d),25*sum(positive)/len(v),25*(sum(positive)-max([0]+positive))/len(v)))
if __name__=='__main__':frontier(sys.argv[1:],['pathlk'+str(i)for i in range(63,72)])
