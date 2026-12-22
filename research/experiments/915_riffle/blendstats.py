from pathlib import Path
from collections import defaultdict
import statistics as st,csv
d=Path(__file__).parent
for a,keys in [('ports','porttest qualify credit decide'),('credits','credit bright checklast'),('sortedcost','fibres holdplots merges'),('stepover','lanes holdplots merges'),('bids','walks ranked extended followup'),('halo','ideals crosscheck lanes holdplots endcheck'),('remap','links recheck validation nominal longrun'),('shuttle','woven crosscheck fibres endcheck followup')]:
 x=defaultdict(list);win=tie=n=0
 for k in keys.split():
  r=defaultdict(dict)
  for row in csv.DictReader(open(d/(k+'.csv'))):r[row['case']][row['arm']]=float(row['points'])
  for case,b in r.items():
   q=b[a]-(b['crowd'] if 'crowd' in b else .5*(b['memo']+b['repeat']))
   win+=q>0;tie+=q==0;n+=1;x[case[:3]].append(q)
 v=sorted(st.mean(z) for z in x.values())
 print(a,n,win,tie,*[round(j,3) for j in (25*st.mean(v),5*st.stdev(v),25*st.mean(v[:-1]),25*st.mean(v[2:-2]))])
