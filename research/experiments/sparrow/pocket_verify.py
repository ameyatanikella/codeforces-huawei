"""Every position, every pair of nonempty sizes and zero size closure."""
import random
def verify():
 r=random.Random(821908)
 cases=transfers=closes=0
 for n in range(3,19):
  o=[r.randint(0,24000)for _ in range(n)];p=[r.randint(0,10000)for _ in range(n)]
  arc=[[r.randint(-999,999)for _ in range(n+1)]for _ in range(n+1)]
  for w in range(n+1):arc[n][w]=arc[w][n]=0
  def bill(v):
   res=x=0
   for i in v:res+=x*p[i];x+=o[i]
   return res
  def edge(v):return sum(arc[x][y]for x,y in zip(v,v[1:]))
  def total(v):return sum(o[i]for i in v),sum(p[i]for i in v)
  q=list(range(n));r.shuffle(q)
  for h in range(1,min(n,7)):
   for root in range(n-h+1):
    cases+=1
    X=q[root:root+h];Q=q[:root]+q[root+h:];H,P=total(X)
    t,u=total(q[:root]);x=Q[root-1]if root else n;y=Q[root]if root<len(Q)else n
    assert bill(X+Q)==bill(q)+H*u-P*t
    assert edge(X)+edge(Q)==edge(q)+arc[x][y]-arc[x][X[0]]-arc[X[-1]][y]
    for j in range(n-h+1):
     A=Q[:j];T,V=total(A)
     for g in range(min(6,n-h-j)+1):
      Y=Q[j:j+g];B=Q[j+g:];C,D=total(Y)
      cost=(C+T)*P-(D+V)*H+C*V-D*T
      l=A[-1]if A else n;z=B[0]if B else n
      inc=arc[l][X[0]]+arc[X[-1]][z]-(arc[l][Y[0]]+arc[Y[-1]][z]if Y else arc[l][z])
      assert cost==bill(Y+A+X+B)-bill(X+Q)
      assert inc==edge(Y)+edge(A+X+B)-edge(X)-edge(Q)
      transfers+=g>0;closes+=g==0
 print(cases,transfers,closes)
if __name__=='__main__':verify()
