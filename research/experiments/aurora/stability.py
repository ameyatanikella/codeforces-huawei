"""Pool four equally weighted suites, giving repeated timings of a suite
equal shares within that suite. The family unit stays intact."""
import statistics as st,math,csv
from pathlib import Path
from collections import defaultdict
from compare_seeds import rows,seeds
p=Path(__file__).parent
def summarize(groups):
 raw=defaultdict(list)
 for suite in groups:
  x=[rows(tag)for tag in suite]
  cases=set(f for f,i in x[0]['compass'])
  assert len(cases)==50
  obs=defaultdict(list)
  for f in cases:
   for run in x:
    a,b,c=[[run[arm][f,i]for i in seeds]for arm in ('compass','summit','repeat')]
    y=[u-(v+w)/2 for u,v,w in zip(a,b,c)]
    obs[f[:3]].append([st.mean(y),min(a)-(min(b)+min(c))/2,*y])
  for family,vals in obs.items():raw[family].append([st.mean(col)for col in zip(*vals)])
 m=[[st.mean(col)for col in zip(*vv)]for vv in raw.values()]
 assert len(m)==25
 t=[sum(k)for k in zip(*m)]
 s=5*st.stdev(r[0]for r in m)
 return [50*len(groups),*map(lambda x:round(x,6),[*t,t[0]-2.064*s,t[0]+2.064*s]),sum(r[0]>1e-7 for r in m),sum(r[0]<-1e-7 for r in m)]
if __name__=='__main__':
 groups=[['test50','varied'],['holdout'],['transfer50'],['sailtest']]
 with (p/'stability.csv').open('w',newline='')as f:
  w=csv.writer(f);w.writerow(['suites','cases','mean25','minimum25',*seeds,'lo95','hi95','wins','losses'])
  for label,z in [('development',groups[:1]),('other three',groups[1:]),('all',groups)]:
   r=summarize(z);w.writerow([label,*r]);print(label,*r)
