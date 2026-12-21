"""Disentangle external deadline failures and legal scorer outputs, always count timeouts as zero."""
import csv,collections as co,statistics as st,math,sys,os,subprocess
from pathlib import Path
D=Path(os.environ["D"])
for f in sys.argv[1:]:
 sets=co.defaultdict(list)
 for r in csv.DictReader(open(f+'.csv')):
  sets[r["arm"]].append(r)
 print(f,'N | failures | counted score/25 | max wall | CPU | RSS | median next wall-CPU | max next wall-CPU')
 for name,rows in sorted(sets.items()):
  bad=sum(int(r['valid'])==0 for r in rows)
  mean=st.mean(float(r['points']) for r in rows)
  dt=[float(r['time'])-float(r['cpu'])for r in rows[1:]]
  print(name,len(rows),bad,round(25*mean,5),*[round(max(float(r[k])for r in rows),4)for k in ['time','cpu','rss']],round(st.median(dt),5),round(max(dt),5))
  for r in rows:
   if r['valid']=='1':continue
   k=r['file']
   path=(Path('../research_v20/bench_shadow_holdout')if k.startswith('shh')else D/k.split('_')[0])/(k+'.in')
   out=D/f/(k+'_'+name+'.out')
   v=subprocess.run([D/'score',path,out],text=True,capture_output=True)
   print(' count as zero',k,'wall',r['time'],'cpu',r['cpu'],'scorer code',v.returncode,'legal',v.stdout.startswith('valid: yes'))
