from random import Random
r=Random(4113)
for t in range(2400):
 n=r.randint(3,77);o=[r.randint(0,50000)for _ in range(n)];p=[r.randint(1,10000)for _ in range(n)]
 so,sp=sum(o),sum(p)
 def F(u):return sum((n-h-1)*(o[x]*sp-p[x]*so)for h,x in enumerate(u))
 a,b,c=sorted(r.sample(range(n+1),3))
 u=list(range(n))
 v=u[:a]+u[b:c]+u[a:b]+u[c:]
 i,j,k=a,b,c
 for _ in range(3):
  def pre(w,x):return sum(w[:x])-sum(w[:i])
  d=lambda w:pre(w,k)*(j-i)-pre(w,j)*(k-i)
  inc=d(o)*sp-d(p)*so
  assert inc==F(v)-F(u)
  i,j,k=j,k,i
print('7200 projected rotation costs matched the rank objective')
