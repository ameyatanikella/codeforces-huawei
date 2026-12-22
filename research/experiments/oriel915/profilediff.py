"""Spread across independent runs on the same official tests. These results
are for assessing transfer and noise only, never for routing in a solver."""
from bench import *
def compared(tags):
 panel=collections.defaultdict(list);start=False
 for x in csv.DictReader(open('research/results/official_results.csv')):
  if x['version']=='dunlin_g23':start=True
  if start:panel[x['version']].append(float(x['points']))
 by=[r for name,r in panel.items() if len(r)==25 and not name.startswith('oriel') and 913<sum(r)<915]
 print(len(by),'prior runs',st.mean(map(sum,by)),st.stdev(map(sum,by)))
 base=[st.mean(v)for v in zip(*by)]
 sd=[st.stdev(v)for v in zip(*by)]
 select=sorted(range(25),key=lambda k:sd[k])
 for tag in tags:
  if tag not in panel:continue
  v=panel[tag];diff=[a-b for a,b in zip(v,base)]
  print(tag,'total',round(sum(v),5),'vs mean',round(sum(diff),4),'W/L',sum(x>0.0001 for x in diff),sum(x<-.0001 for x in diff),'difference by volatility quintile',*[round(sum(diff[k] for k in select[i:i+5]),4)for i in range(0,25,5)])
if __name__=='__main__':compared(sys.argv[1:])
