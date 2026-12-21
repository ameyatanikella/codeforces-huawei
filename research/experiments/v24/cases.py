import sys,random
from pathlib import Path
tag=int(sys.argv[1])
r=random.Random(823+tag);L=[]
def take(k,p):
 t=sorted(Path('/tmp/ic23').glob(p));r.shuffle(t);L.extend(t[:k])
for f in ['ind','risk','mix','block','tight']:take(3,'world1/'+f+'/*.in')
for f in ['budget','gain','roles','hazard']:take(2,'axes11958/'+f+'/*.in')
t=[x for x in Path('/tmp/ic23/proxy0').glob('*.in') if int(x.stem.split('N')[-1])>=310];r.shuffle(t)
L.extend(t[:12]);r.shuffle(L);assert len(L)==35
print(' '.join(map(str,L)))
