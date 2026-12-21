from pathlib import Path
import random
r=random.Random(84441)
d=Path('../research_v20')
L=[]
for g in ['tf','dr','hard']:
 ps=sorted((d/'improvement_holdout_inputs'/g).glob('*.in'));r.shuffle(ps);L+=ps[:8]
for p in sorted((d/'bench_shadow').glob('*.in')):
 f=p.open();n=int(f.readline().split()[0])
 for _ in range(3*n):next(f)
 if int(next(f)) and n>=250:L.append(p)
r.shuffle(L);print(' '.join(map(str,L)))
