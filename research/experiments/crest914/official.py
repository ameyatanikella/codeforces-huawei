import csv,sys
from pathlib import Path
name,sid=sys.argv[1:]
rows=[l.split() for l in sys.stdin.read().splitlines() if l.strip()]
assert len(rows)==25 and all(len(r)==3 for r in rows)
p=Path('research/results/official_results.csv')
data=list(csv.DictReader(p.open()))
key=name+'_g23'
base=[float(r['points']) for r in data if r['version']=='undertow_g23']
assert len(base)==25
with (Path(__file__).parent/(sid+'.csv')).open('w') as f:
 w=csv.writer(f);w.writerow(['version','test','time_ms','mem_mb','points','delta'])
 for i,r in enumerate(rows):w.writerow([key,i+1,*r,round(float(r[2])-base[i],10)])
if not any(r['version']==key for r in data):
 with p.open('a',newline='') as f:
  w=csv.writer(f)
  for i,r in enumerate(rows):w.writerow([key,i+1,*r])
print(key,sum(float(r[2]) for r in rows),sum(round(float(r[2]),3) for r in rows))
