import sys,csv,statistics as st,collections
from pathlib import Path
base=Path('bin/sparrow')/sys.argv[1]
sel=sys.argv[2] if len(sys.argv)>2 else 'trace'
data=collections.defaultdict(list)
for p in base.glob('*_'+sel+'.log'):
 if len(sys.argv)>3 and p.stem[1:3] not in sys.argv[3:]: continue
 vals=[list(map(float,r)) for r in csv.reader(open(p)) if len(r)==17]
 if not vals:continue
 final=vals[-1][6]
 n=int(p.stem[9:12])
 for v in vals[:-1]:
  i,it,ac,temp,raw,rep,best,viol,fee,pr,c,g,r,nov,over,coverage,adj=v
  data[int(i)].append((it*1e-6,ac*1e-3,temp,raw-final,rep-final,best-final,viol,fee,pr,nov,over/n,coverage/n,adj))
print('  %   Mit   Kacc    T     raw   repair  best   debt    pen   price  new    agree  cover adjust')
for t in sorted(data):print('%3d'% (t*5),*['%6.3f'%st.mean(v) for v in zip(*data[t])])
