from itertools import permutations
from pathlib import Path
import math,random,subprocess as sp,os
root=Path('bin/relay/tiny');root.mkdir(exist_ok=True)
r=random.Random(52931)
for t in range(80):
 n=1+t%8; ids=list(range(n));r.shuffle(ids);L=r.randrange(1,2500)
 Q=[0 if t%3==0 else r.randrange(100001) for i in ids]
 length=[r.randrange(8001) if r.random()>.15 else 0 for i in ids]
 a=[r.randrange(1,81) for i in ids];b=[r.randrange(1,81) for i in ids]
 G=[[r.randrange(100001) if i!=j and t%9 else 0 for j in ids]for i in ids]
 R=[[r.randrange(1001) if i!=j else 0 for j in ids]for i in ids]
 dag=[(u,v)for i,u in enumerate(ids) for v in ids[i+1:]if r.random()<.125]
 window=[(r.randint(0,ids.index(i)),r.randint(ids.index(i),n-1)) if t%4 else (0,n-1) for i in range(n)]
 def cost(order):return sum(L*a[j]+b[j]*length[j] for j in ids)+sum(length[i]*a[j] for k,i in enumerate(order)for j in order[k+1:])
 B=cost(ids)+(r.randrange(1,1000) if t%2 else 0)
 def assess(p):
  if any(not window[v][0]<=k<=window[v][1] for k,v in enumerate(p)) or any(p.index(u)>p.index(v) for u,v in dag):return -1
  c=cost(p)
  if c>B:return -1
  den=sum(Q)+100000*(n-1)
  ratio=(sum(Q)+sum(G[i][j] for i,j in zip(p,p[1:])))/den if den else 1.
  return 100*ratio*math.exp(-c/B-.000002*sum(R[i][j] for i,j in zip(p,p[1:])))
 def decimal(x):return ('%.3f'%(x*.001)).rstrip('0').rstrip('.')
 rows=[[n,L,B]]+[[decimal(Q[i]),length[i],a[i],b[i]]for i in range(n)]
 rows+=[[decimal(x)for x in row] for row in G+R]+[[len(dag)]]+[[i+1,j+1] for i,j in dag+window]
 src=root/('%02d.in'%t);out=src.with_suffix('.out')
 src.write_text('\n'.join(' \t'.join(map(str,row)) for row in rows)+'\n')
 with src.open() as f,out.open('w') as o:sp.run(['bin/relay/release'],stdin=f,stdout=o,check=True,env=dict(os.environ,ROUTE_TL='.4'))
 best=max(assess(p) for p in permutations(ids))
 score=sp.check_output(['bin/scorer',src,out],text=True);x=float(score.split()[-1])
 assert 'valid: yes'in score and abs(best-x)<1.e-8,(t,best,x)
print('80 valid, 80 optimal on exhaustive n=1..8 instances')
