import collections,statistics as st,sys
from pathlib import Path
d=Path('bin/quarry')/sys.argv[1]
records=[]
for p in d.glob("same*.log"):
 r={}
 for s in p.read_text().splitlines():
  if s.startswith('same '):
   _,k,*v=s.split();r[int(k)]=list(map(float,v))
 if len(r)==9:records.append(r)
print('same walk',len(records),'N>=50')
if len(records)<2:quit()
for k,name in enumerate(['original','stride','cheap','novel','mix','last','later','cost','valid'],-1):
 a=[x[k][1]-x[-1][1] for x in records]
 means=[st.mean(v) for v in zip(*(r[k] for r in records))]
 print('%-10s %5d %+6.4f %+7.4f (%.4f) pick %.4f solve %.4f end %.3f'%(name,means[0],sum(r[k][1] for r in records),sum(a),st.stdev(a)*len(a)**.5,*means[2:]))
