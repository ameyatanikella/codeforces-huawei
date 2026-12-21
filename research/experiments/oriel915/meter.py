import collections,sys,statistics as st,math
from bench import B,D
from pathlib import Path
for g in ['flat','traits','s1217','harbor','mix','open','tight','dag']:
 xs=sorted((B/sys.argv[1]).glob(g+'*_profile.out.log'))
 if not xs: continue
 by=collections.defaultdict(list);raw=collections.defaultdict(list)
 for p in xs:
  phase={}
  for line in p.read_text().splitlines():
   if line.startswith('P '):
    v=list(map(int,line.split()[1:]))
    by[v[0]].append(v[1:])
   else:
    k,t,x=line.split();phase[k]=(float(t),float(x))
  for k,(t,x) in phase.items():raw[k].append((t,1000*(phase['final'][1]-x)))
 print(g,len(xs),' '.join('%s %.3fs %.3f'%(k,*map(st.mean,zip(*v)))for k,v in raw.items()))
 print('part stepsM   other mirror net misc bath four fan eval rescue chain check accept   chain k count/success%')
 for i,rows in sorted(by.items()):
  v=list(map(st.mean,zip(*rows)));z=v[2::3];s=sum(z)
  print(i,'%.2f'%(v[0]/1e6),*['%.1f'%(100*x/s) for x in z],'%.1f'%(v[1+3*9]*.001),'%.2f'%(100*v[3+3*9]/max(1,v[1+3*9])))
