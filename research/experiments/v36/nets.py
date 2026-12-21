import csv,statistics as st,sys,os
from pathlib import Path
p=Path(os.environ['D'])/sys.argv[1]
for name in ['trellis:ROWS=1680:BEG=.28','trellis','trellis:ROWS=680:BEG=.68']:
 d=[]
 for x in sorted(p.glob('*_'+name+'.err')):
  for t in x.read_text().splitlines():
   if t.startswith('NET '):
    n,c,l,s,skip,a,b,dt=map(float,t.split()[1:]);d.append([n,c,l,s,skip,a,b,b-a,dt])
 if not d:continue
 print(name,len(d),'rows cells links attempts lost gain avg, max sec',*[round(st.mean(q),2) for q in list(zip(*d))[:5]],round(sum(x[-2]for x in d)/4,5),*[round(f(x[-1]for x in d),5)for f in (st.mean,max)],sum(x[-2]>.00001 for x in d))
