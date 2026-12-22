import csv,statistics as st,collections,math,sys,random
from pathlib import Path
for name in sys.argv[1:]:
 d=collections.defaultdict(dict)
 for r in csv.DictReader(open(Path(__file__).with_name(name+'.csv'))):
  assert float(r['points'])>0,r
  d[r['case']][r['arm']]=float(r['points'])
 a=collections.defaultdict(list)
 for k,v in d.items():
  if len(v)!=3: continue
  a[k.split('/')[1][:3]].append(v['summit']-(v['control']+v['repeat'])/2)
 r=random.Random(112233)
 x=[y for t in a.values() for y in t]
 delta=sum(st.mean(t) for t in a.values())
 se=math.sqrt(sum(st.variance(t)/len(t) for t in a.values() if len(t)>1))
 print(name,len(a),'families',len(x),'inputs',sum(y>1e-9 for y in x),'wins',sum(y< -1e-9 for y in x),'losses',f'delta {delta:+.5f} SE {se:.5f}')
 if len(a)==1:
  b=sorted(st.mean(r.choices(x,k=len(x))) for _ in range(20000))
  print('paired bootstrap 95%',round(b[500],5),round(b[19499],5))
