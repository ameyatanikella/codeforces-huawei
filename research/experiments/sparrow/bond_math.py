"""Independent enumeration of best relaxed cost with and without a join."""
import itertools,random,functools
def check(O,P):
 n=len(O)
 def pair(i,j):return O[i]*P[j]
 def compare(i,j):
  # All-zero jobs do not contribute. Put them at the right end.
  if O[i]+P[i]==0:return int(O[j]+P[j]>0)
  if O[j]+P[j]==0:return -1
  return pair(i,j)-pair(j,i)
 seq=sorted(range(n),key=functools.cmp_to_key(compare))
 def cut(o,p):
  a=0;b=sum(P)
  for k in seq:
   if O[k]*p>o*P[k]:break
   a+=O[k];b-=P[k]
  return a*p+o*b
 best=10**30;forced=[[best]*n for k in range(n)];count=0
 for order in itertools.permutations(range(n)):
  prior=0;cost=0;count+=1
  for u in order:cost+=prior*P[u];prior+=O[u]
  best=min(best,cost)
  for i,j in zip(order,order[1:]):
   if cost<forced[i][j]:forced[i][j]=cost
 assert best==sum(min(pair(i,j),pair(j,i))for i in range(n)for j in range(i))
 for i in range(n):
  for j in range(n):
   if i==j:continue
   z=cut(O[i]+O[j],P[i]+P[j])-cut(O[i],P[i])-cut(O[j],P[j])
   assert z>=0
   a=z+max(0,pair(i,j)-pair(j,i))
   assert a==forced[i][j]-best,(i,j,O,P,a,forced[i][j]-best)
 return n*(n-1),count
if __name__=='__main__':
 r=random.Random(1930143);pairs=cases=perms=0
 for n in range(2,8):
  for _ in range(36 if n<=6 else 8):
   O=[r.randrange(13)for i in range(n)];P=[r.randrange(9)for i in range(n)]
   for u,v in [(O,P),(P,O)]:
    p,c=check(u,v);pairs+=p;perms+=c;cases+=1
 print('relaxed comparisons',pairs,'instances',cases,'orders',perms)
