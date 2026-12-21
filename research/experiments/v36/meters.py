import sys,os,csv,collections as co,statistics as st
from pathlib import Path
name,tag=sys.argv[1:3];root=Path(os.environ['D']);counts=co.defaultdict(list)
for r in csv.DictReader(open(name+'.csv')):
 if '_N' in r['file'] and int(r['file'].split('_N')[1])<180:continue
 p=root/name/(r['file']+'_'+r['arm']+'.err')
 for s in p.read_text().splitlines():
  if s.startswith(tag+' '):counts[r['arm']].append([float(w)for w in s.split()[1:]])
for a,v in counts.items():print(a,len(v),*[round(st.mean(u),6)for u in zip(*v)])
