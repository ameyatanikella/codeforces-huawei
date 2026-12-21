import sys,numpy as np
import os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from routes import load,max_matching
C='bin/cf_local/cases/s1217a/'
best={l.split('\t')[0]:l.rstrip('\n').split('\t')[4] for l in open(sys.argv[1])}
print('| case | elite used | feasible-elite matching UB | unused feasible, both endpoints free | mean Smith-rank gap: used vs free-unused |')
print('|---|---|---|---|---|')
for p in ['p03','p06','p10','p12','p13','p14','p23','p25','p18','p05']:
  for s in ['s00','s01']:
    c=[k for k in best if k.startswith(f'{p}_{s}')][0]
    I=load(C+c+'.in'); n=I['n']; G,R=I['G'],I['R']; W=I['W']
    el=(G>=90)&(R<=0.02); np.fill_diagonal(el,False)
    lo,hi=W[:,0],W[:,1]; ok=(lo[:,None]+1<=hi[None,:])&(lo[None,:]-1<=hi[:,None])
    for a,b in I['E']: ok[b,a]=False
    fe=el&ok
    o=[int(x)-1 for x in open(best[c]).read().split()]
    usedset={(a,b) for a,b in zip(o,o[1:]) if el[a,b]}
    ub=max_matching([list(np.nonzero(fe[u])[0]) for u in range(n)],n)
    outu={a for a,b in usedset}; inu={b for a,b in usedset}
    free=[(a,b) for a,b in zip(*np.nonzero(fe)) if (a,b) not in usedset and a not in outu and b not in inu]
    rk=np.empty(n); rk[sorted(range(n),key=lambda a:I['O'][a]/I['pin'][a])]=np.arange(n)
    gu=np.mean([abs(rk[a]-rk[b]) for a,b in usedset]) if usedset else 0
    gn=np.mean([abs(rk[a]-rk[b]) for a,b in free] or [0])
    print(f'| {c[:7]} | {len(usedset)} | {ub} | {len(free)} | {gu:.0f} vs {gn:.0f} |')
