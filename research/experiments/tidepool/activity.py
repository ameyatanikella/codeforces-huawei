import sys,csv,statistics as st
from pathlib import Path
d=Path(__file__).parent
for t in sys.argv[1:]:
 stats=[]
 for v in csv.DictReader((d/(t+'.csv')).open()):
  p=Path('bin/stride')/t/('_'.join(v[q]for q in ('case','seed','arm'))+'.log')
  if v['arm']!='proof':continue
  tries,hits,rec=map(int,p.read_text().split())
  assert 0<=rec<=hits<=tries and 0<=int(v['cost'])<=int(v['budget'])
  stats.append([v['case'],v['seed'],tries,hits,rec])
 assert len(stats)==200
 with (d/(t+'_activity.csv')).open('w',newline='')as f:
  w=csv.writer(f);w.writerow('case seed attempts accepted records'.split());w.writerows(stats)
 print(t,len(stats),'runs, attempts, accepted, records',*[sum(c)for c in list(zip(*stats))[2:]],'cases with a record',sum(bool(r[-1])for r in stats))
