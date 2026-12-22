import csv,json,statistics,math
from collections import defaultdict
from pathlib import Path
arms=['pathlk65','pathlk47','pathlk64','dunlin','spoonbill','judge403035776']
features=['n','density','span','budget_ratio','q_avg']
groups=[]
for c in 'defghi':
    p='lkdeployed_'+c
    info=json.load(open(Path('bin/dunlin_base')/p/'info.json'))
    d=Path('bin/dunlin_base')/info['group']
    cases={x['id']:x for x in json.load(open(d/'manifest.json'))['cases'] if x['sibling']==info['sibling']}
    sc=defaultdict(dict)
    for r in csv.DictReader(open(Path('research/experiments/dunlin_base')/(p+'.csv'))):
        sc[r['id']][r['tag']]=float(r['points'])
    rows=[]
    for name,x in cases.items():
        a=sc[name]
        vals={t:statistics.mean(a[t2] for t2 in (t,t+'~') if t2 in a) for t in arms}
        features0=dict(n=x['n'],density=x['arcs']/x['n'],span=x['mean_span']/x['n'],budget_ratio=x['anchors']/x['budget'],q_avg=x['qsum']/x['n'])
        rows.append((features0,vals))
    groups.append(rows)
def effects(rows,predict,ref='pathlk65'):
    return [score[predict(f)]-score[ref] for f,score in rows]
def measure(rows,predict,ref='pathlk65'):
    v=effects(rows,predict,ref)
    return 25*statistics.mean(v), 25*statistics.stdev(v)/len(v)**.5
def fit(rows,arms,penalty=.055):
    best=(-1e9,None,None)
    for arm in arms:
        val=measure(rows,lambda f:arm)[0]
        if val>best[0]:best=(val,(None,0,arm,arm),lambda f,a=arm:a)
    for feat in features:
        values=sorted(f[feat] for f,_ in rows)
        for k in range(len(rows)//5,4*len(rows)//5, max(1,len(rows)//10)):
            th=(values[k-1]+values[k])/2
            l=[r for r in rows if r[0][feat]<th]; r=[r for r in rows if r[0][feat]>=th]
            if min(len(l),len(r))<25:continue
            a=max(arms,key=lambda a:statistics.mean(s[a]-s['pathlk65'] for _,s in l))
            b=max(arms,key=lambda a:statistics.mean(s[a]-s['pathlk65'] for _,s in r))
            if a==b:continue
            p=lambda f,feat=feat,th=th,a=a,b=b:a if f[feat]<th else b
            val=measure(rows,p)[0]-penalty
            if val>best[0]:best=(val,(feat,th,a,b),p)
    return best
all_rows=[r for g in groups for r in g]
print('single-arm paired gains:')
for a in arms:print(a,*(round(x,4) for x in measure(all_rows,lambda f:a)))
print('local oracle',25*statistics.mean(max(s[a] for a in arms)-s['pathlk65'] for _,s in all_rows))
for shortlist in (arms[:2],arms[:3],arms):
    oos=[]
    models=[]
    print('shortlist',shortlist)
    for i,g in enumerate(groups):
        train=[r for j,h in enumerate(groups) if j!=i for r in h]
        _,m,p=fit(train,shortlist)
        values=effects(g,p);oos.extend(values);models.append(m)
        print(i,m,round(25*statistics.mean(values),4))
    print('cross validation',round(25*statistics.mean(oos),4),round(25*statistics.stdev(oos)/len(oos)**.5,4))
    _,m,p=fit(all_rows,shortlist)
    print('all',m,measure(all_rows,p))
