import csv,statistics as st,sys,random
from pathlib import Path
d=Path(__file__).parent
arms=sys.argv[1].split(',')
for arm in arms:
 rows={}
 for name in sys.argv[2:]:
  for r in csv.DictReader(open(d/(name+'.csv'))):
   rows.setdefault((name,r['case']),{})[r['arm']]=float(r['points'])
 by={}
 for (key,case),r in rows.items():
  if arm not in r:continue
  v=r[arm]-.5*(r['memo']+r['repeat'])
  by.setdefault(case[:3],[]).append(v)
 if not by:continue
 vals=list(map(st.mean,by.values()))
 rng=random.Random(21182)
 intervals=sorted(25*sum(rng.choices(vals,k=len(vals)))/len(vals) for _ in range(5000))
 print(arm,len(vals),round(sum(vals)*25/len(vals),3),round(intervals[125],3),round(intervals[4874],3),round((sum(vals)-max(vals))*25/(len(vals)-1),3))
