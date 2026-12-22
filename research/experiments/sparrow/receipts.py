from pathlib import Path
import sys,hashlib,csv
from decimal import Decimal as D,ROUND_HALF_UP
d=Path(__file__).parent
ledger=list(csv.DictReader(open('research/results/official_results.csv')))
seen=set()
def check(sid,name,score,t,m,h):
 k=name+'_g23'
 assert sid not in seen
 seen.add(sid)
 a=Path('versions/compact')/(name+'.cpp');s=a.read_bytes()
 assert hashlib.sha256(s).hexdigest()==h and len(s)+s.count(b'\n')<=65536
 assert s==(Path('bin/sparrow')/(name+'_min.cpp')).read_bytes()
 assert (Path('research/sources/former_names')/('solver_'+name+'.cpp')).read_bytes()==(Path('bin/sparrow')/(name+'.cpp')).read_bytes()
 rows=[r for r in ledger if r['version']==k]
 raw=list(csv.DictReader((d/(sid+'.csv')).open()))
 for source in (raw,rows):
  source.sort(key=lambda r:int(r['test']))
  assert [int(r['test'])for r in source]==list(range(1,26))
 assert len(rows)==len(raw)==25 and all(all(u[q]==v[q]for q in u)for u,v in zip(rows,raw))
 from reported import tally
 assert tally((r["points"]for r in rows),score)==D(score)
 assert max(int(r['time_ms']) for r in rows)==int(t)<5000
 assert max(int(r['mem_mb']) for r in rows)==int(m)<256
 return D(score),name,sid,len(s)+s.count(b'\n')
scores=sorted([check(*q.split())for q in (d/'runs.tsv').read_text().splitlines()],reverse=True)
print(len(scores),'receipts matched')
for a in scores[:5]:print(*a)
