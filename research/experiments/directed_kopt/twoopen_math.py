"""Direct checks including both dummy cuts, occupied roots and arc debt."""
from random import Random
from itertools import combinations
def check(rounds=90):
 rng=Random(957117)
 count=[0]*3;checkpoints=0
 for _ in range(rounds):
  n=rng.randrange(4,19)
  arcs={(i,j)for i,j in combinations(range(n),2)if rng.random()<.34}
  o=[rng.randrange(1,50001)for i in range(n)]
  h=[rng.randrange(1,10001)for i in range(n)]
  gain=[[rng.randint(0,100000)if max(a,b)<n else 0 for b in range(n+1)]for a in range(n+1)]
  def evaluate(p):
   c=0;z=0;sg=0;prev=n;pos=[0]*n
   for i,u in enumerate(p):
    c+=z*h[u];z+=o[u]
    sg+=gain[prev][u];prev=u;pos[u]=i
   return c,sg,sum(pos[a]>pos[b]for a,b in arcs)
  P=list(range(n));rng.shuffle(P)
  for rep in range(20):
   p,q=sorted(rng.sample(range(n+1),2))
   A=[0];D=[0]
   for x in P:A.append(A[-1]+o[x]);D.append(D[-1]+h[x])
   c,g,r=evaluate(P)
   V=P+[n]
   for t in range(n+1):
    if t in (p,q):continue
    a,b,d=sorted((p,q,t))
    x,y,z=V[p-1],V[q-1],V[t-1]
    i,j,k=V[p],V[q],V[t]
    old=gain[x][i]+gain[y][j]+gain[z][k]
    new=gain[x][k]+gain[z][j]+gain[y][i]if p<t<q else gain[x][j]+gain[y][k]+gain[z][i]
    dc=(A[t]-A[p])*(D[q]-D[p])-(D[t]-D[p])*(A[q]-A[p])
    if p<t<q:dc=-dc
    L=set(P[a:b]);R=set(P[b:d])
    inv=sum((u in L and v in R)-(v in L and u in R)for u,v in arcs)
    after=P[:a]+P[b:d]+P[a:b]+P[d:]
    assert evaluate(after)==(c+dc,g+new-old,r+inv)
    Y=after+[n]
    assert [(Y[u-1],Y[u])for u in (a,a+d-b,d)]==[(V[a-1],V[b]),(V[d-1],V[a]),(V[b-1],V[d])]
    count[(t>p)+(t>q)]+=1
    checkpoints+=int(r!=0 and r+inv==0)
   P=after
 print(sum(count),'rotations',count,'repaired',checkpoints)
if __name__=='__main__':check()
