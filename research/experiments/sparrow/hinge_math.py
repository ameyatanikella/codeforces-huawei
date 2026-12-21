"""Checks the compressed interval traversal separately from C++.
Enumerate every matching through six cuts, validate by edge walking.
End cuts use dummy endpoints. Include noncontiguous cuts and shuffled
internal labels. Compare the prefix formula to the exact pair sum."""
from itertools import permutations
from random import Random
import math
def test():
 r=Random(3056181)
 count=hits=endpoint=0
 for n in range(2,7):
  for first in [0,2]:
   for ends in [False,True]:
    seq=[first]
    for i in range(n-1):seq.append(seq[-1]+1+r.randrange(3))
    N=seq[-1]+(0 if ends else 2)
    c=seq.copy();r.shuffle(c)
    a=[r.randrange(100)for i in range(N)]
    b=[r.randrange(100)for i in range(N)]
    def cost(order):
     bill=acc=0
     for j in order:bill+=acc*b[j];acc+=a[j]
     return bill
    P=[0];Q=[0]
    for i in range(N):P.append(P[-1]+a[i]);Q.append(Q[-1]+b[i])
    before=cost(range(N))
    hit=0
    lookup={c[i]:i for i in range(n)}
    nxt=[lookup.get(seq[seq.index(k)+1]) if k!=seq[-1]else None for k in c]
    for to in permutations(range(n)):
     count+=1
     dest={c[i]-1:c[j]for i,j in enumerate(to)}
     full=[];q=-1
     for i in range(N+1):
      q=dest.get(q,q+1)
      if q==N:break
      full.append(q)
     order=list(range(first));p=first;f=lookup[first];out=P[first];bill=0
     for i in range(n-1):
      j=to[f];f=nxt[j]
      if f is None:break
      lo=c[j];hi=c[f]
      order.extend(range(lo,hi));bill+=(out-P[lo])*(Q[hi]-Q[lo])
      out+=P[hi]-P[lo];p+=hi-lo
     ok=f is not None and nxt[to[f]]is None
     assert ok==(len(full)==N)
     if ok:
      order.extend(range(seq[-1],N))
      assert full==order and sorted(full)==list(range(N)) and p==seq[-1]
      assert cost(order)-before==bill
      hit+=1
      if first==0 or ends:endpoint+=1
    assert hit==math.factorial(n-1)
    hits+=hit
 print('matchings',count,'connected',hits,'touching end',endpoint)
if __name__=='__main__':test()
