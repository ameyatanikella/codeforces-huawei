import sys
for c in ['basic_s01_N497','tightwin_s00_N497','sparse_s02_N406','h000_N478','dense_s00_N450']:
    P=[[int(x)-1 for x in l.split()] for l in open('q1/'+c+'.pop') if l.strip()];n=len(P[0])
    for st in (0,1,2):
        L=[[int(x) for x in l.split()] for l in open(f'dq/{c}.{st}').read().split('\n')[:n]]
        r=[]
        for p in P:
            for a,b in zip(p,p[1:]):r.append(L[a].index(b)+1 if b in L[a] else 60)
        print(f'{c:20s} stage {st} mean rank {sum(min(x,60) for x in r)/len(r):5.2f} in top',*(f'{k}:{100*sum(x<=k for x in r)/len(r):.1f}%' for k in (1,2,3,5,8,12,13,24)))
