"""Paired contrasts with groups of related inputs kept intact in every resample."""
from collections import defaultdict
from statistics import mean
import csv,sys,random,math, pathlib
result=pathlib.Path(__file__).resolve().parents[2]/"results/v42"
def describe(groups):
    x=[mean(t)for t in groups.values()]
    scale=25/len(x)
    rng=random.Random(42131907)
    resamples=sorted(scale*sum(rng.choices(x,k=len(x)))for _ in range(20000))
    v=[x for y in groups.values()for x in y]
    w=sum(t>1e-9 for t in v);l=sum(t< -1e-9 for t in v)
    return f"{scale*sum(x):+.4f} [{resamples[499]:+.4f}, {resamples[19499]:+.4f}] {w}/{l}/{len(v)-w-l}"
def panel(tag):
    q=defaultdict(dict)
    arms=[]
    for r in csv.DictReader((result/(tag+".csv")).open()):
        name=r['name'];arm=r['arm']
        if arm not in arms:arms.append(arm)
        assert arm not in q[name]
        q[name][arm]=r
    assert all(set(z)==set(arms) for z in q.values())
    refs=[a for a in arms if a.split(':')[0]=='v38_original']
    def family(t):
        return int(t.split('_')[1])//100 if t.startswith('slope_') else q[t][arms[0]]['profile']
    groups=defaultdict(list)
    for name in q:groups[family(name)].append(name)
    assert len(set(map(len,groups.values())))==1
    print(tag,len(q),'cases',len(groups),'profiles')
    target='tail' if tag.startswith('tail') else 'release'
    def score(t,a):
        if a=='originalMean':return mean(score(t,b)for b in refs)
        return float(q[t][a]['score'])
    for a in arms+['originalMean']:
        tail=[]
        if a in arms:
            times=[float(z[a]['elapsed']) for z in q.values()]
            tail=[f"max {max(times):.4f}s",'errors',sum(int(z[a]['status'])!=0 for z in q.values())]
        print(a,f'{25*mean(score(t,a)for t in q):.4f}',*tail)
    comparisons=[(target,b) for b in arms+['originalMean'] if b!=target]
    if len(refs)==2:comparisons.append(tuple(refs))
    for a,b in comparisons:
        d={k:[score(t,a)-score(t,b) for t in tt] for k,tt in groups.items()}
        print(a,'vs',b,describe(d))
    terms=[]
    for t in q:
        for b in refs:
            a1,a0=score(t,target),score(t,b)
            if min(a1,a0)<=0:continue
            f=(a1-a0)/math.log(a1/a0) if a1!=a0 else a0
            cost=f*(float(q[t][b]['cost'])-float(q[t][target]['cost']))
            risk=.002*f*(float(q[t][b]['risk'])-float(q[t][target]['risk']))
            terms.append((a1-a0-cost-risk,cost,risk))
    if len(terms)==len(q)*len(refs):
        print("change via gain, cost, risk relative to original mean",*(f"{25*mean(x):+.4f}"for x in zip(*terms)))
    with (result/(tag+'_by_profile.csv')).open('w',newline='')as f:
        w=csv.writer(f)
        w.writerow(['profile','cases',*arms,'originalMean','delta'])
        for k in sorted(groups,key=int):
            tt=groups[k]
            w.writerow([k,len(tt),*[mean(score(t,a)for t in tt)for a in arms+['originalMean']],mean(score(t,target)-score(t,'originalMean') for t in tt)])
if __name__=='__main__':
    for tag in sys.argv[1:]:panel(tag)
