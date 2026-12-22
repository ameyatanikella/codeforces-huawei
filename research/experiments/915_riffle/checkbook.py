import hashlib,csv,collections,re
from pathlib import Path
d=Path(__file__).parent
ledger=collections.defaultdict(list)
for r in csv.DictReader(open('research/results/official_results.csv')):
 ledger[r['version']].append(r)
labels=set()
for row in (d/'sha256.txt').read_text().splitlines():
 h,file=row.split(); f=Path(file)
 raw=f.read_bytes()
 size=len(raw)+raw.count(b'\n')
 assert size<65536 and hashlib.sha256(raw).hexdigest()==h
 assert (d/(f.stem[7:]+'.cpp')).read_bytes()==(Path('research/sources/former_names')/('solver_'+f.name)).read_bytes()
 runs=ledger[f.stem+'_g23']
 assert len(runs)==25 and {int(r['test']) for r in runs}==set(range(1,26))
 assert all(0<float(r['points'])<=100 and int(r['time_ms'])<=5000 and int(r['mem_mb'])<=256 for r in runs)
 labels.add(f.name)
 print(f.name,size,round(sum(float(r['points']) for r in runs),5),max(int(r['time_ms']) for r in runs))
assert len(labels)==len((d/'sha256.txt').read_text().splitlines())
assert labels==set(re.findall(r'^\| (memo915\w+\.cpp) \|',(d/'README.md').read_text(),re.M))
