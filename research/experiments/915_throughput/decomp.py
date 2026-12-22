# free random subsets of the differing items: does a small part of the change already pay?
import sys
from corridor import *
from corridor3 import setup,write
W=50;TL='0.3';jobs=[];ref={};rg=random.Random(3)
for c in sys.argv[1].split(','):
    f,b,t,N,r,rd,w=setup(c);A,Z=rd(r[0][1]),rd(r[-1][1]);D=[i for i in range(N) if abs(A[i]-Z[i])>W];ref[c]=(r[0][0],r[-1][0],len(D))
    for m in (4,8,16,32,len(D)):
        for s in range(10):
            fr=set(rg.sample(D,min(m,len(D))));q=SC+f'{b}_dc{m}_{s}.in';write(t,N,A,W,fr,q);jobs.append((c,m,f,q,s))
with ThreadPoolExecutor(9) as ex: R=list(ex.map(lambda j:run(j[2],j[3],j[4]+700,TL)[0],jobs))
d={}
for j,y in zip(jobs,R): d.setdefault(j[:2],[]).append(y)
for c in ref:
    print(c,'worst %.3f best %.3f differing %d'%ref[c])
    for (cc,m),v in d.items():
        if cc==c: print(f'   free {m:3d}: improved {sum(y>ref[c][0]+1e-4 for y in v)}/10  gains',' '.join('%+.3f'%(y-ref[c][0]) for y in sorted(v,reverse=True)))
