import sys,random
from pathlib import Path
tag=int(sys.argv[1]);r=random.Random(267983+tag)
def pick(k,pattern):
 a=sorted(Path('/tmp/ic25').glob(pattern));r.shuffle(a);return a[:k]
L=[]
for f in ['block','ind','risk','mix','tight']:L+=pick(3,'world25/'+f+'/*.in')
for f in ['budget','gain','hazard','roles']:L+=pick(1,'axes25255/'+f+'/*.in')
L+=pick(16,'proxy*/*.in');r.shuffle(L);assert len(L)==35
print(' '.join(map(str,L)))
