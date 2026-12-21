"""Check each alternating exchange and the marked cases in a small
exhaustive enumeration, then larger random cycles with both orientations."""
from itertools import permutations
from random import Random
rng=Random(818392)
def check(p,q):
 n=len(p);left=dict(zip(p,p[1:]+[n]));left[n]=p[0]
 inv={v:k for k,v in left.items()}
 target=dict(zip(q,q[1:]+[n]))
 target[n]=n*(n+1)//2-sum(target.values())
 assert target[n]==q[0]
 tags={};cycles=0
 for u in range(n+1):
  if u in tags or left[u]==target[u]:continue
  i=u;A=set();B=set()
  while i not in tags:
   tags[i]=cycles;A.add(left[i]);B.add(target[i]);i=inv[target[i]]
  assert i==u and A==B and len(A)>=2
  cycles+=1
 assert set(tags)==set(i for i in range(n+1) if target[i]!=left[i])
 return cycles
count=total=0
for n in range(2,8):
 for q in permutations(range(n)):
  total+=check(list(range(n)),list(q));count+=1
for n in [8,13,40,255,500]:
 for _ in range(160):
  p,q=[rng.sample(range(n),n)for _ in range(2)]
  a=check(p,q);b=check(p[::-1],q[::-1])
  assert a==b;total+=a+b;count+=2
print('checked paths',count,'balanced exchanges',total)
