"""Verify interval projection, dominance by last agent, and redundant end pruning."""
from random import Random
def audit(n,cnt,rng):
 p=list(range(n));r=rng.randrange
 blocks=[rng.sample(p,n)for _ in range(cnt)]
 k=r(2,n+1)
 left=[r(x+1) for x in p];right=[r(x,n)for x in p]
 edge=[[r(-9,10)for _ in p]for _ in range(n+1)]
 w=[r(11)for _ in p];length=[r(10)for _ in p]
 pred=[{u for u in p if u<t and all(a.index(u)<a.index(t)for a in blocks)}for t in p]
 def full(q):
  assert all(q.index(u)<j for j,v in enumerate(q)for u in pred[v])
  if not all(left[u]<=i<=right[u]for i,u in enumerate(q)):return -10**9
  return sum(edge[q[i-1]if i else -1][u]-sum(length[v]for v in q[:i])*w[u]for i,u in enumerate(q))
 stack=[{()}]
 for j in range(1,n+1):
  zs=set()
  for i in range(max(0,j-k),j):
   for a in blocks:
    seq=tuple(x for x in a if i<=x<j)
    zs.update(row+seq for row in stack[i])
  stack.append(zs)
 opt=max(map(full,stack[n]))
 f=[{}for _ in range(n+1)];f[0][-1]=0
 for i in p:
  for a in blocks:
   q=[];delta=bill=0
   for j in range(i,min(n,i+k)):
    m=0
    while m<len(q) and a.index(q[m])<a.index(j):m+=1
    for u in q[m:]:bill+=length[j]*w[u]-length[u]*w[j]
    x=q[m-1]if m else -1
    # The initial arc is priced by the transition from the preceding interval.
    if m:delta+=edge[x][j]
    if m<len(q):delta+=edge[j][q[m]]-(edge[x][q[m]]if m else 0)
    q.insert(m,j)
    if i<j and (q[0]==i or q[-1]==j):continue
    if not all(left[u]<=i+t<=right[u]for t,u in enumerate(q)):continue
    dest=f[j+1]
    z=max(v+edge[u][q[0]]for u,v in f[i].items())+delta-bill
    dest[q[-1]]=max(z,dest.get(q[-1],-10**9))
 base=sum(sum(length[:i])*w[u]for i,u in enumerate(p))
 assert max(f[n].values())-base==opt
 return len(stack[n]),int(opt>full(p))
if __name__=='__main__':
 rng=Random(384219)
 a=[audit(n,rng.randint(2,5),rng)for n in range(3,11)for _ in range(100)]
 print(len(a),'cases',sum(x for x,_ in a),'distinct feasible or infeasible covered permutations',sum(y for _,y in a),'strict improvements')
