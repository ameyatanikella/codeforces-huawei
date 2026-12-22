import sys,math,glob
sys.argv,av=['x'],sys.argv[1:]
exec(open('anatomy.py').read().split('for fam in')[0])
S='/private/tmp/claude-501/s/648241982013/scratchpad/'
tag,f,*arms=av
n,L0,B,Q,O,I,U,G,R,E,W=load(f);qs=sum(Q)
import os
b=os.path.basename(f)[:-3]
def ev(p):
    c=L0;cost=0
    for a in p:cost+=I[a]*c+U[a]*O[a];c+=O[a]
    return math.log(qs+sum(G[a][b] for a,b in zip(p,p[1:]))),-cost/B,-.002*sum(R[a][b] for a,b in zip(p,p[1:]))
P={a:[int(v)-1 for v in open(f'{S}{tag}_{b}_{a}.out').read().split()] for a in arms}
V={a:ev(p) for a,p in P.items()};L={a:set(zip(p,p[1:])) for a,p in P.items()}
best=max(V,key=lambda a:sum(V[a]))
for a in arms:print(b[:3],a,'dF %+.5f'%(sum(V[a])-sum(V[best])),'link %+.4f cost %+.4f risk %+.4f'%tuple(x-y for x,y in zip(V[a],V[best])),'shared links:',' '.join('%d'%len(L[a]&L[c]) for c in arms))
