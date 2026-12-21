import csv,statistics as st,os,sys,collections as co
from pathlib import Path
for g in sys.argv[1:]:
 d=co.defaultdict(list)
 for r in csv.DictReader(open(g+'.csv')):
  if int(r['file'].split('_N')[1])<300:continue
  p=Path(os.environ['D'],g,r['file']+'_'+r['arm']+'.err')
  for line in p.read_text().splitlines():
   if line.startswith('TRAIL'):
    a,b,c,e,f,h,j=map(float,line.split()[1:])
    d[r['arm']].append([a,b,c,e,f,h,j,c/max(1,a),f/max(1,e)])
 for arm,v in d.items():
  print(arm,'trials probes steps moved #records adj explored acceptedLen',*[round(st.mean(z),3)for z in zip(*v)])
