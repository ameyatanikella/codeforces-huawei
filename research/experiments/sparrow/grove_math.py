from random import Random
from itertools import combinations
def calc(a,p):
 so=cost=0
 for k in p:
  u,v=a[k];cost+=so*v;so+=u
 return cost
def verify(n=1300):
 rng=Random(1946231);cnt=0;unchanged=0;edge=0
 for trial in range(n):
  length=rng.randrange(1,6);m=rng.randrange(2,10)
  starts=sorted(rng.sample(range(2*m),m))
  starts=[x+i*length for i,x in enumerate(starts)]
  N=starts[-1]+length+rng.randrange(0,2)
  rng.shuffle(starts)
  a=[(rng.randrange(0,50000),rng.randrange(0,50000))for _ in range(N)]
  pi=list(range(N));rng.shuffle(pi)
  base=calc(a,pi);po=[0];pp=[0]
  for q in pi:
   po.append(po[-1]+a[q][0]);pp.append(pp[-1]+a[q][1])
  def link(i,j):return ((i+1)*97+(j+1)*35791+i*j*79)%10007
  def gain(p):return sum(link(i,j)for i,j in zip(p,p[1:]))
  for end in range(2,m+1):
   path=starts[:end];q=pi[:]
   C=0;G=0;changes=[]
   for i,j in zip(path,path[1:]+path[:1]):
    h=length
    x=po[j+h]-po[j]-(po[i+h]-po[i])
    y=pp[j+h]-pp[j]-(pp[i+h]-pp[i])
    C+=y*po[i]+x*(pp[-1]-pp[i+h])
    for k,u,v in changes:C+=u*y if k<i else x*v
    changes.append((i,x,y))
    if i:G+=link(pi[i-1],pi[j])-link(pi[i-1],pi[i])
    if i+h<N:G+=link(pi[j+h-1],pi[i+h])-link(pi[i+h-1],pi[i+h])
    q[i:i+h]=pi[j:j+h]
   assert C==calc(a,q)-base and G==gain(q)-gain(pi)
   cnt+=1;edge+=(0 in path or N-h in path);unchanged+=N-h*len(path)
 print('Exact token and edge differences:',cnt,'cycles,',edge,'at a route end,',unchanged,'unchanged positions')
if __name__=='__main__':verify()
