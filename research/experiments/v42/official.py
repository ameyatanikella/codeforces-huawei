from pathlib import Path
import csv,sys
from decimal import Decimal as D
folder=Path(__file__).resolve().parent
src=(folder.parents[2]/'versions/compact/v41.cpp').read_bytes().rstrip(b'\n')
h=0
for b in src: h=(h*31+b)&0xffffffff
# Checksums over both source listings, copied from the browser with LF.
assert (len(src),h)==(64415,1945024065)
ledger=folder.parents[1]/'results/official_results.csv'
data=list(csv.reader(ledger.open()))
add=[]
for q in (folder/'reported.txt').read_text().strip().split('\n\n'):
    title,*lines=q.splitlines()
    name,id,total=title.split()
    rows=[[name,str(i),*l.split()]for i,l in enumerate(lines,1)]
    pts=[D(r[-1])for r in rows]
    assert len(rows)==25 and sum(round(s,3) for s in pts)==D(total)
    old=[r for r in data if r[0]==name]
    if old:assert len(old)==25 and all(a[:4]==b[:4] and D(a[4])==D(b[4]) for a,b in zip(old,rows))
    else:add.extend(rows)
    base=[D(r[-1])for r in data if r[0]==name.replace('v41','v38_original')]
    assert len(base)==25
    print(name,id,'display',total,'raw',sum(pts),'vs original',sum(pts)-sum(base))
print('Historical best per case, summed',sum(max(D(r[-1])for r in data+add if r[1]==str(t)) for t in range(1,26)))
if add and '--append' in sys.argv:
    assert list(csv.reader(ledger.open()))==data
    with ledger.open('a',newline='') as f: csv.writer(f).writerows(add)
