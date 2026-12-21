"""Check all forcing and deletion penalties against brute force.
The dummy job closes a Hamiltonian path into an assignment. Every finite
path is a cover. Some covers have several cycles, which is allowed here."""
import random,itertools,sys
def check(n,r):
 # Guarantee one finite assignment. Use integer weights to include ties.
 w=[[r.randrange(-30,36) if r.random()<.66 else -10**7 for j in range(n)]for i in range(n)]
 ii=list(range(n));r.shuffle(ii)
 for i,j in zip(ii,ii[1:]+ii[:1]):w[i][j]=r.randint(-4,4)
 for i in range(n):w[i][i]=-10**7
 for i in range(n):w[n-1][i]=max(w[n-1][i],0)if w[n-1][i]>-1e6 else w[n-1][i]
 best=float('-inf');inside=[[-10**10]*n for i in range(n)]
 for t in itertools.permutations(range(n)):
  v=sum(w[i][j]for i,j in enumerate(t))
  if v>best:best=v;take=t
  for i,j in enumerate(t):inside[i][j]=max(inside[i][j],v)
 d=[[w[i][take[i]]-w[i][take[j]]for j in range(n)]for i in range(n)]
 for k in range(n):
  for i in range(n):
   if i==k or d[i][k]>10**6:continue
   for j in range(n):d[i][j]=min(d[i][j],d[i][k]+d[k][j])
 success=0
 for i in range(n):
  low=10**10
  for j in range(n):
   if i==j:continue
   v=take[j]
   q=w[i][take[i]]-w[i][v]+d[j][i]
   assert q>=0 and min(10**6,q)==min(10**6,best-inside[i][v])
   low=min(low,q);success+=q<10**6
  assert min(10**6,low)==min(10**6,best-max(inside[i][v]for v in range(n)if v!=take[i]))
 return success
if __name__=='__main__':
 r=random.Random(116438)
 count=[int(x)for x in sys.argv[1:]]or [50,50,50,50,25,6]
 total=0;tested=0;cases=0
 for n,n0 in enumerate(count,2):
  for _ in range(n0):
   total+=check(n,r);tested+=n*n;cases+=1
 print(cases,'assignments',tested,'exact decisions,',total,'finite non-chosen edges')
