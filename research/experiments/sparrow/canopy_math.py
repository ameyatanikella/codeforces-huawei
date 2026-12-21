"""Check every eviction against recomputing the full collection,
including coincident routes, predecessor/successor symmetry and
changes between positive and negative diversity objectives."""
from collections import Counter
from itertools import pairwise
from random import Random
import math
def compare(bank,kind,sign):
 C=len(bank)
 def slope(n):
  return sign*(float(n==1)if kind==1 else math.sqrt(n)-math.sqrt(n-1)if kind==2 else 1.-(n-1.)/16 if kind==3 else 1./n)
 util=[sum(slope(k+1)for k in range(n)) for n in range(C+1)]
 def potential(x):
  return sum(util[y]for y in Counter(edge for p in x for edge in pairwise(p)).values())
 original=potential(bank)
 succ=[dict(pairwise(p))for p in bank]
 lose=[0.]*C
 for u in bank[0]:
  cols=[s.get(u)for s in succ]
  n=Counter(cols)
  for i,v in enumerate(cols):
   if v is not None:lose[i]+=slope(n[v])
 for j in range(C):
  assert abs(original-lose[j]-potential(bank[:j]+bank[j+1:]))<1e-7
 return lose
def trial():
 rng=Random(4525813);tested=0
 for j in range(96):
  n=rng.randrange(2,39)
  items=[list(range(n))]
  for i in range(16):
   q=rng.choice(items)[:]
   for step in range(rng.randrange(6)):
    a,b=rng.sample(range(n),2);q[a],q[b]=q[b],q[a]
   items.append(q)
  kind=j%4;sign=(-1)**(j//4)
  a=compare(items,kind,sign);b=compare([r[::-1]for r in items],kind,sign)
  assert max(abs(x-y)for x,y in zip(a,b))<1e-7
  tested+=len(a)+len(b)
 print(tested,'checked removals')
if __name__=='__main__':trial()
