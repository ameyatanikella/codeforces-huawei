import csv,sys,statistics as st,math,collections
from pathlib import Path
d=Path(__file__).parent
cases={}
for key in sys.argv[1:]:
 for r in csv.DictReader(open(d/(key+'.csv'))):
  cases.setdefault((key,r['case']),{})[r['arm']]=[float(r[k]) for k in ('points','iters','accepted','distinct','coverage','separation','count')]
print('arm n wins ties delta SE iterations distinct near separation qualified')
for a in sorted(set(k for r in cases.values() for k in r)-{'memo','repeat'}):
 diffs=collections.defaultdict(list);ratios=[];win=tie=0
 for (panel,name),r in cases.items():
  if a not in r:continue
  b=[(v+w)*.5 for v,w in zip(r['memo'],r['repeat'])]
  v=r[a];delta=v[0]-b[0];win+=delta>1e-8;tie+=abs(delta)<=1e-8;diffs[name[:3]].append(delta)
  if b[1]>0 and b[4]>0 and b[6]>=2 and v[6]>=2:
   ratios.append([v[1]/b[1],v[3]/b[3],v[4]/b[4],v[5]-b[5],v[6]/b[6]])
 m=list(map(st.mean,diffs.values()))
 if len(m)>1:print(a,sum(map(len,diffs.values())),win,tie,*[round(x,4) for x in [25*st.mean(m),25*st.stdev(m)/len(m)**.5,*map(st.median,zip(*ratios))]])
