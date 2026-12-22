import csv,hashlib,json,collections
from pathlib import Path
d=Path(__file__).parent
rows=[];runs=0
for panel,names in zip(range(11,15),['defect choice compare confirmcuts','distinct auction pairedcuts','arch archhold archfinal','meetverify headtohead packed']):
 panel=Path(f'bin/cf_local/cases/diversity{panel}915')
 meta={r['id']:r for r in json.loads((panel/'manifest.json').read_text())['cases']}
 for name in names.split():
  table=list(csv.DictReader(open(d/(name+'.csv'))))
  cases=sorted(set(r['case'] for r in table))
  assert len(cases)==(50 if name in ('check','validate','finals','paircheck','pairedcuts','archfinal','meetverify') else 25)
  assert len(table)==len(cases)*len(set(r['arm'] for r in table))
  assert all(0<float(r['points'])<=100 for r in table)
  runs+=len(table)
  for case in cases:
   f=panel/(case+'.in')
   sha=hashlib.sha256(f.read_bytes()).hexdigest()
   rows.append((name,panel.name,case,meta[case]['seed'],sha))
assert len(rows)==len(set(r[-1] for r in rows))
with (d/'continued.csv').open('w') as h:
 w=csv.writer(h);w.writerow(['study','directory','case','seed','sha256']);w.writerows(rows)
print(len(rows),'different inputs',runs,'positive scores')
previous=set()
for f in (d/'audit.csv',d.parent/'915_stride2/audit.csv'):
 previous.update(r['sha256'] for r in csv.DictReader(open(f)))
assert not previous.intersection(row[-1] for row in rows)
print('No input overlaps with',len(previous),'earlier cases')
