"""Check v41 judge scorecards, compare runs, and optionally append missing results."""
import csv
import random
import sys
from decimal import Decimal as D
from hashlib import sha256
from pathlib import Path
from statistics import mean

here = Path(__file__).resolve().parent
results = here.parents[1] / 'results'
ledger = results / 'official_results.csv'
source = here.parents[2] / 'versions/compact/v41.cpp'
# Both Codeforces listings, normalized to LF and a single trailing newline.
assert sha256(source.read_bytes()).hexdigest() == '8b7cdb28aab94246af44d6120601739238ad4eedb7571ca5b050a363458ea51a'
# Each card has one time_ms, mem_mb and score triple per test in numeric order.
expected = {
    'v41_g23': ('402533718', '912.602', '5b5b8df72cffb62138c293442f5f7cb66f2aab03887bb7a993bced6103316dfd'),
    'v41_g20': ('402533761', '912.470', 'd2c720b022a894a25256387f4d328743e6e8f9cfb25595a3d36f3bf637891d6c'),
}
records = list(csv.reader(ledger.open()))
assert records[0] == ['version','test','time_ms','mem_mb','points']
new = []
for block in (here / 'reported.txt').read_text().strip().split('\n\n'):
    header, *lines = block.splitlines()
    arm, submission, shown = header.split()
    digest = sha256(('\n'.join(lines)+'\n').encode()).hexdigest()
    assert (submission, shown, digest) == expected.pop(arm)
    rows = [[arm,str(i),*line.split()] for i,line in enumerate(lines,1)]
    scores = [D(r[4]) for r in rows]
    assert len(rows) == 25 and sum(round(s,3) for s in scores) == D(shown)
    old = [r for r in records if r[0] == arm]
    if old:
        assert old == rows
    else:
        new.extend(rows)
    times = [int(r[2]) for r in rows]
    print(arm, submission, shown, 'raw', sum(scores), 'mean_ms', mean(times),
          'max_ms', max(times), 'max_MB', max(int(r[3]) for r in rows))
assert not expected

data = {}
for arm, i, t, m, score in records[1:] + new:
    by_case = data.setdefault(arm, {})
    assert 1 <= int(i) <= 25 and int(i) not in by_case
    by_case[int(i)] = D(score)

cases = range(1,26)
for base in ('v38_original','v40','v36d'):
    def changes(compiler):
        return [data['v41_g'+compiler][i]-data[base+'_g'+compiler][i] for i in cases]
    a, b = changes('23'), changes('20')
    combined = [(x+y)/2 for x,y in zip(a,b)]
    for label,d in [('23',a),('20',b),('mean',combined)]:
        rng = random.Random(39462)
        sample = list(map(float,d))
        boot = sorted(sum(rng.choices(sample,k=25)) for _ in range(20000))
        print('vs',base,label,f'{sum(d):+.6f}',sum(x>0 for x in d),sum(x<0 for x in d),
              d.count(0),f'[{boot[499]:+.5f},{boot[19499]:+.5f}]')
    if base == 'v38_original':
        with (results/'v41'/'official_by_case.csv').open('w',newline='') as f:
            w = csv.writer(f)
            w.writerow('test original_g23 v41_g23 delta23 original_g20 v41_g20 delta20 mean_delta'.split())
            for j,x in enumerate(combined):
                i = j+1
                w.writerow([i,data['v38_original_g23'][i],data['v41_g23'][i],a[j],
                            data['v38_original_g20'][i],data['v41_g20'][i],b[j],x])
        for j in sorted(range(25),key=lambda j: abs(combined[j]),reverse=True)[:6]:
            print('case',j+1,*(f'{d[j]:+.6f}' for d in (a,b,combined)))
        print('Without test 23',*(f'{sum(d)-d[22]:+.6f}' for d in (a,b,combined)))
        print('Both lower', [i for i in cases if max(a[i-1],b[i-1])<0])
        print('Both higher', [i for i in cases if min(a[i-1],b[i-1])>0])
print('Best observed per test across',len(data),'run labels',sum(max(r[i] for r in data.values() if i in r) for i in cases))
if new and '--append' in sys.argv:
    assert list(csv.reader(ledger.open())) == records
    with ledger.open('a',newline='') as f:
        csv.writer(f).writerows(new)
    assert list(csv.reader(ledger.open())) == records + new
