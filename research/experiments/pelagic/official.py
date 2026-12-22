import csv,decimal
from pathlib import Path
d=Path(__file__).parent
out=[]
for f in d.glob('40*.csv'):
 rows=list(csv.DictReader(f.open()))
 assert len(rows)==25
 v=rows[0]['version'].removesuffix('_g23')
 s=Path('versions/compact')/(v+'.cpp')
 raw=s.read_bytes()
 score=sum(round(decimal.Decimal(r['points']),3) for r in rows)
 ref=sum(round(decimal.Decimal(r['spinnaker_points']),3) for r in rows)
 out.append([v,score,score-ref,sum(float(r['delta'])>0 for r in rows),max(int(r['time_ms']) for r in rows),max(int(r['mem_mb'])for r in rows),len(raw)+raw.count(b'\n'),s,'research/sources/former_names/solver_'+v+'.cpp','https://codeforces.com/contest/2291/submission/'+f.stem])
with (d/'official.csv').open('w') as file:
 w=csv.writer(file)
 w.writerow(['version','official_score','change_vs_spinnaker','wins','time_ms','memory_mb','bytes_crlf','compact_source','readable_source','submission'])
 w.writerows(sorted(out,key=lambda r:-r[1]))
