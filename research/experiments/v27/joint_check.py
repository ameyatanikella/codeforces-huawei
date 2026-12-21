"""Independent, enumerated lower bound tests, lengths 1..8, including ties and zero output."""
from itertools import permutations
from random import Random
r=Random(79660);num=0;ncase=0
for n in range(1,9):
 for repetition in range(10):
  o=[r.choice((0,50000,r.randrange(50001))) for i in range(n)]
  p=[r.choice((1,10000,r.randrange(1,10001))) for i in range(n)]
  arc={(i,j) for i in range(n)for j in range(i+1,n)if r.random()<.05*repetition}
  h=[[o[i]*p[j] if (i,j) in arc else o[j]*p[i] if (j,i) in arc else min(o[i]*p[j],o[j]*p[i]) for j in range(n)] for i in range(n)]
  e=[[1000000001 if (i,j) in arc else o[j]*p[i]-h[i][j] for j in range(n)] for i in range(n)]
  b=list(zip(*e));base=sum(h[i][j]for i in range(n) for j in range(i))
  c=[[2*b[i][j]+sum(min(e[i][k]+e[j][k],b[i][k]+b[j][k])for k in range(n))for j in range(n)] for i in range(n)]
  for order in permutations(range(n)):
   if any(order.index(i)>order.index(j)for i,j in arc):continue
   total=t=0
   for i in order:total+=t*p[i];t+=o[i]
   extra=sum(b[order[0]])+sum(e[order[-1]])+sum(c[i][j]for i,j in zip(order,order[1:]))
   assert 4*(total-base)>=extra>=0
   num+=1
  ncase+=1
print('verified',num,'orders from',ncase,'instances')
