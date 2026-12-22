import csv,hashlib,json,collections
from pathlib import Path
d=Path(__file__).parent
rows=[];runs=0
for panel,names in zip(range(1,16),['free replay beam zip','match links bidir','check recheck validation','lifted walks ideals nominal','longrun woven ranked crosscheck','lanes pathcompare endcheck fibres','extended completion rippled followup','holdplots reroute scale merges','porttest transfer growing growthcheck','balanced qualify decide fastpair','credit core cycles checklast','bright unlocktrial fusion','revalidate','landing reversal latearcstudy longarc','arcverify']):
 panel=Path(f'bin/cf_local/cases/riffle{panel}915')
 meta={r['id']:r for r in json.loads((panel/'manifest.json').read_text())['cases']}
 for name in names.split():
  table=list(csv.DictReader(open(d/(name+'.csv'))))
  cases=sorted(set(r['case'] for r in table))
  assert len(cases)==(50 if name in ('validation','bidir','bright') else 25)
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
previous=set()
for f in (d.parent/'915_diversity3/audit.csv',d.parent/'915_diversity3/continued.csv',d.parent/'915_stride2/audit.csv'):
 previous.update(r['sha256'] for r in csv.DictReader(open(f)))
assert not previous.intersection(row[-1] for row in rows)
print('No input overlaps with',len(previous),'earlier cases')
