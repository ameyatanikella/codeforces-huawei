"""Check the historical interaction using earlier controls as a sensitivity."""
from historical_effect import attributes,effect,points
from cfbench.report import historical
import csv,statistics as st
from pathlib import Path

def raw(a):return [float(v[0])for _,v in sorted(historical(a).items())]

def average(*refs):return [st.mean(x)for x in zip(*(series[k]for k in refs))]
def delta(a,b):return [x-y for x,y in zip(series[a],series[b])]

series={a:raw(a)for a in ('v24','v25_g20','v25_g23','v26b','v27b')}
series.update({x:points(x)for x in ('v36','v36b','v36c','v36d')})
series['prior_mean']=average('v24','v25_g20','v25_g23','v26b')
series['latest_mean']=average('v36c','v36d')
x=attributes()
rows=[]
for a in ('v27b','v36','v36b','v36c','v36d','latest_mean'):
    for b in ('prior_mean','v26b','v27b'):
        if a==b:continue
        d=delta(a,b);y=effect(x['overall'],d,x['size'])
        r=dict(candidate=a,control=b,total=sum(d),**y)
        rows.append(r)
print('build reference total r slope jackse upper7 other18')
for r in rows:
    print(r['candidate'],r['control'],*[round(r[k],4)for k in ('total','corr','slope25','jack_se','upper_seven')],round(r['total']-r['upper_seven'],4))
with Path('../../results/v36d/reference_effect.csv').open('w',newline='')as f:
    w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
