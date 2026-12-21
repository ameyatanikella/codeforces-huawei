from pathlib import Path
import os,statistics as st,sys,collections as co
d=co.defaultdict(list)
for name in sys.argv[1:]:
 for p in sorted((Path(os.environ['D'])/name).glob('*_pulse*.err')):
  k,a=p.name[:-4].split('_N')[1].split('_',1)
  if int(k)<200:continue
  for t in p.read_text().splitlines():
   if t.startswith('PULSE '):d[a].append(list(map(float,t.split()[1:])))
for a,v in sorted(d.items()):
 print(a,len(v),'jumps seen acc placed gain links steps',*[round(st.mean(y),6 if i==4 else 1)for i,y in enumerate(zip(*v))])
