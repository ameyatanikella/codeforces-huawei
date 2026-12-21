"""Resample whole profiles, respecting sibling structure. Read the scored CSV files only."""
from pathlib import Path
import sys,csv,math,random,collections,statistics as st
out=Path('research/results/v47')
def report(tag):
 rows=[r for r in csv.DictReader((out/(tag+'.csv')).open())]
 arms=sorted(set(x['arm']for x in rows))
 samples=collections.defaultdict(dict)
 for row in rows:
  q=samples[row['name']]
  assert row['arm'] not in q
  q[row['arm']]=row
 assert all(set(z)==set(arms)for z in samples.values())
 print(tag,len(samples),'instances,',len(rows),'outputs,',sum(r['status']!='OK'for r in rows),'failures')
 def values(group,labels):
  score,cost,risk=[st.mean(float(group[l][k])for l in labels)for k in ('score','cost','risk')]
  return score,cost,risk
 def effect(group,arm,base):
  x,c,r=values(group,[arm]);y,d,s=values(group,[base])
  w=(x-y)/math.log(x/y) if x*y>0 and abs(x-y)>1e-10 else x
  return x,x-y,w*(d-c),.002*w*(s-r)
 def mean(xs):return st.mean(xs)if xs else 0
 def delta(arm,controls):
  t=collections.defaultdict(list);w=l=0;ng=0
  for name,g in samples.items():
   vals=[mean(u)for u in zip(*(effect(g,arm,v)for v in controls))]
   w+=vals[1]>1e-8;l+=vals[1]<-1e-8;ng+=1
   t[g[arm]['profile']].append(vals)
  z={k:[mean(c)for c in zip(*v)]for k,v in t.items()}
  s,d,c,r=[25*mean(col) for col in zip(*z.values())]
  v=[a[1]for a in z.values()];rnd=random.Random(451277)
  ci=sorted(sum(rnd.choices(v,k=len(v)))*25/len(v)for j in range(10000))
  best=max(v)
  big=sum(v[1]for k,v in z.items()if k in ['3','6','10','13','23'])
  print(f"{arm} vs {'+'.join(controls)} {s:.5f} {d:+.4f} [{ci[249]:+.4f},{ci[9749]:+.4f}] {w}/{l}/{ng-w-l} q/c/r {d-r-c:+.4f} {c:+.4f} {r:+.4f} profiles3,6,10,13,23/rest {big:+.4f} {d-big:+.4f} omit-best {25*(sum(v)-best)/(len(v)-1):+.4f}")
 delta('repeat',['v38_original'])
 for a in arms:
  if a in ('v38_original','v36d','repeat'):continue
  delta(a,['v38_original','repeat']);delta(a,['v36d'])
  if a in ('release','span8'):
   subset=[r for r in rows if r['arm']==a]
   print('slowest',max(float(r['elapsed'])for r in subset),'max MiB',max(int(r['rss'])for r in subset)/1048576,'mean cpu/wall',mean([float(r['cpu'])/float(r['elapsed'])for r in subset]))
   if 'alt' in tag:continue
   if len(arms)<=5:delta(a,['v38_original']);delta(a,['repeat'])
 if (out/(tag+'.load')).exists():
  q=[tuple(map(float,u.split()))for u in (out/(tag+'.load')).read_text().splitlines()]
  print('external CPU mean, peak (% of 1 core), min memory free (%)',round(mean([r[1]for r in q])),max(r[1]for r in q),min(r[2]for r in q))
if __name__=='__main__':
 for tag in sys.argv[1:]:report(tag)
