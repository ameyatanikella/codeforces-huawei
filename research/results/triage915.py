import csv, collections, statistics as st
from pathlib import Path
root=Path(__file__).resolve().parent
runs=collections.defaultdict(dict)
for v,t,ms,mb,p in list(csv.reader(open(root/'official_results.csv')))[1:]:
    runs[v][int(t)]=float(p)
tests=range(1,26)
runs={v:r for v,r in runs.items() if set(r)==set(tests) and min(r.values())>0}
rank=sorted(runs,key=lambda v: -sum(runs[v].values()))
print(len(rank),[(v,round(sum(runs[v].values()),6)) for v in rank[:8]])
base=runs['hyb3b2_g23']
new=runs['repair23_g23']
d=[new[t]-base[t] for t in tests]
print(sum(new.values()),sum(d),sum(x>0 for x in d),sum(x<0 for x in d))
print('test   delta   max-base  top50 p90-base   top50 wins over base   peak version')
peak=0
for t in tests:
    best=max(rank,key=lambda v:runs[v][t])
    peak+=runs[best][t]
    a=sorted(runs[v][t]-base[t] for v in rank[:50])
    print('%2d %+9.5f %9.5f %+9.5f %3d %s'%(t,d[t-1],runs[best][t]-base[t],a[44],sum(x>0 for x in a),best))
print('oracle',peak)
for tag in ['h1','h2']:
    rows=collections.defaultdict(dict)
    for c,v,s,p in csv.reader(open(root.parent/'experiments/opus915/runs'/f'{tag}.csv')):
        rows[c,s][v]=float(p)
    for f in sorted({Path(c).name[:3] for c,s in rows}):
        r=[a for (c,s),a in rows.items() if Path(c).name.startswith(f)]
        assert min(min(a.values()) for a in r)>0
        print(tag,f,len(r), {v:round(st.mean(a[v]-(a['base']+a['rep'])/2 for a in r),4) for v in r[0] if v not in ('base','rep')})
        if tag=='h2':
            for v in ('s2w3','s45w3'):
                dif=[a[v]-(a['base']+a['rep'])/2 for a in r]
                print(v,'wins',sum(x>0 for x in dif),'SE',round(st.stdev(dif)/len(dif)**.5,4),'range',round(min(dif),4),round(max(dif),4))
# Estimate within-input contrasts across randomized settings of other parameters.
for fam,j,level in [('p23',7,0),('p23',10,0),('p06',4,2),('p06',0,0)]:
    groups=collections.defaultdict(lambda:collections.defaultdict(list))
    for r in csv.reader(open(root.parent/'experiments/opus915/runs/d2.csv')):
        if r[0]==fam and float(r[2])>0:
            groups[r[1]][int(r[3+j])].append(float(r[2]))
    dif=[st.mean(a[level])-st.mean(a[1]) for a in groups.values() if a[level] and a[1]]
    print(fam,j,level,len(dif),sum(x>0 for x in dif),round(st.mean(dif),4), round(st.stdev(dif)/len(dif)**.5,4))
