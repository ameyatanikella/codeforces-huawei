import sys,math,numpy as np
import os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from routes import load,cost
from scipy.optimize import linear_sum_assignment
C='bin/cf_local/cases/s1217a/'
rows=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])]
pat=sys.argv[2] if len(sys.argv)>2 else '_s00_'
print('| case | best pts | link headroom (AP − route) | cost headroom (c/B − Smith c/B) | decoupled UB pts | windows-only-AP headroom |')
print('|---|---|---|---|---|---|')
for c,pts,_,_,path in rows:
    if pat not in c: continue
    I=load(C+c+'.in'); n=I['n']; o=[int(x)-1 for x in open(path).read().split()]
    G,R=I['G'],I['R']; g=sum(G[a,b] for a,b in zip(o,o[1:])); qs=I['q'].sum()
    lam=1/(qs+g); V=lam*G-0.002*R
    vr=sum(V[a,b] for a,b in zip(o,o[1:]))
    M=np.zeros((n+1,n+1)); M[:n,:n]=V; np.fill_diagonal(M,-1e6)
    r,cc=linear_sum_assignment(M,maximize=True); ap=M[r,cc].sum()
    # window-aware AP: forbid links (a,b) that can never be adjacent given windows
    W=I['W']; lo=W[:,0]; hi=W[:,1]
    ok=(lo[:,None]+1<=hi[None,:])&(lo[None,:]-1<=hi[:,None])
    for a,b in I['E']: ok[b,a]=False
    M2=M.copy(); M2[:n,:n][~ok]=-1e6; np.fill_diagonal(M2,-1e6)
    r2,c2=linear_sum_assignment(M2,maximize=True); ap2=M2[r2,c2].sum()
    cb=cost(I,o)/I['B']; sm=sorted(range(n),key=lambda a:I['O'][a]/I['pin'][a]); cs=cost(I,sm)/I['B']
    hl=ap-vr; hc=cb-cs
    print(f'| {c[:7]} | {float(pts):.3f} | {hl:.4f} | {hc:.4f} | {float(pts)*math.exp(hl+hc):.2f} | {ap2-vr:.4f} |')
