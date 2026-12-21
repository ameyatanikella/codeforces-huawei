"""Paired block analysis for the frozen files and continuation experiments."""
from pathlib import Path
from collections import defaultdict
from statistics import mean
import csv,sys,random
root=Path('research/results/v39')
def read(tag):
    return list(csv.DictReader((root/(tag+'.csv')).open()))
def ci(d):
    p=[mean(x) for x in d.values()]
    assert len(p)==25
    r=random.Random(391220)
    boot=sorted(sum(r.choices(p,k=25)) for _ in range(10000))
    return f"{sum(p):+.4f} [{boot[249]:+.4f},{boot[9749]:+.4f}]"
def frozen(tag):
    q=defaultdict(dict)
    arms=[]
    for t in read(tag):
        assert not int(t['status']),t
        if t['arm'] not in arms:arms.append(t['arm'])
        i=arms.index(t['arm'])
        z=q[t['name']]
        assert i not in z
        z[i]=float(t['score'])
        z['profile']=t['profile']
    sizes={'shadow':25,'trial':100,'confirm':100,'law_holdout':50,'law_shadow':25}
    assert len(arms)==4 and len(q)==sizes[tag]
    print(tag,len(q),arms)
    for i,j in [(2,0),(2,1),(2,3),(3,0),(2,-1)]:
        d=defaultdict(list)
        for t in q.values():
            base=t[j] if j>=0 else .5*(t[0]+t[3])
            d[t['profile']].append(t[i]-base)
        print(' ',arms[i],'vs',arms[j] if j>=0 else 'mean of original repeats', ci(d))
def suffix():
    rows=read('joins')+read('joins2')
    print('Saved-answer continuation. 300 ms each. 100 cases, two starting orders per case.')
    for a,b in [('pair','old'),('short','shortold'),('short','old')]:
        for source in ['v38_original','v36d','all']:
            q=defaultdict(dict)
            for t in rows:
                if t['arm'] not in (a,b) or source not in (t['start'],'all'):continue
                k=(t['name'],t['start'])
                assert t['arm'] not in q[k]
                q[k][t['arm']]=float(t['delta'])
            d=defaultdict(list)
            for (name,_),t in q.items():
                d[name.split('_')[0]].append(t[a]-t[b])
            print(source,len(q),*(f'{name} {25*mean(t[name] for t in q.values()):+.4f} ({sum(t[name]>1e-9 for t in q.values())})' for name in (a,b)),ci(d))
if __name__=='__main__':
    for tag in sys.argv[1:]:
        if tag=='suffix':suffix()
        else:frozen(tag)
