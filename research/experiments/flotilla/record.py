import sys,csv,statistics,decimal
from pathlib import Path
sid,label=sys.argv[1:]
source=Path('versions/compact/'+label+'.cpp')
assert sid.isnumeric() and source.exists()
label+='_g23'
ledger=Path('research/results/official_results.csv')
rows=list(csv.DictReader(ledger.open()))
reference={int(r['test']):r['points'] for r in rows if r['version']=='spinnaker_g23'}
parts=[line.split() for line in sys.stdin.read().strip().splitlines()]
assert len(parts)==25 and len(reference)==25 and all(len(a)==3 for a in parts)
assert not any(r['version']==label for r in rows)
destination=Path(__file__).with_name(sid+'.csv')
with destination.open('x',newline='')as f:
 w=csv.writer(f)
 w.writerow(['submission','version','test','time_ms','mem_mb','points','spinnaker_points','delta'])
 for i,(t,m,v) in enumerate(parts,1):
  assert int(t)<=5000 and int(m)<=256 and 0<float(v)<101
  w.writerow([sid,label,i,t,m,v,reference[i],'%.10f'%(float(v)-float(reference[i]))])
with ledger.open('a',newline='')as f:
 w=csv.writer(f)
 for i,(t,m,v)in enumerate(parts,1):w.writerow([label,i,t,m,v])
assert [r['points'] for r in csv.DictReader(ledger.open()) if r['version']==label]==[v for t,m,v in parts]
print(label,'sum',sum(float(v)for t,m,v in parts),'display',sum(round(decimal.Decimal(v),3)for t,m,v in parts),'max time',max(int(t) for t,m,v in parts),'max memory',max(int(m) for t,m,v in parts),'wins',sum(float(v)>float(reference[i]) for i,(t,m,v)in enumerate(parts,1)))
