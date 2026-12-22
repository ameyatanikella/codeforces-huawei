"""Check pair contractions vs explicit natural order solutions."""
import itertools,random
def run():
 r=random.Random(517923);tot=witness=0
 for n in range(2,8):
  for _ in range(30 if n<7 else 10):
   jobs=[(r.randrange(21),r.randrange(16))for i in range(n)]
   def rate(i,j):return jobs[i][0]*jobs[j][1]
   edges={(x,y):1_000_000 for x in range(n) for y in range(n) if y!=x}
   base=1_000_000
   for p in itertools.permutations(range(n)):
    cost=sum(rate(x,y) for h,x in enumerate(p)for y in p[h+1:])
    base=min(base,cost)
    for x,y in zip(p,p[1:]):edges[x,y]=min(edges[x,y],cost)
   for (i,j),v in edges.items():
    d=max(0,rate(i,j)-rate(j,i))
    for x in range(n):
     u,w=rate(i,x),rate(j,x)
     a,b=rate(x,i),rate(x,j)
     d+=min(u+w,a+b)-min(u,a)-min(w,b)
    assert d==v-base
    tot+=1;witness+=d>0
 print(tot,'exact forced adjacency minima',witness,'positive')
if __name__=='__main__':run()
