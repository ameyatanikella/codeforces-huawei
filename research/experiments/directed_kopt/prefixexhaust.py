"""Compare the sparse two-parent DP against every attainable child for small orders."""
from random import Random
def check(a,b,out,rate,windows,pen,weight):
 n=len(a);inf=10**50
 def charge(u,p):
  d=max(0,windows[u][0]-p,p-windows[u][1])
  return d*pen[u] if d<=1 else inf
 def value(p):
  mass=0;v=0
  for i,u in enumerate(p):
   v+=weight[p[i-1] if i else n][u]-mass*rate[u]-charge(u,i)
   mass+=out[u]
  return v
 def children(p,A,B):
  if not A:
   yield tuple(p);return
  for u in set([A[0],B[0]]):
   yield from children(p+[u],[i for i in A if i!=u],[i for i in B if i!=u])
 lo=[];hi=[];prev=[i-1 for i in range(n+1)];nxt=[i+1 for i in range(n+1)]
 for u in a:
  j=b.index(u);k=prev[j];l=nxt[j]
  lo.append(k);hi.append(l)
  if k>=0:nxt[k]=l
  prev[l]=k
 col={n:([(0,())],0,0)};nodes=0
 def add(u,i,mass,group):
  nonlocal nodes
  nodes+=1
  v,p=max((v+weight[u][p[0]if p else n],p)for v,p in group[0])
  return v-(sum(out)-mass)*rate[u]-charge(u,i),(u,)+p
 for i in reversed(range(n)):
  u=a[i];j=b.index(u);h=hi[i];prev[h]=j;prev[j]=lo[i]
  _,num,m=col[h];num+=1;m+=out[u]
  col[j]=([add(u,n-num,m,col[h])],num,m)
  k=lo[i]
  while k>=0:
   v=b[k];m+=out[v];num+=1
   assert col[k][1]==num-1 and col[k][2]==m-out[u]
   col[k]=([add(u,n-num,m,col[k]),add(v,n-num,m,col[j])],num,m)
   j=k;k=prev[k]
 ans=max(col[0][0]);pool=list(children([],a,b));exact=max((value(p),p) for p in pool)
 assert ans[1] in pool and ans[0]==exact[0]==value(ans[1])
 assert nodes==n+2*sum(b.index(x)>b.index(y) for i,x in enumerate(a) for y in a[i+1:])
 return len(pool),nodes,int(ans[0]>max(value(a),value(b)))
def main():
 r=Random(4532232);rows=[]
 for n in range(1,14):
  for t in range(90):
   a=r.sample(range(n),n);b=r.sample(range(n),n)
   out=[r.randrange(23)for _ in a];rate=[r.randrange(18)for _ in a]
   windows=[(r.randint(0,a.index(i)),r.randint(a.index(i),n-1))for i in range(n)]
   penalty=[r.randint(1,8)*5 for i in a]
   weight=[[r.randint(0,200)if i!=n and j!=n else 0 for j in range(n+1)]for i in range(n+1)]
   rows.append(check(a,b,out,rate,windows,penalty,weight))
 print(len(rows),'verified pairs',sum(r[0]for r in rows),'children',sum(r[1]for r in rows),'labels',sum(r[2]for r in rows),'strict wins')
if __name__=='__main__':main()
