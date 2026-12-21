import itertools,random
R=random.Random(20261214);checked=0
for n in range(2,9):
 for t in range(4):
  P=range(n)
  o=[R.choice((0,50000,R.randint(0,50000))) for a in P]
  w=[R.randint(1,10000) for a in P]
  best=10**19;fixed=[[best]*n for _ in P]
  for p in itertools.permutations(P):
   tok=cost=0
   for u in p:cost+=tok*w[u];tok+=o[u]
   if cost<best:best=cost
   for u,v in zip(p,p[1:]):
    if cost<fixed[u][v]:fixed[u][v]=cost
  H=lambda x,y:sum(min(x*w[k],y*o[k]) for k in P)
  for i in P:
   for j in P:
    if i==j: continue
    d=H(o[i]+o[j],w[i]+w[j])-H(o[i],w[i])-H(o[j],w[j])+max(0,o[i]*w[j]-o[j]*w[i])
    assert fixed[i][j]-best==d
    checked+=1
print(checked,'ordered pairs passed exhaustive forced-adjacency comparisons')
