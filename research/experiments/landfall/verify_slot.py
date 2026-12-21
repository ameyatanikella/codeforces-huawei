from random import Random
from collections import Counter
r=Random(5702584)
tally=Counter()
for rep in range(26000):
 n=r.randint(3,65)
 i=r.randrange(1,n+1);j=r.randrange(n)
 if i==j or i-1==j:continue
 U=i-1;V=j
 # The current state may already violate some windows by up to 8.
 lo=[r.randint(0,min(n-1,k+8))for k in range(n)]
 hi=[r.randint(max(lo[k],k-8),n-1)for k in range(n)]
 for side in range(2):
  if i>j:
   first=j+1;last=i-1
   a=max(first,i+j-8-hi[V]);c=min(last,i+j+7-lo[U]);jobs=[U,V];bad=False
  elif side:
   first=a=j+1;last=n
   c=min(n,j+8+min(hi[i]-i,hi[j-1]-j+1));jobs=[i,j-1,V];bad=lo[V]>i+8
  else:
   first=0;last=c=i-1
   a=max(first,i-8+max(lo[i]-i,lo[j-1]-j+1));jobs=[i,j-1,U];bad=hi[U]<j-9
  for k in range(first,last+1):
   left,mid,end=sorted((i,j,k))
   z=list(range(n));z[left:end]=z[mid:end]+z[left:mid]
   assert z.index(U)+1==z.index(V)
   allowed=all(lo[v]-8<=z.index(v)<=hi[v]+8 for v in jobs)
   keep=a<=k<=c and not bad
   assert allowed==keep,(i,j,k,allowed,keep)
   tally[allowed]+=1
print(sum(tally.values()),'verified candidate slots, retained',tally[True],'excluded',tally[False])
