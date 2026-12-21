import sys,numpy as np
from inst import *
I=load(sys.argv[1]); o=route(sys.argv[2]); n=I['n']
ev=evaluate(I,o); print({k:round(float(v),5) for k,v in ev.items()})
T=I['Q'].sum()+ev['G']
w=I['S']/T-0.002*I['R']; np.fill_diagonal(w,-1e9)
oa=np.array(o); lw=w[oa[:-1],oa[1:]]
print('link w: sum %.4f mean %.6f; best-out per agent sum(top N-1) %.4f'%(lw.sum(),lw.mean(),np.sort(w.max(1))[1:].sum()))
# rank of each chosen successor among that agent's outgoing w
rk=[(w[a]>w[a,b]).sum() for a,b in zip(o[:-1],o[1:])]
v=[np.mean([r<k for r in rk]) for k in (1,5,20)]+[np.mean([r>=50 for r in rk])]
print("succ rank pct: top1 %.2f top5 %.2f top20 %.2f >50 %.2f"%tuple(v))
rho=(I['O']+0.0)/I['PIN']; srank=np.argsort(np.argsort(rho))
pos=np.empty(n,int); pos[oa]=np.arange(n)
d=pos-srank; print('displacement from Smith rank: mean|d| %.1f p90 %.1f corr %.3f'%(np.abs(d).mean(),np.percentile(np.abs(d),90),np.corrcoef(pos,srank)[0,1]))
# cost of Smith order (ignoring constraints) vs route
sm=list(np.argsort(rho)); es=evaluate(I,sm); print('smith order cB %.4f route cB %.4f'%(es['cB'],ev['cB']))
# window widths
wid=np.array([b-a for a,b in I['W']]); print('window width mean %.1f min %d ; prec edges %d'%(wid.mean(),wid.min(),len(I['E'])))
