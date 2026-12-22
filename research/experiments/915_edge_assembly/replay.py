"""Compare feasible alternating-cycle children against their saved parents."""
import csv
import itertools
import math
import sys
from pathlib import Path

folder = Path('research/experiments/915_edge_assembly')
routes = Path(sys.argv[1])
inputs = Path(sys.argv[2])
prefix = sys.argv[3] if len(sys.argv)>3 else ''
stats = [0, 0, 0, 0]
ncase = 0
delta = 0

for input_file in sorted(inputs.glob('*s01*.in')):
    candidates = [p for p in routes.glob(prefix+input_file.stem+'_*.out') if p.is_file()]
    if len(candidates) < 2:
        continue
    tokens = iter(input_file.read_text().split())
    n, ctx, budget = (int(next(tokens)) for _ in range(3))
    agents = [tuple(float(next(tokens)) for _ in range(4)) for _ in range(n)]
    gains = [float(next(tokens)) for _ in range(n*n)]
    risks = [float(next(tokens)) for _ in range(n*n)]
    arcs = [(int(next(tokens))-1,int(next(tokens))-1) for _ in range(int(next(tokens)))]
    windows = [(int(next(tokens))-1,int(next(tokens))-1) for _ in range(n)]
    qsum = sum(a[0] for a in agents)
    upper = qsum+100*(n-1)
    orders = {tuple(int(v)-1 for v in p.read_text().split()) for p in candidates}
    assert all(len(p)==n for p in orders)

    def score(permutation):
        position=[0]*n
        c=ctx
        cost=gain=risk=0
        last=-1
        for k,v in enumerate(permutation):
            lo,hi=windows[v]
            if k<lo or k>hi:return None
            position[v]=k
            _,o,price,out_price=agents[v]
            cost+=c*price+o*out_price
            c+=o
            if last>=0:
                gain+=gains[last*n+v]
                risk+=risks[last*n+v]
            last=v
        if cost>budget or any(position[a]>=position[b] for a,b in arcs):
            return None
        return 100*(qsum+gain)/upper*math.exp(-cost/budget-.002*risk)

    def successor(order):
        result=[0]*(n+1)
        for a,b in zip((n,*order),(*order,n)):
            result[a]=b
        return result

    pairs=sorted((p,s) for p in orders if (s:=score(p)) is not None)
    base=best=max(s for p,s in pairs)
    best_path=None
    for (p,ps),(q,qs) in itertools.combinations(pairs,2):
        a,b=successor(p),successor(q)
        inv=[0]*(n+1)
        for i,v in enumerate(a):inv[v]=i
        unchecked={i for i in range(n+1) if a[i]!=b[i]}
        cycles=[]
        while unchecked:
            first=min(unchecked)
            j=first
            cycle=[]
            while j in unchecked:
                cycle.append(j)
                unchecked.remove(j)
                j=inv[b[j]]
            assert j==first
            cycles.append(cycle)
        if len(cycles)>11:
            masks=set((1<<i) for i in range(len(cycles)))
            masks|={((1<<len(cycles))-1)^i for i in masks}
        else:
            masks=range(1,(1<<len(cycles))-1)
        stats[0]+=1
        for m in masks:
            s=a[:]
            for i,c in enumerate(cycles):
                if m>>i&1:
                    for v in c:s[v]=b[v]
            path=[]
            v=s[n]
            while v!=n and len(path)<n:
                path.append(v)
                v=s[v]
            stats[1]+=1
            if len(path)!=n or v!=n:
                continue
            stats[2]+=1
            pts=score(path)
            if pts is not None:
                stats[3]+=1
                if pts>best:best,best_path=pts,path
    ncase+=1
    delta+=best-base
    if best_path is not None:
        (folder/(input_file.stem+'.out')).write_text(' '.join(str(i+1) for i in best_path)+'\n')
    print(input_file.stem,len(pairs),round(best-base,8),flush=True)
print('cases',ncase,'gain',delta,'pairs,children,connected,legal',stats)
