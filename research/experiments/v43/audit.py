"""Verify completeness, matched arms, timing, sources, references, and test separation."""
from pathlib import Path
from collections import Counter
import csv,json,hashlib,re
from statistics import mean
base=Path('bin/v43_study')
data=Path('research/results/v43')
assert (base/'release.cpp').read_bytes()==Path('versions/compact/v43.cpp').read_bytes()==(base/'primary.cpp').read_bytes()
assert (base/'release_readable.cpp').read_bytes()==Path('research/sources/former_names/solver_v43.cpp').read_bytes()
assert (base/'release').read_bytes()==Path('bin/v43').read_bytes()
s=Path('versions/compact/v43.cpp').read_bytes()
assert len(s)+s.count(b'\n')<=65536
for p in (data/'hashes.log').read_text().splitlines():
    key,name=p.split()
    assert hashlib.sha256(Path(name).read_bytes()).hexdigest()==key
print('Source byte checks passed.')
def digests(folder):
    items=json.loads((base/folder/'manifest.json').read_text())['cases']
    assert len(items)==100
    assert set(Counter(t['profile'] for t in items).values())=={4}
    return set(t['sha']for t in items)
dev,test=digests('dev'),digests('test')
assert len(dev)==len(test)==100 and dev.isdisjoint(test)
print('The two manifests have 100 distinct inputs each and no shared hashes.')
expected={'v38_original','v36d','release'}
def contents(tag):
    rows=list(csv.DictReader((data/(tag+'.csv')).open()))
    assert all(int(x['status'])==0 and float(x['score'])>0 and float(x['elapsed'])<=5.0 for x in rows)
    assert len(set((r['arm'],r['name'])for r in rows))==len(rows)
    return rows
for tag,n in [('diversify',25),('open',25),('assign',50),('balance',25),('fresh',100),('shadow',25),('slope',60)]:
    r=contents(tag)
    arms=Counter(a['arm']for a in r)
    assert len(arms)==(4 if 'release'in arms else 8) and set(arms.values())=={n}
    assert len({a['name']for a in r})==n
    if 'release'in arms:
        assert expected.issubset(arms)
        q={a['name']:float(a['score']) for a in r if a['arm']=='release'}
        d=[(v-mean(float(a['score']) for a in r if a['name']==name and a['arm'].startswith('v38_original'))) for name,v in q.items()]
        print(tag,len(r),'valid, delta',round(25*mean(d),5),'without best individual gain at original weight',round((sum(d)-max(d))*25/n,5),'max wall',max(float(a['elapsed'])for a in r if a['arm']=='release'))
    else:print(tag,len(r),'valid')
for f in ('research/results/analyses/v43_analysis.md','research/results/v43/method.md','research/experiments/v43/README.md'):
    p=Path(f)
    for v in re.findall(r'\]\(([^)]+)\)',p.read_text()):
        if not v.startswith(('https:','#')):assert(p.parent/v.split('#')[0]).is_file(),v
print('Report links exist.')
