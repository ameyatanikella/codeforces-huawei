from pathlib import Path
import csv,statistics as st
d=Path(__file__).parent
rows={};times=[]
for r in csv.DictReader(open(d/'nominal.csv')):
 rows.setdefault(r['case'],{})[r['arm']]=float(r['points'])
 if r['arm']=='known':times.append(float(r['seconds']))
a=[r['known']-r['base'] for r in rows.values() if len(r)==2]
print('N, raw delta, SE per 25, wins, ties, max wall',len(a),sum(a),25*st.stdev(a)/len(a)**.5,sum(x>0 for x in a),a.count(0),max(times))
