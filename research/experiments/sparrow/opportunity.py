"""Where does the current gate leave immediate gains uncollected?"""
from pathlib import Path
import struct,sys,collections
agg=collections.defaultdict(lambda:[0.]*9)
for side in 'CL':
 for f in Path('bin/sparrow/quill'+side).glob('*_quill.samples'):
  for k,w,l,m,t,x,d,r,n,p,bias,frac in struct.iter_unpack('=12f184x',f.read_bytes()):
   if m:continue
   q=agg[int(frac*4),int(k)]
   u=[1,w,l,max(.05,min(25,t))+.11,x,d>0,max(0.,min(.45,d)),n,(p>0 and l>0)]
   for j,z in enumerate(u):q[j]+=z
print('quarter picked n win legal work levels better reward changes records')
for (quarter,picked),row in sorted(agg.items()):
 print(quarter,picked,*[round(v,1)for v in row])
