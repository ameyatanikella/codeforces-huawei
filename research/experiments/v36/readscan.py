import csv,glob,os,sys,collections as co,statistics as st
from pathlib import Path
root=Path(os.environ['D'])
for name in sys.argv[1:]:
 d=co.defaultdict(dict)
 for r in csv.DictReader(open(name+'.csv')):
  p=root/name/(r['file']+'_'+r['arm']+'.err')
  for l in p.read_text().splitlines():
   if l.startswith('SCAN '):d[r['arm']][r['file']]=list(map(float,l.split()[1:]))
 for arm,rows in sorted(d.items()):
  v=list(rows.values())
  print(arm,len(v),'calls visits M records net wins dense large',round(st.mean(z[0] for z in v)),round(st.mean(z[1] for z in v)/1e6,2),sum(int(z[2])for z in v),round(25*st.mean(z[4]-z[3]for z in v),4),sum(z[4]>z[3]for z in v),*[round(25*sum(z[4]-z[3]for k,z in rows.items()if int(k.split('_')[1])in a)/len(v),3)for a in [{5,12,13,16,18,24,25},{3,6,10,13,23}]])
