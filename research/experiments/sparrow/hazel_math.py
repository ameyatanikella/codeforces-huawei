"""Test the response to heterogeneous turnover and orientation changes."""
from collections import Counter
from random import Random
from math import exp,log,expm1
def trial():
 rng=Random(3549183);count=0;peaks=[]
 for i in range(640):
  n=rng.randint(2,150)
  a=list(range(n));b=a[:];rng.shuffle(a);rng.shuffle(b)
  if i%3:
   b=a[:]
   h,j=sorted(rng.sample(range(n),2));b[h:j+1]=reversed(b[h:j+1])
  def count_changes(a,b):
   def succ(p):return dict(zip(p,p[1:]+[-1]))
   u=succ(a);v=succ(b)
   return {j for j in range(n)if u[j]!=v[j]}
  tails=count_changes(a,b);heads=count_changes(a[::-1],b[::-1])
  out={j:k for j,k in zip(b,b[1:])}
  real={out[t]for t in tails if t in out}
  if a[0]!=b[0]:real.add(b[0])
  assert real==heads
  h=[rng.randrange(65)for j in range(n)]if i%7 else [rng.randrange(65)]*n
  w=lambda j:-log(1.-(j+.25)/64.5)
  total=sum(map(w,h))
  for t in (1.,.45*n,2.*n,1000.):
   measured=sum(-expm1(-t*w(q)/total)for q in h)
   buckets=sum(k*(1-exp(-t*w(j)/total))for j,k in Counter(h).items())
   unif=-n*expm1(-t/n)
   assert abs(measured-buckets)<1e-8 and measured<=unif+1e-8
   if len(set(h))==1:assert abs(measured-unif)<1e-8
   count+=1
 print(count,'turnover checks and 640 predecessor reconstructions')
if __name__=='__main__':trial()
