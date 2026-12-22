"""Exhaustive check of the band automaton with random cross requirements.

Counts, maximum and partition function should all equal those obtained from
a direct recursive enumeration. This includes the time-dependent invoice.
"""
from math import exp,isclose
from random import Random

def check(n,k,seed):
 r=Random(seed)
 length=[r.randint(1,4)for _ in range(n)]
 size=sum(length)
 slots=[sum(length[:i])for i in range(n)]
 low=[r.randint(0,a)for a in slots]
 high=[r.randint(a,size-length[i])for i,a in enumerate(slots)]
 order=[{a for a in range(b)if r.random()<.14}for b in range(n)]
 out=[r.randint(1,30)for _ in range(n)]
 pin=[r.randint(1,18)for _ in range(n)]
 edge=[[r.randint(-450,450)for _ in range(n+1)]for j in range(n+1)]
 need=[sum(1<<(a-j+k)for a in v if a>=j-k)for j,v in enumerate(order)]
 q={(0,0):(1,0,1.)}
 def merge(a,b):return a[0]+b[0],max(a[1],b[1]),a[2]+b[2]
 def score(a,w):return a[0],a[1]+w,a[2]*exp(w*.001)
 empty=(0,-10**12,0.)
 for t in range(n):
  nxt={}
  for (mask,g),a in q.items():
   i=t-mask.bit_count()
   h=i+mask.bit_length()if mask else i-1
   prev=h-g if t else n
   pos=slots[i];charge=sum(out[:i])
   for j in range(i+1,min(i+k,n)):
    if (mask<<1)&(1<<(j-i)):pos+=length[j];charge+=out[j]
   for d in range(min(k,n-i)):
    j=i+d
    if ((mask<<1)&(1<<d))or((need[j]>>(k-d))&~(mask<<1)) or not low[j]<=pos<=high[j]:continue
    x=(mask<<1)|(1<<d)
    y=0
    while x>>y&1:y+=1
    v=(x>>(y+1),max(h,j)-j)
    assert v[0]<(1<<(k-1)) and 0<=v[1]<k
    child=score(a,edge[prev][j]-charge*pin[j])
    nxt[v]=merge(nxt.get(v,empty),child)
  q=nxt
 dp=empty
 for (m,g),a in q.items():
  assert m==0
  dp=merge(dp,score(a,edge[n-1-g][n]))
 def scan(path,todo,pos,charge):
  if not todo:return (1,edge[path[-1]][n],exp(edge[path[-1]][n]*.001))
  result=empty
  for j in todo:
   if any(j-y>=k for y in todo)or order[j]&todo or not(low[j]<=pos<=high[j]):continue
   sub=scan(path+[j],todo-{j},pos+length[j],charge+out[j])
   if sub[0]:result=merge(result,score(sub,edge[path[-1]][j]-charge*pin[j]))
  return result
 ref=scan([n],set(range(n)),0,0)
 assert dp[:2]==ref[:2] and isclose(dp[2],ref[2],rel_tol=1e-11),(n,k,seed,dp,ref)
 return ref[0]
def verify():
 q=[check(n,k,53683+t+100*n+2201*k)for n in range(5,11)for k in range(3,min(n,7)+1)for t in range(24)]
 print('band',len(q),'instances',sum(q),'paths. Counts, maxima, partition functions match.')
if __name__=='__main__':verify()
