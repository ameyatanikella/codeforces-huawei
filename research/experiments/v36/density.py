import csv,os,sys,collections as co,statistics as st,subprocess
from pathlib import Path
D=Path(os.environ['D']);label=sys.argv[1]
f=co.defaultdict(list)
with open(label+'.density','w')as out:
 h=csv.writer(out);h.writerow('arm file decile count motion fresh revisit old match fork same chosen birth'.split())
 for x in csv.DictReader(open(label+'.csv')):
  k=x['file'];a=x['arm']
  q=D/label/(k+'_'+a+'.bin')
  if not q.exists():continue
  n=int(k.split('_N')[1])
  if n<200:continue
  r=subprocess.check_output([D/'density',str(n),q,q.with_suffix('.ideal')],text=True)
  for t,row in enumerate(r.splitlines()):
   vals=list(map(int,row.split()))
   h.writerow([a,k,t]+vals)
   f[a,t].append([v/max(vals[0],1)for v in vals[1:-2]]+[u/n for u in vals[-2:]])
for (a,t),v in sorted(f.items()):
 if not t:print(a,'count motion fresh revisit old match fork same chosen birth')
 print(t,len(v),*[round(st.mean(z),4)for z in zip(*v)])
