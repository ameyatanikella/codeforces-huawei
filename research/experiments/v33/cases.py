import random,sys
from pathlib import Path
key=int(sys.argv[1])
b=Path('/tmp/ic27')
r=random.Random(33992128+key)
L=[]
def subset(mask,n):
 a=sorted(b.glob(mask));r.shuffle(a);assert len(a)>=n
 return a[:n]
for i in range(1,26):L+=subset('proxy[0-3]/*_%02d_*.in'%i,1)
for t in ['block','ind','risk','mix','tight']:L+=subset('world27/'+t+'/*.in',2)
r.shuffle(L);print(' '.join(map(str,L)))
