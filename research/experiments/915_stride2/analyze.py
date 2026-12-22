import statistics as st,sys,csv
from pathlib import Path
d=Path(__file__).parent
for name in sys.argv[1:]:
 rows={}
 for r in csv.DictReader(open(d/(name+'.csv'))):rows.setdefault(r['case'],{})[r['arm']]=list(map(float,list(r.values())[2:]))
 if not rows: continue
 print(name,len(rows))
 for arm in sorted(next(iter(rows.values()))):
  a=[r[arm][0]-st.mean([r['memo'][0],r.get('repeat',r['memo'])[0]]) for r in rows.values()]
  ratios=[st.median([r[arm][k]/max(1,st.mean([r['memo'][k],r.get('repeat',r['memo'])[k]])) for r in rows.values()]) for k in [1,2]]
  print(arm,*[round(x,4) for x in (25*st.mean(a),25*st.stdev(a)/len(a)**.5,*ratios)],sum(x>0 for x in a))
