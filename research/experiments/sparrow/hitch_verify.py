from random import Random
from collections import Counter
from itertools import permutations,accumulate
def close(x):
 n=len(x);l=sorted(x);rank=0
 idx={h:i for i,h in enumerate(x)}
 where={h:i for i,h in enumerate(l)}
 def get(i):return where[x[(idx[l[i]]+1)%n]]
 seq=[]
 for _ in range(n-1):
  j=get(rank)
  if j==n-1:return
  seq.append((l[j],l[j+1]));rank=j+1
 if get(rank)!=n-1:return
 return seq
def verify(x):
 l=sorted(x);n=len(x)
 nxt=list(range(1,N+1))
 for i,t in enumerate(x):nxt[t-1]=x[(i+1)%n]
 path=[];v=0
 while v<N and len(path)<=N:path.append(v);v=nxt[v]
 q=close(x)
 assert (q is None)==(len(path)!=N)
 if q is None:return
 assert len(set(path))==N
 assert path==list(range(l[0]))+[h for a,b in q for h in range(a,b)]+list(range(l[-1],N))
 shift=0;s=O[l[0]]
 for a,b in q:
  shift+=(s-O[a])*(P[b]-P[a]);s+=O[b]-O[a]
 total=0;cost=0
 for i in path:cost+=total*pin[i];total+=o[i]
 assert cost==initial+shift
 return True
r=Random(78242);calls=0;valid=Counter()
for h in range(260):
 N=r.randint(6,70)
 o=[r.randint(0,50000)for i in range(N)]
 pin=[r.randint(0,10000)for i in range(N)]
 O=[0]+list(accumulate(o));P=[0]+list(accumulate(pin))
 initial=sum(a*b for a,b in zip(O,pin))
 for j in range(180):
  n=r.randint(2,min(17,N-1))
  z=r.sample(range(1,N),n)
  calls+=1
  if verify(z):valid[n]+=1
assert all(n%2==1 for n in valid)
print(calls,sum(valid.values()),sorted(valid.items()))
