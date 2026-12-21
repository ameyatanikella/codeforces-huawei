import random,statistics as st,csv,sys
from collections import defaultdict
def report(roots,arm0,arm1):
 by=defaultdict(lambda:defaultdict(dict))
 for root in roots:
    for r in csv.DictReader(open(root+'.csv')):
        by[r['family'],r['instance']][r['arm']][r['seed']]=float(r['points'])
 cases=defaultdict(list)
 for (fam,name),p in by.items():
    assert p[arm0].keys()==p[arm1].keys() and p[arm0]
    cases[fam].append([st.mean(p[a].values()) for a in (arm0,arm1)])
 print(roots)
 rng=random.Random(473)
 def delta(X):
    a,b=map(sum,zip(*X))
    return 100*(b/a-1)
 for fs in [[f] for f in cases]+[list(cases)]:
    X=sum([cases[f] for f in fs],[])
    bands=sorted(delta(sum([rng.choices(cases[f],k=len(cases[f])) for f in fs],[])) for _ in range(10000))
    w=sum(b-a>1e-8 for a,b in X); l=sum(a-b>1e-8 for a,b in X)
    print(','.join(fs), len(X), *[round(y,5) for y in map(sum,zip(*X))],round(delta(X),4),[round(bands[i],4) for i in (249,9749)],w,l,len(X)-w-l)
if __name__=='__main__':report(sys.argv[3:],sys.argv[1],sys.argv[2])
