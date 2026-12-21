"""Compare an independent subset recurrence with full job permutation
scores, including all interactions, linked blocks, time windows and DAG."""
from functools import lru_cache
from itertools import permutations
from random import Random
from math import factorial
def check(seed=2398051,reps=360):
 rng=Random(seed);draw=rng.randrange
 tried=feasible=seen=win=touch=0
 for step in range(reps):
  p=draw(3,8);h=draw(1,min(p,5));mobile=set(rng.sample(range(p),h))
  labels=[j for j in range(p)if j in mobile]+[j for j in range(p)if j not in mobile]
  seq=[labels.index(j)for j in range(p)]
  fixed=tuple(range(h,p));pieces=[None]*p;who=[];n=0
  for j in seq:
   width=draw(1,4);pieces[j]=list(range(n,n+width));n+=width;who+=[j]*width
  o=[draw(1,450)for _ in range(n)];pin=[draw(1,600)for _ in range(n)]
  pair=[[draw(-1500000,2400000)for _ in range(n)]for _ in range(n)]
  fee=draw(4000,67000)if step%3 else 0
  spans=[(draw(0,k+1),draw(k,n),draw(1,7))for k in range(n)]
  edges=[(x,y)for y in range(n)for x in range(y)if draw(20)<2]
  def gap(x,pos):
   l,r,w=spans[x];return max(0,l-pos,pos-r)*w
  def full(order):
   nonlocal tried,feasible
   tried+=1;route=[i for j in order for i in pieces[j]]
   pos=[0]*n
   for i,k in enumerate(route):pos[k]=i
   if any(pos[j]>=pos[k] for j,k in edges):return None
   bill=s=0
   for k,x in enumerate(route):
    t=gap(x,k)
    if t and not fee:return None
    if k:s+=pair[route[k-1]][x]
    s-=t*fee+bill*pin[x];bill+=o[x]
   feasible+=1;return s
  want=full(seq);init=want
  def rec(order,j,rest):
   nonlocal want
   if j==p and not rest:
    a=full(order)
    if a is not None:want=max(want,a)
    return
   if j<p:rec(order+[j],j+1,rest)
   for y in rest:rec(order+[y],j,rest-{y})
  rec([],h,set(range(h)))
  need=[set()for _ in range(p)]
  for x,y in edges:
   if who[x]!=who[y]:need[who[y]].add(who[x])
  length=list(map(len,pieces))
  out=[sum(o[x]for x in q)for q in pieces];pay=[sum(pin[x]for x in q)for q in pieces]
  @lru_cache(None)
  def dp(i,m,last):
   nonlocal seen
   seen+=1
   selected=set(range(h,i))|{j for j in range(h)if m>>j&1}
   if len(selected)==p:return 0
   fixedSize=sum(length[j]for j in selected);prev=sum(out[j]for j in selected)
   best=-10**15
   for v in range(min(p,i+1)):
    if v in selected or need[v]-selected:continue
    z=sum(gap(x,fixedSize+k)for k,x in enumerate(pieces[v]))
    if z and not fee:continue
    s0=dp(i+int(v==i),m if v==i else m|1<<v,v)
    s0-=z*fee+pay[v]*prev
    if last>=0:s0+=pair[pieces[last][-1]][pieces[v][0]]
    best=max(best,s0)
   return best
  calc=dp(h,0,-1)
  for q in pieces:
   s=0
   for i,x in enumerate(q):
    if i:calc+=pair[q[i-1]][x]
    calc-=pin[x]*s;s+=o[x]
  assert calc==want,(step,calc,want)
  win+=calc>init;touch+=seq[0]<h or seq[-1]<h
 print('verified',reps,'layouts',tried,'arrangements',feasible,'legal',seen,'states',win,'improvements',touch,'with mobile end')
if __name__=='__main__':check()
