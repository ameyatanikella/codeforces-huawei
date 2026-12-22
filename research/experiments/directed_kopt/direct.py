"""Paired comparisons against the user's anchor, PathLK47, and the strongest subsequent solver."""
from common import *
from attainable import scores
from collections import defaultdict
def metric(v):
 n=len(v)
 return f"{n} pairs {25*st.mean(v):+.4f} SE {25*st.stdev(v)/math.sqrt(n):.3f} {sum(t>1e-7 for t in v)}/{sum(t< -1e-7 for t in v)}/{sum(abs(t)<=1e-7 for t in v)} without best {25*(sum(v)-max(v))/n:+.4f}"
def official(name):
 a=scores()
 top=max((q for q in a if q!=name),key=lambda t:sum(a[t]))
 for base in dict.fromkeys(['pathlk47','pathlk65',top]):
  if name==base:continue
  d=[x-y for x,y in zip(a[name],a[base])]
  print(name,'CF vs',base,metric(d),'largest gain',d.index(max(d))+1,'loss',d.index(min(d))+1)
def local(arms,tags,anchors=('pathlk47','pathlk65')):
 pool=defaultdict(lambda:defaultdict(list))
 for tag in tags:
  meta=json.load((g/tag/'info.json').open())
  table=defaultdict(dict)
  for r in csv.DictReader(open(f/(tag+'.csv'))):table[r['id']][r['tag']]=r
  for case,row in table.items():
   if set(row)!=set(meta['tags']):continue
   for arm in arms:
    if arm not in row:continue
    for base in anchors:
     if base==arm or base not in row:continue
     points=lambda t:st.mean(float(row[q]['points'])for q in (t,t+'~')if q in row)
     pool[arm,base][row[arm]['family']].append(points(arm)-points(base))
 for (arm,base),cases in sorted(pool.items()):
  if len(cases)>1:print(arm,'local vs',base,metric([st.mean(v)for v in cases.values()]))
if __name__=='__main__':
 if not sys.argv[2:]:official(sys.argv[1])
 else:local(sys.argv[1].split(','),sys.argv[2:])
