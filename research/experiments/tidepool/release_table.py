from pathlib import Path
from decimal import Decimal
from collections import Counter
import csv,hashlib,json
d=Path(__file__).parent
def get(p):
 return list(csv.DictReader(p.open()))
def releases():
 cases_seen=set()
 for file in sorted(d.glob('*50.json')):
  inputs=json.loads(file.read_text())['cases']
  assert len(inputs)==50 and set(Counter(x['profile']for x in inputs).values())=={2}
  for v in inputs:
   assert v['sha']not in cases_seen
   cases_seen.add(v['sha'])
 if (d/'helix100.json').is_file():
  independent=json.loads((d/'helix100.json').read_text())['cases']
  extra={x['sha']for x in independent}
  assert len(extra)==100 and not extra&cases_seen
  cases_seen.update(extra)
 print(len(cases_seen),'unique synthetic cases')
 table=[]
 ledger=get(Path('research/results/official_results.csv'))
 for p in sorted(d.glob('[0-9]*.csv')):
  rows=get(p);assert len(rows)==25
  name=rows[0]['version']
  assert [r['points']for r in ledger if r['version']==name]==[r['points']for r in rows]
  score=sum(round(Decimal(r['points']),3)for r in rows)
  path=Path('versions/compact')/(name.removesuffix('_g23')+'.cpp')
  data=path.read_bytes()
  assert len(data)+data.count(b'\n')<=65536
  table.append([name,p.stem,score,max(int(r['time_ms'])for r in rows),max(int(r['mem_mb'])for r in rows),str(path),len(data),len(data)+data.count(b'\n'),hashlib.sha256(data).hexdigest(),'https://codeforces.com/contest/2291/submission/'+p.stem])
 with (d/'releases.csv').open('w',newline='')as f:
  w=csv.writer(f);w.writerow('solver submission display max_ms max_MB file bytes CRLF sha256 url'.split());w.writerows(table)
 for r in table:print(*r[:5])
if __name__=='__main__':releases()
