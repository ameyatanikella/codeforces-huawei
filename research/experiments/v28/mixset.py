import sys,random
from pathlib import Path
tag=int(sys.argv[1]);r=random.Random(4732+tag)
def pick(k,pattern):
 a=sorted(Path('/tmp/ic26').glob(pattern));r.shuffle(a);return a[:k]
L=[]
for f in ['block','ind','risk','mix','tight']:L+=pick(4,'world26/'+f+'/*.in')
for f in ['budget','gain','hazard','roles','ties']:L+=pick(2,'axes26266/'+f+'/*.in')
for i in range(1,26):L+=pick(1,'proxy[0-3]/*_%02d_*.in'%i)
r.shuffle(L);assert len(L)==55
print(' '.join(map(str,L)))
