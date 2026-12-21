"""Independent recomputation of equal-length permutation cycles."""
import random,itertools
r=random.Random(80194991)
num=0;miss=0
def run():
 global num,miss
 n=r.randint(9,55);h=r.randrange(1,min(8,(n+1)//2))
 k=r.randint(2,min(9,(n+1)//(h+1)))
 x=sorted(r.sample(range(n+1-k*h),k))
 x=[a+h*j for j,a in enumerate(x)]
 r.shuffle(x)
 o=[r.randrange(0,12001)for _ in range(n)];p=[r.randrange(0,10001)for _ in range(n)]
 z=list(range(n));v=z[:]
 cost=lambda t:sum(p[t[j]]*a for j,a in enumerate(itertools.accumulate((o[u]for u in t),initial=0))if j<n)
 so=lambda a:sum(o[a:a+h]);sp=lambda a:sum(p[a:a+h])
 work=cross=0;out={}
 for i,j in zip(x,x[1:]+x[:1]):
  work+=so(i)*(sum(p[:i+h])-sum(p[:j+h]))+sp(i)*(sum(o[:j])-sum(o[:i]))
  a,b=so(i)-so(j),sp(i)-sp(j)
  cross+=sum(u*b if t<j else a*w for t,(u,w)in out.items())
  out[j]=(a,b);v[j:j+h]=z[i:i+h]
 assert cost(v)-cost(z)==work+cross
 num+=1;miss+=cross!=0
for _ in range(12000):run()
print(num,'exact comparisons, nonzero correction',miss)
