"""Resample profile means, keeping every solver and sibling of a profile together."""
from pathlib import Path
from collections import defaultdict
from statistics import mean
import csv,sys,random,math
root=Path('research/results/v41')
def ci(d):
    p=[mean(x) for x in d.values()]
    assert len(p)==25
    r=random.Random(391220)
    boot=sorted(sum(r.choices(p,k=25)) for _ in range(10000))
    return f"{sum(p):+.4f} [{boot[249]:+.4f},{boot[9749]:+.4f}]"
def frozen(tag):
    q=defaultdict(dict)
    arms=[]
    with (root/(tag+'.csv')).open() as f:
        for t in csv.DictReader(f):
            assert not int(t['status']),t
            if t['arm'] not in arms:arms.append(t['arm'])
            i=arms.index(t['arm'])
            z=q[t['name']]
            assert i not in z
            z[i]=t
    sizes={'shadow':25,'confirm':100}
    assert len(arms)==5 and len(q)==sizes[tag]
    assert arms[:3]==['v38_original','v36d','release'] and arms[3].startswith('v38_original:') and arms[4]=='v40'
    def score(t,i):
        if i==-1:return (score(t,0)+score(t,3))/2
        return float(t[i]['score'])
    def label(i):
        return arms[i] if i>=0 else 'mean of original repeats'
    print(tag,len(q),'cases')
    for i in [0,3,-1,1,4,2]:
        print(' ',label(i),f"{25*mean(score(t,i) for t in q.values()):.4f}",
              'max seconds '+str(max(float(t[i]['elapsed']) for t in q.values())) if i>=0 else '')
    for i,j in [(2,0),(2,1),(2,3),(2,4),(3,0),(2,-1)]:
        d=defaultdict(list)
        for t in q.values():
            d[t[i]['profile']].append(score(t,i)-score(t,j))
        assert all(len(a)==sizes[tag]//25 for a in d.values())
        changes=[v for seq in d.values() for v in seq]
        w=sum(v>1e-9 for v in changes)
        l=sum(v<-1e-9 for v in changes)
        print(' ',label(i),'vs',label(j),ci(d),f'{w}/{l}/{len(q)-w-l}')
    rows=[]
    for t in q.values():
        for j in [0,3]:
            a,b=score(t,2),score(t,j)
            f=(a-b)/math.log(a/b) if a!=b else a
            c=f*(float(t[j]['cost'])-float(t[2]['cost']))
            r=.002*f*(float(t[j]['risk'])-float(t[2]['risk']))
            rows.append((a-b-c-r,c,r))
    print('  vs original mean, quality / cost / risk',*(f'{25*mean(col):+.4f}' for col in zip(*rows)))
if __name__=='__main__':
    for tag in sys.argv[1:]:frozen(tag)
