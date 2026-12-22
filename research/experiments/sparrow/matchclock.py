"""Choose a wall budget for 7 workers by matching the proposal count
at identical input and code. Reject a drifting calibration. No scores
enter this estimate. The different input families get equal weight."""
import csv,statistics as st,sys,subprocess as sp,os
from pathlib import Path
d=Path(__file__).parent
def measured(tag):
 a=list(csv.DictReader((d/'cadetCF.csv').open()))
 r=list(csv.DictReader((d/(tag+'.csv')).open()))
 assert len(r)==24 and len(a)==3
 rows=[]
 for c in sorted(a,key=lambda x:x['family']):
  g=[t for t in r if t['family']==c['family'] and t['block']!='0']
  assert len(g)==7
  assert all(abs(float(x['initial'])-float(c['initial']))<.000005 for x in g)
  m=st.median(int(x['steps'])for x in g);v=int(c['steps'])
  ratio=m/v;tl=float(g[0]['tl'])
  rows.append(tl/ratio)
  print(tag,c['family'],m,v,round(100*ratio,1),'pct, est',round(tl/ratio,3),flush=True)
 return st.median(rows)
def choose(tag,tl=3.54):
 sp.check_call([sys.executable,d/'cadet_match.py',tag,str(tl)])
 t=measured(tag)
 return round(max(2.5,min(4.68,t)),2)
if __name__=='__main__':print(measured(sys.argv[1]))
