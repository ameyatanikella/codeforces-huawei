"""Enumeration unrelated to the C++ reconstruction. A proposed permutation
is valid precisely when each minimal equal-prefix-set block is a rotation
of one consecutive run. Nontrivial cyclic shifts have no shorter such prefix.
Use exact integer arithmetic for random stress tests of the score equation."""
from itertools import permutations
from functools import lru_cache
from random import Random
r=Random(439827119)
def allowed(p,h):
 a=0;high=lo=p[0]
 for i,x in enumerate(p):
  high=max(high,x);lo=min(lo,x)
  if high-lo==i-a and lo==min(p)+a:
   block=p[a:i+1]
   if len(block)>h or any((x-y)%len(block)!=1 for y,x in zip(block,block[1:])):return False
   a=i+1
   if a<len(p):high=lo=p[a]
 return a==len(p)
@lru_cache(None)
def candidates(m,h):
 return [p for p in permutations(range(m))if allowed(p,h)]
def sample(idx):
 n=r.randint(4,14);c=r.randint(1,n-1);d=r.randint(c,n)
 if idx%9==0:c=n-1;d=n
 if idx%11==0:d=c
 low=max(0,c-r.randint(1,7));h=r.randint(1,8)
 o=[r.randrange(12)for _ in range(n)];q=[r.randrange(9)for _ in range(n)]
 a0=[r.randrange(i+1)for i in range(n)];b0=[r.randrange(i,n)for i in range(n)]
 penalty=[r.randrange(4,21)for _ in range(n)]
 g=[[r.randint(-60,60)for _ in range(n)]for _ in range(n)]
 arcs={(i,j)for i in range(n)for j in range(i+1,n)if r.random()<.08}
 grace=r.choice([0,1,2,8])
 def edge(i,j):return 0 if i<0 or j==n else g[i][j]
 def out(i,j):return max(a0[i]-j,j-b0[i],0)
 def score(p):
  w=[0]*n;profit=cost=tokens=0
  for i,x in enumerate(p):
   if out(x,i)>grace:return None
   w[x]=i;profit-=penalty[x]*out(x,i)
   if i:profit+=g[p[i-1]][x]
   cost+=tokens*q[x];tokens+=o[x]
  if any(w[i]>w[j]for i,j in arcs):return None
  return profit-cost
 orig=score(range(n));ans=[];cnt=0
 for a in range(low,c):
  for v in candidates(c-a,h):
   p=[*range(a),*range(c,d),*(a+j for j in v),*range(d,n)]
   true=score(p);cnt+=1
   if true is not None:ans.append(true-orig)
 def inversion(i,k,j):
  return sum(o[k:j])*sum(q[i:k])-sum(q[k:j])*sum(o[i:k])
 def valid(i,k,j):
  return not any(i<=x<k<=y<j for x,y in arcs)
 def charge(i,j,sh):
  v=sum(penalty[x]*out(x,x+sh)for x in range(i,j))
  if any(out(x,x+sh)>grace for x in range(i,j)):return 10**7
  return v
 m=d-c
 @lru_cache(None)
 def visit(i,u):
  if i==c:return edge(u,d)-edge(c-1,c)
  v=edge(u,i)-edge(i-1,i)-charge(i,i+1,m)+visit(i+1,i)
  for k in range(i+1,min(c,i+h)):
   for j in range(k+1,min(c,i+h)+1):
    if not valid(i,k,j):continue
    t=edge(u,k)-edge(i-1,i)+edge(j-1,i)-edge(k-1,k)-inversion(i,k,j)
    t-=charge(i,k,m+j-k)+charge(k,j,m+i-k)
    v=max(v,t+visit(j,k-1))
  return v
 top=-10**9
 for a in range(low,c):
  if not valid(a,c,d):continue
  x=visit(a,d-1 if m else a-1)
  if m:x+=edge(a-1,c)-edge(d-1,d)-inversion(a,c,d)-charge(c,d,a-c)
  top=max(top,x)
 if top< -10**5:top=None
 assert top==max(ans,default=None),(idx,n,c,d,h,top,max(ans,default=None))
 return cnt,len(ans),int(bool(ans)),int((top or 0)>0)
if __name__=='__main__':
 z=[sample(i)for i in range(1500)]
 print('trials',len(z),'orders legal instances improving',*map(sum,zip(*z)))
