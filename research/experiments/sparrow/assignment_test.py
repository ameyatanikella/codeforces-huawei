"""Test the lost assignment reward for enforcing one edge. If i obtains
the column of j, close the alternating cycle along a minimum loss path
from j back to i. Unrelated cycles can be omitted in an optimum."""
from itertools import permutations
import random,math
def trial(r,n):
 a=[[r.randrange(-152,145) for j in range(n)] for i in range(n)]
 best=-1e9;star=[];each=[[-1e9]*n for i in range(n)]
 for perm in permutations(range(n)):
  z=sum(a[i][k]for i,k in enumerate(perm))
  for i,k in enumerate(perm):each[i][k]=max(each[i][k],z)
  if z>best:best=z;star=perm
 d=[[a[i][star[i]]-a[i][star[j]] for j in range(n)]for i in range(n)]
 for k in range(n):
  for i in range(n):
   for j in range(n):d[i][j]=min(d[i][j],d[i][k]+d[k][j])
 for i in range(n):
  for j in range(n):
   z=a[i][star[i]]-a[i][star[j]]+d[j][i]
   assert z==best-each[i][star[j]]
 return n*n
if __name__=='__main__':
 r=random.Random(59391);print(sum(trial(r,n) for n in range(2,8)for _ in range(7)),'edge restrictions checked')
