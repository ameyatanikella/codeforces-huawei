"""Controlled cost, gain and risk stress tests with a feasible witness and no planted links."""
import os,sys,math,random,concurrent.futures as cf
from pathlib import Path
def make(tag):
 family,k,seed=tag
 rng=random.Random(seed+12551*k+1541*family);n=[210,333,405,455,500,500][k%6]
 root=Path(os.environ.get('BINDIR','/tmp/ic26'))/('axes%d'%seed)/['budget','ties','gain','hazard','roles'][family]
 root.mkdir(parents=True,exist_ok=True)
 order=list(range(n));rng.shuffle(order)
 O=[rng.randint(0,49000) for i in order];p=[1+rng.randrange(9800) for i in order]
 if family==0:
  w=[math.log((o+1)/q)+rng.gauss(0,.12+.15*(k%3))for o,q in zip(O,p)];order.sort(key=w.__getitem__)
 elif family in [1,2,3]:
  p=[rng.randint(1000,3000) for i in order];O=[3*v for v in p]
 L=rng.randint(1000,190000);cost=0;t=L
 for i in order:cost+=p[i]*t+250*O[i];t+=O[i]
 B=int(cost*([1.00001,1.02,1.5,1.4,1.15][family]))
 hi=[max(2,int(n*v)) for v in [.15,.33,.65,1.,1.3,1.7]]
 win=[None]*n
 for j,i in enumerate(order):
  w=hi[k%6];win[i]=(1,n) if k%6>=4 else (max(1,j+1-rng.randint(1,w)),min(n,j+1+rng.randint(1,w)))
 ar=set();m=min(5000,n*[3,1,2,4,1,0][k%6])
 while len(ar)<m:
  x,y=sorted(rng.sample(range(n),2));ar.add((order[x]+1,order[y]+1))
 role=[rng.random() for _ in order];role2=[rng.random()for _ in order]
 lines=[f'{n} {L} {B}']+[f'{rng.randint(0,100)} {O[i]} {p[i]} 250' for i in range(n)]
 risk=[]
 for i in range(n):
  gs=[];es=[]
  for j in range(n):
   g=rng.random();e=rng.random()
   if family==1:g=round(g*4)*.25;e=round(e*4)*.25
   if family==2:e=.15
   if family==3:g=.64
   if family==4:
    g=.10*g+.90*(1-abs(role[i]-role2[j]));e=.25*e+.75*abs(role[j]-role2[i])
   gs.append(f'{g*100:.3f}'if i!=j else '0');es.append(f'{e:.3f}' if i!=j else '0')
  lines.append(' '.join(gs));risk.append(' '.join(es))
 lines+=risk+[str(m)]+['%d %d'%x for x in sorted(ar)]+['%d %d'%x for x in win]
 (root/f'a{family}_{k}.in').write_text('\n'.join(lines)+'\n')
if __name__=='__main__':
 with cf.ProcessPoolExecutor(min(7,int(os.environ.get('WORKERS',7)))) as pool:list(pool.map(make,[(j,k,int(sys.argv[1]))for j in range(5)for k in range(int(sys.argv[2]))]))
