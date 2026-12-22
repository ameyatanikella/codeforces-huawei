"""Validate the two v40 Codeforces listings and report paired raw score changes."""
import csv
import random
import sys
from decimal import Decimal as D
from hashlib import sha256
from pathlib import Path
from statistics import mean

here=Path(__file__).resolve().parent
results=here.parents[1]/'results'
ledger=results/'official_results.csv'
# Digests of the browser listings with LF and one trailing newline. For test
# results the three retained fields are time_ms, mem_mb and ten-place score.
source=here.parents[2]/'versions/compact/v40.cpp'
assert sha256(source.read_bytes()).hexdigest()=='5f93b4fc1b1c76cf6471ea10efb851d3569a26289c2efd2a5b512f750fd8f203'
expected={
 'v40_g23':('402531958','912.839','9fd3176e9516a8245e30fdf7938b4a7666dc26913508932a0cddd201422221d3'),
 'v40_g20':('402531972','912.147','79665e4bfd55aaf126c4e280a955f24724d7515f12f5419635df5eac112be98f')
}
records=list(csv.reader(ledger.open()))
assert records[0]==['version','test','time_ms','mem_mb','points']
new=[]
for block in (here/'reported.txt').read_text().strip().split('\n\n'):
    header,*lines=block.splitlines()
    arm,submission,shown=header.split()
    digest=sha256(('\n'.join(lines)+'\n').encode()).hexdigest()
    assert (submission,shown,digest)==expected.pop(arm)
    rows=[[arm,str(i),*line.split()] for i,line in enumerate(lines,1)]
    score=[D(r[4]) for r in rows]
    assert len(rows)==25 and sum(round(s,3) for s in score)==D(shown)
    old=[r for r in records if r[0]==arm]
    if old:assert old==rows
    else:new.extend(rows)
    times=[int(r[2]) for r in rows]
    print(arm,submission,shown,'raw',sum(score),'mean_ms',mean(times),'max_ms',max(times),'max_MB',max(int(r[3]) for r in rows))
assert not expected
data={}
for arm,i,t,m,s in records[1:]+new:
    data.setdefault(arm,{})[int(i)]=D(s)
def scores(arm):
    return [data[arm][i] for i in range(1,26)]
def delta(base,c):
    return [v-b for v,b in zip(scores('v40_g'+c),scores(base+'_g'+c))]
for base in ('v38_original','v39','v36d'):
    a,b=[delta(base,c) for c in ('23','20')]
    combined=[(u+v)/2 for u,v in zip(a,b)]
    for name,d in zip(('23','20','mean'),(a,b,combined)):
        rng=random.Random(39462)
        p=list(map(float,d))
        boots=sorted(sum(rng.choices(p,k=25)) for _ in range(20000))
        print('vs',base,name,f'{sum(d):+.6f}',*[sum(x>0 for x in d),sum(x<0 for x in d),d.count(0)],
              f'[{boots[499]:+.5f},{boots[19499]:+.5f}]')
    if base=='v38_original':
        with (results/'v40'/'official_by_case.csv').open('w',newline='') as f:
            w=csv.writer(f)
            w.writerow('test original_g23 v40_g23 delta23 original_g20 v40_g20 delta20 mean_delta'.split())
            for i,x in enumerate(combined,1):
                w.writerow([i,data['v38_original_g23'][i],data['v40_g23'][i],a[i-1],
                            data['v38_original_g20'][i],data['v40_g20'][i],b[i-1],x])
        for i in sorted(range(25),key=lambda k:abs(combined[k]),reverse=True)[:5]:
            print(i+1,*(f'{z[i]:+.6f}' for z in (a,b,combined)))
        k=min(range(25),key=combined.__getitem__)
        print('Excluding largest mean loss',k+1,*(f'{sum(z)-z[k]:+.6f}' for z in (a,b,combined)))
        worst=sorted(range(25),key=combined.__getitem__)[:2]
        print('Two largest mean losses',*(i+1 for i in worst),'fraction of net loss',sum(combined[i] for i in worst)/sum(combined))
        print('Remaining tests',*(f'{sum(x for i,x in enumerate(z) if i not in worst):+.6f}' for z in (a,b,combined)))
        previous=('v36d','v37','v37b','v37c','v38_original','v38','v39')
        spread=[sum((data[v+'_g23'][i]-data[v+'_g20'][i])**2 for v in previous) for i in range(1,26)]
        print('Fraction of squared compiler differences across',*previous,sum(spread[i] for i in worst)/sum(spread))
        print('Total from best score per test across original and v40',sum(map(max,zip(*(scores(v+'_g'+c) for v in (base,'v40') for c in ('23','20'))))))
for arm,row in data.items():
    absent=sorted(set(range(1,26))-set(row))
    if absent:print('Incomplete historical run',arm,'missing',absent)
print('Total from the best observed score per test across',len(data),'records',sum(max(row[i] for row in data.values() if i in row) for i in range(1,26)))
if new and '--append' in sys.argv:
    assert list(csv.reader(ledger.open()))==records
    with ledger.open('a',newline='') as f:csv.writer(f).writerows(new)
    assert list(csv.reader(ledger.open()))==records+new
