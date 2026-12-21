"""Cross-check the new combinatorial families by exhaustive enumeration of n! paths."""
import random,itertools,subprocess,csv,math,tempfile
from pathlib import Path
rng=random.Random(97352)
def adj(p): return dict(zip([0]+list(p),list(p)+[0]))
def trial(n,d,no):
  vs=list(range(1,n+1));a=rng.sample(vs,n);b=rng.sample(vs,n)
  if no%4==0:a=vs
  if no%9==0:b=a[:]
  if no%5==0:b=a[::-1]
  E=[(x,y) for x in vs for y in vs if a.index(x)<a.index(y) and b.index(x)<b.index(y) and rng.random()<.08]
  W={i:(min(a.index(i),b.index(i)),max(a.index(i),b.index(i))) if rng.random()<.35 else (0,n-1) for i in vs}
  G=[[rng.randrange(101) for _ in vs] for _ in vs]
  R=[[rng.randrange(1001)/1000 for _ in vs] for _ in vs]
  O={i:rng.randrange(40) for i in vs};pin={i:rng.randrange(1,41) for i in vs}
  def cost(p):
   l=10;c=0
   for i in p:c+=l*pin[i]+O[i];l+=O[i]
   return c
  B=max(cost(a),cost(b))+10
  def pts(p):
   g=sum(G[x-1][y-1] for x,y in zip(p,p[1:]));r=sum(R[x-1][y-1] for x,y in zip(p,p[1:]))
   return 100*(50*n+g)/(50*n+100*(n-1))*math.exp(-cost(p)/B-.002*r)
  lines=[f'{n} 10 {B}']+[f'50 {O[i]} {pin[i]} 1' for i in vs]
  lines+=[' '.join(map(str,row)) for row in G+R]+[str(len(E))]+[f'{x} {y}' for x,y in E]+[f'{W[i][0]+1} {W[i][1]+1}' for i in vs]
  content='\n'.join(lines)+'\n'
  for i,p in enumerate([a,b,a,b]):(d/'solutions'/('test_'+str(201+i))).write_text(' '.join(map(str,p))+'\n')
  def output(bin):
   line=subprocess.check_output([str(Path(bin).resolve()),'test'],input=content,cwd=d,text=True).splitlines()[0]
   return dict(zip(open(bin+'.csv').readline().strip().split(','),line.split(',')))
  o,t=output('one'),output('splice')
  u,v=adj(a),adj(b);allowed={i:{u[i],v[i]} for i in u}
  bs=max(pts(a),pts(b));best=[bs]*3;cnt=[0]*3
  for p in itertools.permutations(vs):
   if any(not (W[i][0]<=j<=W[i][1]) for j,i in enumerate(p)) or any(p.index(i)>p.index(j) for i,j in E) or cost(p)>B:continue
   A=adj(p);bad=[i for i in A if A[i] not in allowed[i]]
   if len(bad)>2:continue
   if len(bad)<2:
    j=len(bad);cnt[j]+=1;best[j]=max(best[j],pts(p))
   for i,j in itertools.combinations(A,2):
    if all(x==i or x==j for x in bad) and A[i] in allowed[j] and A[j] in allowed[i]:
     cnt[2]+=1;best[2]=max(best[2],pts(p))
  assert cnt==[int(t['legal']),int(o['valid']),int(t['valid'])],(no,cnt,t,o)
  for x,y in zip([best[0],best[1],max(best[0],best[2])],[t['best'],o['best'],t['patched']]):assert abs(x-float(y))<1e-9,(no,x,y)
with tempfile.TemporaryDirectory() as tmp:
 d=Path(tmp);(d/'solutions').mkdir();ns=[4,5,6,7,8]*6
 for i,n in enumerate(ns):trial(n,d,i)
 print('Verified exact valid counts and scores:',len(ns),'tiny cases;',sum(math.factorial(n) for n in ns),'permutations.')
