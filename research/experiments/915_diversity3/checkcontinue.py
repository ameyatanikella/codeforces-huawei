from pathlib import Path
import csv,hashlib
d=Path(__file__).parent
ledger=list(csv.DictReader(open('research/results/official_results.csv')))
for line in (d/'continued.sha256').read_text().splitlines():
 sha,file=line.split()
 p=Path(file)
 b=p.read_bytes()
 assert hashlib.sha256(b).hexdigest()==sha and len(b)+b.count(b'\n')<=65536
 assert (d/(p.stem[7:]+'.cpp')).read_bytes()==Path('research/sources/former_names/solver_'+p.name).read_bytes()
 rows=[r for r in ledger if r['version']==p.stem+'_g23']
 if not rows:print(p.stem,'no official results recorded');continue
 assert list(map(lambda r:int(r['test']),rows))==list(range(1,26))
 assert all(int(r['time_ms'])<5000 and float(r['points'])>0 and float(r['mem_mb'])<256 for r in rows)
 print(p.stem,len(b)+b.count(b'\n'),max(int(r['time_ms']) for r in rows),sum(float(r['points']) for r in rows))
