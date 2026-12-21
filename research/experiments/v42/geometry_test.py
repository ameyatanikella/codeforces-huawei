"""Enumerate all backward requests through 26 agents, including cuts at either end."""
from random import Random
r=Random(42031)
moves=checks=wrap=0
for n in range(2,27):
    path=list(range(n))
    for i in range(2,n+1):
        for j in range(i-1):
            u,v=path[i-1],path[j]
            for k in range(j+1,i):
                result=path[:j]+path[k:i]+path[j:k]+path[i:]
                assert result.index(v)==i+j-k and result.index(u)+1==result.index(v)
                moves+=1
            for rep in range(12):
                a,b=sorted([r.randrange(n),r.randrange(n)])
                c,d=sorted([r.randrange(n),r.randrange(n)])
                mn=max(j+1,i+j-8-min(d,b+1))
                mx=min(i-1,i+j+8-max(c,a+1))
                legal=[]
                for k in range(j+1,i):
                    result=path[:j]+path[k:i]+path[j:k]+path[i:]
                    if a-8<=result.index(u)<=b+8 and c-8<=result.index(v)<=d+8:
                        legal.append(k)
                assert legal==list(range(mn,mx+1))
                checks+=1
                if not legal:continue
                for side in [True,False]:
                    start=r.choice(legal)
                    q=[]
                    for t in range(4):
                        k=start+(t if side else -t)
                        if k>mx or k<mn:
                            if t>mx-mn:break
                            k+=mn-mx-1 if side else mx-mn+1
                        q.append(k)
                    assert len(set(q))==len(q)==min(4,len(legal)) and set(q)<=set(legal)
                    wrap+=1
print('backward rotations',moves,'window intersections',checks,'wrap sequences',wrap)
