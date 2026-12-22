"""Check v42b judge scorecards, compare runs, and optionally append missing results."""
import csv
import random
import sys
from decimal import Decimal as D
from hashlib import sha256
from pathlib import Path
from statistics import mean

if not __debug__:
    raise RuntimeError('Run with assertions enabled to validate the scorecards.')

here = Path(__file__).resolve().parent
results = here.parents[1] / 'results'
ledger = results / 'official_results.csv'
source = here.parents[2] / 'versions/compact/v42b.cpp'
# Check the compact local LF file and the two Codeforces listing checksums.
raw = source.read_bytes()
assert sha256(raw).hexdigest() == '5480e0947722cab16a31d6792c42f60e1e665428da1f01d621082cb7ac4c1a60'
listing = raw.rstrip(b'\n')
checksum = 0
for byte in listing:
    checksum = (31 * checksum + byte) & 0xffffffff
assert (len(listing), checksum) == (64233, 1611910843)
print('Local listing length and unsigned 31-fold checksum', len(listing), checksum)

expected = {
    'v42b_g23': ('402536336', '912.632', '6aff119fa931caff475623c8910f78bebc3a7dabddfee3bd4056d88d242b7e2a'),
    'v42b_g20': ('402536343', '912.643', 'c539b0f5118df3084949eaa43630105d9ba4a8cf2de081f8f33aa2befc48da99'),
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
    assert all(len(r)==5 and 0 <= int(r[2]) <= 5000 and 0 < int(r[3]) <= 256 for r in rows)
    scores = [D(r[4]) for r in rows]
    assert all(0 < x <= 100 and x.as_tuple().exponent >= -10 for x in scores)
    for r,x in zip(rows,scores):
        r[4] = format(x, '.10f')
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
for base in ('v38_original','v38','v41','v36d'):
    print('Sum of rounded test scores',base,*[sum(round(x,3) for x in data[base+'_g'+c].values()) for c in ('23','20')])
    def changes(compiler):
        return [data['v42b_g'+compiler][i]-data[base+'_g'+compiler][i] for i in cases]
    a, b = changes('23'), changes('20')
    combined = [(x+y)/2 for x,y in zip(a,b)]
    for label,d in [('23',a),('20',b),('mean',combined)]:
        rng = random.Random(39462)
        sample = list(map(float,d))
        boot = sorted(sum(rng.choices(sample,k=25)) for _ in range(20000))
        print('vs',base,label,f'{sum(d):+.6f}',sum(x>0 for x in d),sum(x<0 for x in d),
              d.count(0),f'[{boot[499]:+.5f},{boot[19499]:+.5f}]')
    if base == 'v38_original':
        with (results/'v42'/'tail_official_by_case.csv').open('w',newline='') as f:
            w = csv.writer(f)
            w.writerow('test original_g23 v42b_g23 delta23 original_g20 v42b_g20 delta20 mean_delta'.split())
            for j,x in enumerate(combined):
                i = j+1
                w.writerow([i,data['v38_original_g23'][i],data['v42b_g23'][i],a[j],
                            data['v38_original_g20'][i],data['v42b_g20'][i],b[j],x])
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
