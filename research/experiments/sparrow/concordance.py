"""Descriptive agreement between full repeated local comparisons and
displayed judge totals. No per-test judge data are read. Evaluate the
same absolute SE thresholds on all, older and later release cohorts.
Leave-one-version-out standard errors account for shared endpoints
but not for similarity between versions or shared input difficulty."""
from transfer import complete
from leader import d,results
import statistics as st,math,csv,random
from itertools import combinations
from collections import defaultdict
def summarize():
 order=[l.split()[1]for l in (d/'runs.tsv').read_text().splitlines()]
 totals={name:float(q)for q,name,i in results()}
 c=defaultdict(lambda:defaultdict(list))
 for group,obs in complete():
  # Each program may have both repeated runs and multiple seeds of
  # one profile. Average paired differences within each profile first.
  for u,v in combinations(sorted(set(obs)&set(totals)),2):
   c[u,v][group].append(obs[u]-obs[v])
 pairs=[]
 for (u,v),g in c.items():
  if len(g)<25:continue
  scores=[st.mean(h)for h in g.values()]
  x=st.mean(scores);e=st.stdev(scores)/math.sqrt(len(scores))
  y=totals[u]-totals[v]
  if not e or not y or not x:continue
  pairs.append((u,v,len(g),x,e,abs(x)/e,y,int(x*y>0)))
 with (d/'concordance.csv').open('w')as f:
  w=csv.writer(f);w.writerow(['solver','comparison','families','local','SE','absolute_t','official','same_direction'])
  w.writerows(pairs)
 def report(tag,cohort):
  print(tag,len(cohort),'versions')
  rows=[p for p in pairs if p[0]in cohort and p[1]in cohort]
  for low,hi in [(0,1e5),(0,1),(1,2),(2,3),(3,1e5)]:
   a=[p for p in rows if low<=p[5]<hi]
   if len(a)<2:continue
   sol=sorted({q for p in a for q in p[:2]})
   sums=sum(p[7]for p in a);est=sums/len(a)
   outs=[st.mean(r[7]for r in a if v not in r[:2])for v in sol if any(v not in p[:2]for p in a)]
   mu=st.mean(outs);m=len(outs)
   se=math.sqrt(sum((y-mu)**2 for y in outs)*(m-1)/m)
   print('%d-%s %d/%d %.1f (%.1f) %d distinct versions mean absolute delta %.3f judge %.3f'%(low,int(hi)if hi<100 else 'all',sums,len(a),est*100,se*100,len(sol),st.mean(abs(r[3]) for r in a),st.mean(abs(r[6]) for r in a)))
 report('whole',set(order));report('early',set(order[:24]));report('later',set(order[24:]));report('last12',set(order[-12:]))
if __name__=='__main__':summarize()
