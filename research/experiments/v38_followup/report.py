"""Check source identity and Codeforces totals before appending the four reported runs."""
from pathlib import Path
from hashlib import sha256
from decimal import Decimal as D
import csv,statistics as st,random,sys
here=Path(__file__).resolve().parent
ledger=here.parents[1]/'results/official_results.csv'
source=here.parents[2]/'versions/compact'
ids={'v38_original':'6d471e3801c64ffaa93d9f4817dfa091b975314b5d6e508466fc39492cfd28e5',
     'v38':'fd252db07d66418e2e08da3650d24077f71d675285c6bb79fb1c91f0ed9ecc5a'}
for v,h in ids.items():
    assert sha256((source/(v+'.cpp')).read_bytes()).hexdigest()==h
records=list(csv.reader(ledger.open()))
new=[]
for block in (here/'reported.txt').read_text().strip().split('\n\n'):
    title,*lines=block.splitlines()
    arm,number,score=title.split()
    rows=[[arm,str(j+1),*line.split()] for j,line in enumerate(lines)]
    t=[D(r[4]) for r in rows]
    assert len(rows)==25 and sum(round(x,3) for x in t)==D(score)
    print(arm,number,score,sum(t),'mean ms',st.mean([int(r[2]) for r in rows]),'peak ms',max(int(r[2]) for r in rows))
    missing=[r for r in records if r[0]==arm]
    if missing:assert missing==rows
    else:new+=rows
if new and '--append' in sys.argv:
    with ledger.open('a',newline='') as f:csv.writer(f).writerows(new)
    assert list(csv.reader(ledger.open()))==records+new
records+=new
def values(a,c):
    rows=sorted((r for r in records if r[0]==a+'_g'+c),key=lambda r:int(r[1]))
    assert [int(r[1]) for r in rows]==list(range(1,26))
    return [float(r[4]) for r in rows]
def compare(a,b,c):
    p=[(u-v) for u,v in zip(values(a,c),values(b,c))]
    return p
for a,b in [('v38','v38_original'),('v38_original','v36d'),('v38','v36d')]:
    x,y=(compare(a,b,c) for c in ('20','23'))
    for label,v in zip(['20','23','mean'],[x,y,[(u+w)/2 for u,w in zip(x,y)]]):
        g=random.Random(380123)
        z=sorted(sum(g.choices(v,k=25)) for i in range(20000))
        print(a,b,label,round(sum(v),6),[sum(u>0 for u in v),sum(u<0 for u in v),sum(u==0 for u in v)],round(z[500],5),round(z[19499],5),'except #10',round(sum(v)-v[9],6))

