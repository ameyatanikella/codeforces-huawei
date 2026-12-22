"""Validate the saved experiment identities, sample coverage and scorer statuses."""
from pathlib import Path
import csv,hashlib,json
d=Path(__file__).resolve().parent
orig=(d/'original.cpp').read_bytes()
assert hashlib.sha256(orig).hexdigest()==json.loads((d.parent/'v36/v36c.lock.json').read_text())['readable_sha256']
assert orig==Path('research/sources/former_names/solver_v36c.cpp').read_bytes()
assert (d/'repeat38.cpp').read_bytes()==Path('versions/compact/v38_original.cpp').read_bytes()
trellis=orig[orig.index(b'struct Trellis{'):orig.index(b'static Trellis net;')]
print('v36c trellis',len(trellis),hashlib.sha256(trellis).hexdigest())
for name in ('quarry','strata36','contrast36'):
 code=(d/(name+'.cpp')).read_bytes()
 assert trellis in code and code==Path('research/sources/former_names/solver_'+name+'.cpp').read_bytes()
 packed=Path('versions/compact/'+name+'.cpp').read_bytes()
 size=len(packed)+packed.count(b'\n')-packed.count(b'\r\n')
 assert size<=65536
 print(name,'CRLF',size,'packed sha256',hashlib.sha256(packed).hexdigest())
for tag in ('reference','capture1','early','shifts','intermediates','feedback','combined','turnover','policy','learn25','identical','linked','contest25','shadow','depth25'):
 p=Path('bin/quarry')/tag/'scores.csv'
 if not p.exists():continue
 rows=list(csv.DictReader(p.open()))
 cases={r['file']for r in rows};arms={r['arm'] for r in rows}
 assert len(rows)==len({(r['file'],r['arm'])for r in rows})==len(cases)*len(arms)
 assert len(cases) in (12,25) and {'v38','v36d','v36c','repeat'}<=arms
 assert all(0<=float(r['cost'])<=1 for r in rows)
 print(tag,len(cases),len(arms),len(rows))
