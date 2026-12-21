import os,sys,random
from pathlib import Path
dest=Path(sys.argv[1]); dest.mkdir(exist_ok=True)
for family in ('clusters','layers','competing','sparse','smooth'):
 for n in (36,86,160,310,500):
    rng=random.Random(sys.argv[2]+'-'+family+str(n))
    order=list(range(n)); rng.shuffle(order)
    group=[rng.randrange(9) for _ in order]; x=[rng.random() for _ in order]
    length=[rng.randint(20,600) for _ in order]; pin=[rng.randint(3,70) for _ in order]; pout=[rng.randint(1,45) for _ in order]
    q=[rng.uniform(5,65) for _ in order]; ctx=1000; cost=0; positions=[0]*n
    for i,u in enumerate(order):
        cost+=ctx*pin[u]+pout[u]*length[u]; ctx+=length[u]; positions[u]=i
    edges=set()
    for i in range(n*(4 if family=='layers' else 1)):
        a,b=sorted(rng.sample(range(n),2)); edges.add((order[a]+1,order[b]+1))
    windows=[]
    for k in positions:
        width=n//(10 if family=='layers' else 2)
        windows.append((max(0,k-rng.randint(0,width))+1,min(n-1,k+rng.randint(0,width))+1))
    risk=[];gain=[]
    for i in range(n):
        rs=[];gs=[]
        for j in range(n):
            g,r=rng.random(),rng.random()
            if family=='clusters': g=.7*(group[i]==group[j])+.3*g; r=.4*(group[i]!=group[j])+.6*r
            if family=='smooth': g=.85*(1-abs(x[i]-x[j]))+.15*g; r=.8*abs(x[i]-x[j])+.2*r
            if family=='competing': r=.75*g+.25*r
            if family=='sparse': g=g**8; r=r**.4
            gs.append(('%.3f'%(100*g)) if i!=j else '0'); rs.append(('%.3f'%r) if i!=j else '0')
        gain.append(' '.join(gs));risk.append(' '.join(rs))
    with (dest/(family+'_%03d.in'%n)).open('w') as f:
        print(n,1000,int(cost*(1.08 if family=='competing' else 1.22)),file=f)
        for a in order if False else range(n): print('%.3f'%q[a],length[a],pin[a],pout[a],file=f)
        for row in gain+risk: print(row,file=f)
        print(len(edges),file=f)
        for a,b in sorted(edges):print(a,b,file=f)
        for a,b in windows: print(a,b,file=f)
