from pathlib import Path
from collections import defaultdict
import csv,statistics as st
root=Path(__file__).parent
by=defaultdict(list)
for file in sorted(root.glob("*.csv")):
 rows=list(csv.DictReader(file.open()))
 if not rows or 'case' not in rows[0]:continue
 vals=defaultdict(dict)
 for r in rows:vals[r['arm'] if r['rep']!='3' else 'repeat'][int(r['case'])]=float(r['score'])
 if min(map(len,vals.values()))<25:continue
 for name,v in vals.items():
  if name=='spinnaker':continue
  by[name].extend(v[k]-vals['spinnaker'][k] for k in sorted(v))
with (root/'summary.csv').open('w') as f:
 w=csv.writer(f)
 w.writerow(['candidate','cases','delta25','standard_error25','wins','losses'])
 for name,v in sorted(by.items(),key=lambda kv:-st.mean(kv[1])):
  row=[name,len(v),round(25*st.mean(v),4),round(25*st.stdev(v)/len(v)**.5,4),sum(x>1e-8 for x in v),sum(x<-1e-8 for x in v)]
  print(*row);w.writerow(row)
