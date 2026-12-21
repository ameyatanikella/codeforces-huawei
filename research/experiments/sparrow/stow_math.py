"""Backwards two-slot buffer versus all permutations in a bounded
displacement class. Each fragment can hold any number of agents."""
from itertools import accumulate,permutations
from functools import lru_cache
import random,sys
def run(n,width,r):
 L=[r.randint(1,5)for _ in range(n)]
 O=[r.randint(1,90)for _ in range(n)]
 P=[r.randint(1,90)for _ in range(n)]
 E=[[r.randint(-999,12999)for _ in range(n)]for _ in range(n)]
 S=list(accumulate(L,initial=0));T=list(accumulate(O,initial=0))
 edge=[(i,j)for i in range(n)for j in range(i+1,n)if r.random()<.14]
 lo=[r.randint(0,S[i]) for i in range(n)]
 hi=[r.randint(S[i],S[-1]-L[i])for i in range(n)]
 fail=-10**11
 def score(order):
  start=count=v=0
  for k,j in enumerate(order):
   if not lo[j]<=start<=hi[j] or not -2<=k-j<=width-2:return fail
   v-=count*P[j]
   if k:v+=E[order[k-1]][j]
   start+=L[j];count+=O[j]
  if any(order.index(i)>order.index(j)for i,j in edge):return fail
  return v
 @lru_cache(None)
 def solve(i,a,b):
  opt={}
  base=S[i]-L[a]-L[b];before=T[i]-O[a]-O[b]
  choices=[a,b]+([i]if i<n else [])
  for j in choices:
   if j!=a and i-a>=width:continue
   if not lo[j]<=base<=hi[j]or (a,j)in edge or (b,j)in edge:continue
   left=[k for k in choices if k!=j]
   v=-before*P[j]
   if i==n:
    k,=left
    if lo[k]<=base+L[j]<=hi[k]:opt[j]=(v+E[j][k]-(before+O[j])*P[k],(j,k))
   else:
    child=solve(i+1,*left)
    if child:opt[j]=max((v+E[j][k]+value,(j,)+u)for k,(value,u)in child.items())
  return opt
 v,route=max(solve(2,0,1).values())
 w=max(score(p)for p in permutations(range(n)))
 assert v==w==score(route),(route,v,w,edge)
 return v>score(tuple(range(n)))
if __name__=='__main__':
 r=random.Random(967124);total=0;improved=0;perms=0
 from math import factorial
 for n,m in enumerate([52,54,66,68,65,48,7,2],2):
  for _ in range(m):
   improved+=run(n,r.randint(2,n),r)
   total+=1;perms+=factorial(n)
 print('buffer verified',total,'problems',perms,'permutations',improved,'strict improvements')
