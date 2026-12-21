"""Two measurements of the same build are a matched comparison, with correlated changes across releases."""
from statistics36 import historical,D,keys,st,interval,signflips,RESEARCH
import csv
import math
from pathlib import Path

out=RESEARCH/'results/v36d'
arms=['v36','v36b','v36c','v36d']
units={k:[historical(k+'_g'+c) for c in ('20','23')]for k in arms}
control=historical('v27b')
t={}
for arm,(p,q)in units.items():
    for i in keys:
        t[arm,i]=[float(p[i][0]-q[i][0]),(p[i][1]-q[i][1])/1000,float((p[i][0]+q[i][0])/2-control[i][0])]
def report(names,omit=()):
    group=[i for i in keys if i not in omit]
    s=[st.fmean(t[a,i][0] for a in names)for i in group]
    lo,hi=interval(s)
    print(names,omit,'mean delta, SE, by-profile interval',*[round(v,5)for v in [sum(s),st.stdev(s)*math.sqrt(len(s)),lo,hi]])
    x=[t[a,i][1]for a in names for i in group]
    y=[t[a,i][0]for a in names for i in group]
    print('time score r', round(st.correlation(x,y),4),'rank',round(st.correlation([sum((a>b)+.5*(a==b)for a in x)for b in x],[sum((a>b)+.5*(a==b)for a in y)for b in y]),4))
    return sum(s)
report(arms);report(arms,[23]);report(['v36','v36c','v36d'])
rows=[]
for i in keys:
    p=dict(test=i)
    for a in arms:
        p[a+'_delta'],p[a+'_time_diff'],p[a+'_avg_vs27b']=t[a,i]
    p['mean_abs_diff']=st.fmean(abs(t[a,i][0])for a in arms)
    p['diff_rms']=math.sqrt(st.fmean(t[a,i][0]**2 for a in arms))
    p['mean_vs27b']=st.fmean(t[a,i][2]for a in arms)
    p['range_d']=t['v36d',i][0]
    p['d_c']=t['v36d',i][2]-t['v36c',i][2]
    rows.append(p)
with (out/'compiler_repeat.csv').open('w',newline='')as f:
    w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
print('test | mean abs | RMS | avg vs v27b | d vs c | v36d 20-23')
for r in sorted(rows,key=lambda u:-u['diff_rms'])[:7]:
    print(r['test'],*[round(r[k],5)for k in ['mean_abs_diff','diff_rms','mean_vs27b','d_c','range_d']])
total=sum(r['diff_rms']**2 for r in rows)
for select in [(23,),(10,23),(3,4,10,23)]:
    print(select,'squared diff share',round(sum(r['diff_rms']**2 for r in rows if r['test']in select)/total,5))
print('all cross-compiler mean best, v27b plus all')
for c in ['20','23','both']:
    def best(i):
        x=[control[i][0]]
        for v in arms:
            l,r=units[v]
            x.append(l[i][0]if c=='20'else r[i][0]if c=='23'else(l[i][0]+r[i][0])/2)
        return max(x)
    print(c,sum(best(i)for i in keys))
