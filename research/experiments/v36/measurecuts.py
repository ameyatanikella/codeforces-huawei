import csv,collections as co,statistics as st,sys,os
from pathlib import Path
root=Path(os.environ['D'])
label=sys.argv[1];d=co.defaultdict(list)
for r in csv.DictReader(open(label+'.csv')):
 a,k=r['arm'],r['file'];n=int(k.split('_N')[1])
 if n<200:continue
 p=root/label/(k+'_'+a+'.err')
 for l in p.read_text().splitlines():
  if not l.startswith('CUTS '):continue
  x=list(map(float,l.strip().split()[1:]));d[a,int(x[0])].append(x[1:])
for (a,j),v in sorted(d.items()):
 if not j:print(a,'decile n goal change move fresh deep pressure T accept')
 print(j,len(v),*[round(st.mean(q),4) for q in zip(*v)])
