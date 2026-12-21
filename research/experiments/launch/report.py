import csv,sys,statistics as st
from pathlib import Path
from collections import defaultdict
def summaries(tag):
 base=Path('bin/launch')/tag
 rows=defaultdict(dict)
 for x in csv.DictReader((base/'scores.csv').open()):
  rows[x['file']][x['arm']]=float(x['points'])
 for k in sorted(next(iter(rows.values()))):
  if k in ['v38','repeat','v36d']:continue
  data=[]
  for f,c in rows.items():
   log=(base/(k+'_'+f+'.log')).read_text().splitlines()
   entry=[a.split()for a in log if a.startswith('seed ')]
   if not entry:continue
   seed=entry[0]
   enter=[a.split()for a in log if a.startswith('track 0 ')]
   seedscore=float(seed[1]);launch=float(enter[0][2]) if enter else float(seed[3])
   t=float(seed[2])+(float(seed[4]) if len(seed)>4 else 0.)
   b=.5*(c['v38']+c['repeat'])
   data.append([seedscore,launch,t,c[k],b,c[k]-b])
  if not data:continue
  m=lambda i:st.mean(x[i] for x in data)
  factor=25 if len(data)>=25 else 1
  se=factor*st.stdev(x[5]for x in data)/len(data)**.5
  print(f'{tag:12} {k:10} {len(data):3d} {m(0):8.4f} {m(1):8.4f} {m(2)*1000:7.1f} {m(3)*factor:9.4f} {m(4)*factor:9.4f} {m(5)*factor:+.4f} {se:.4f}')
print('trial        arm          n     seed    start time_ms    output  baseline    diff    SE')
for tag in sys.argv[1:]:summaries(tag)
