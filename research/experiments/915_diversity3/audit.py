import csv,hashlib,json,collections
from pathlib import Path
d=Path(__file__).parent
rows=[];runs=0
for panel,names in zip(range(3,11),['screen scout niche bands','vary check elite','donor group validate','rare split weave river','confirm flowing joins nominal','duplex feedback reconnect five','tie distance finals','combo repeatcombo paircheck']):
 panel=Path(f'bin/cf_local/cases/diversity{panel}915')
 meta={r['id']:r for r in json.loads((panel/'manifest.json').read_text())['cases']}
 for name in names.split():
  table=list(csv.DictReader(open(d/(name+'.csv'))))
  cases=sorted(set(r['case'] for r in table))
  assert len(cases)==(50 if name in ('check','validate','finals','paircheck') else 25)
  assert len(table)==len(cases)*len(set(r['arm'] for r in table))
  assert all(0<float(r['points'])<=100 for r in table)
  runs+=len(table)
  for case in cases:
   f=panel/(case+'.in')
   sha=hashlib.sha256(f.read_bytes()).hexdigest()
   rows.append((name,panel.name,case,meta[case]['seed'],sha))
assert len(rows)==len(set(r[-1] for r in rows))
with (d/'audit.csv').open('w') as h:
 w=csv.writer(h);w.writerow(['study','directory','case','seed','sha256']);w.writerows(rows)
print(len(rows),'different inputs',runs,'positive scores')
official=list(csv.DictReader(open('research/results/official_results.csv')))
for key in ['crowd','nearest','splice','loop','toggle']:
 scores=[r for r in official if r['version']=='memo915'+key+'_g23']
 assert [int(r['test']) for r in scores]==list(range(1,26))
 assert all(float(r['points'])>0 and int(r['time_ms'])<5000 and int(r['mem_mb'])<256 for r in scores)
 b=Path('versions/compact/memo915'+key+'.cpp').read_bytes()
 print(key,len(b)+b.count(b'\n'),hashlib.sha256(b).hexdigest()[:16])
