import csv,math,statistics as st,sys
from pathlib import Path
from collections import defaultdict
A=defaultdict(list)
d=Path(__file__).parent
for tag in sys.argv[1:]:
 for r in csv.DictReader((d/(tag+'.csv')).open()):
  if 'splice' not in r['name']:continue
  f=Path('bin/sparrow')/tag/(r['case']+'_'+r['name']+'.log')
  if not f.exists():continue
  t=f.read_text().splitlines()[-1]
  if len(t.split())!=11:continue
  value,delta,el,runs,v,seg,giant,test,good,win,extra=map(float,t.split())
  gain=float(r['points'])*(1.-math.exp(-delta))
  if not runs:continue
  A[r['name']].append((gain*25,el*1000,runs,v/runs,seg/runs,giant/v,test,good,win))
print('arm      n W avg/25 +- SE time_ms pairs nodes groups giant evals good wins')
for k,a in A.items():
 g=[v[0]for v in a]
 print(k,len(a),sum(x>1.e-6 for x in g),round(st.mean(g),4),round(st.stdev(g)/len(g)**.5,4)if len(g)>1 else 0,*[round(st.mean(x),2)for x in list(zip(*a))[1:]])
