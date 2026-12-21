import sys,random
from pathlib import Path
tag=int(sys.argv[1]);r=random.Random(33929+tag)
def pick(k,pattern):
 a=sorted(Path('/tmp/ic24').glob(pattern));r.shuffle(a);return a[:k]
L=[]
for f in ['block','ind','risk','mix','tight']:L+=pick(3,'world'+str([24,31,32][tag%3])+'/'+f+'/*.in')
for f in ['budget','gain','hazard','roles']:L+=pick(1,'axes24244/'+f+'/*.in')
L+=pick(16,'proxy*/*.in');r.shuffle(L);assert len(L)==35
print(' '.join(map(str,L)))
