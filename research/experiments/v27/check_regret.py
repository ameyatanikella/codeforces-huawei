"""Verify the exact extra cost of forcing u directly before v when all other jobs are free."""
from itertools import permutations
from random import Random
r=Random(7620);ncase=pairs=0
for n in range(2,9):
 for test in range(5):
  p=[r.choice([1,10000,r.randrange(1,10001)]) for _ in range(n)]
  o=[r.choice([0,50000,r.randrange(1,50001)]) for _ in range(n)]
  def mass(a,b):return sum(abs(a*pi-b*oi) for pi,oi in zip(p,o))
  H=[mass(x,y)for x,y in zip(o,p)]
  opt=10**18;best=[[opt]*n for _ in p]
  for q in permutations(range(n)):
   c=t=0
   for i in q:c+=t*p[i];t+=o[i]
   opt=min(opt,c)
   for i,j in zip(q,q[1:]):best[i][j]=min(best[i][j],c)
  for i,j in permutations(range(n),2):
   regret=(H[i]+H[j]-mass(o[i]+o[j],p[i]+p[j]))//2+max(0,o[i]*p[j]-o[j]*p[i])
   assert best[i][j]==opt+regret
   pairs+=1
  ncase+=1
print(ncase,'instances',pairs,'ordered pairs passed')
