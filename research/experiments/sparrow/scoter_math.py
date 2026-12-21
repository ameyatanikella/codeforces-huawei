"""The order is relabelled to the identity. Enumerate each possible
second archive and every pair of cuts implied by one of its joins.
Check the new joins, including the dummy endpoints, and the full bill."""
from itertools import permutations,pairwise
from random import Random
from collections import Counter
def check(n,orders):
 r=Random(189257*n)
 ids=tuple(range(n));o=[r.randrange(50001)for _ in ids];p=[r.randrange(1,10001)for _ in ids]
 def cost(order):
  score=length=0
  for a in order:score+=p[a]*length;length+=o[a]
  return score
 base=cost(ids);po=[sum(o[:i])for i in range(n+1)];pp=[sum(p[:i])for i in range(n+1)]
 hist=Counter()
 for perm in orders:
  edges=set(pairwise((-1,)+perm+(-1,)))
  child=dict(edges);parent={v:u for u,v in edges}
  for u,v in pairwise(perm):
   i=u+1;j=v
   if i==j:continue
   x=ids[i]if i<n else -1;y=ids[j-1]if j else -1
   for side in (0,1):
    if side:
     if y<0:continue
     k=child[y]if child[y]>=0 else n
     target=(y,child[y])
    else:
     if x<0:continue
     k=parent[x]+1
     target=(parent[x],x)
    if not ((k<i or k>j)if i<j else j<k<i):continue
    a,b,c=sorted((i,j,k));assert a<b<c
    q=ids[:a]+ids[b:c]+ids[a:b]+ids[c:]
    arc=set(pairwise((-1,)+q+(-1,)))
    assert (u,v)in arc and target in arc and target in edges and (u,v)!=target
    delta=(po[k]-po[i])*(pp[j]-pp[i])-(pp[k]-pp[i])*(po[j]-po[i])
    assert base+delta==cost(q)
    hist[side,i<j,k in(0,n)]+=1
 return hist
if __name__=='__main__':
 h=sum((check(n,permutations(range(n)))for n in range(2,8)),Counter())
 print('checked',sum(h.values()),'new rotations,',sum(v for k,v in h.items()if k[2]),'at endpoints')
 assert len(h)==6 and min(h.values())>100
