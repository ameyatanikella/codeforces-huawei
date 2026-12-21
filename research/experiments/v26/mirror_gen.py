import math,random,sys,os,concurrent.futures as cf
from pathlib import Path
def generate(tag):
 kind,k,step=tag
 N=[320,400,500,475,450,500,380,500][k%8];r=random.Random(475021+step*732525+k*9949+1061*kind)
 root=Path(os.environ['BINDIR'])/'direct'
 root.mkdir(exist_ok=True,parents=True)
 name=root/f'g{kind}_{k}.in'
 h=list(range(N));r.shuffle(h)
 if kind==0:
  O=[r.randint(0,9000)for _ in h];P=[r.randint(1,3000) for _ in h]
 elif kind==1:
  O=[r.randint(600,1400)for _ in h];P=[r.randint(400,1800)for _ in h]
 else:
  O=[min(50000,int(r.lognormvariate(7,.5+(.35 if k%2 else 0))))for _ in h]
  P=[max(1,int(10000*r.random()**(1 if k%2 else 2)))for _ in h]
 if kind==3:
  key=[math.log((O[i]+1)/P[i])+r.gauss(0,1.1)for i in h];h.sort(key=lambda i:key[i])
 z=[r.randint(1,1000) for _ in h]
 L=r.randint(1000,145000)
 O=[max(1,min(x,10000))for x in O]
 L=1500;z=[L]*N
 ctx=L;C=0
 for i in h:C+=ctx*P[i]+z[i]*O[i];ctx+=O[i]
 B=int(C*([1.13,1.35,1.8,1.48][k%4] if kind!=3 else 1.012))
 G=[r.randrange(12) for _ in h];Y=[r.random()for _ in h]
 M=min(N*([0,1,2,6][k%4]if kind!=3 else [1,4,8][k%3]),5000)
 W=N if kind in (0,1) and k%2==0 else int(N*(.2+.18*(k%4)))
 win=[None]*N
 for t,i in enumerate(h):
  win[i]=(max(1,t+1-r.randint(1,W)),min(N,t+1+r.randint(1,W))) if W<N else (1,N)
 edges=set()
 while len(edges)<M:
  a=r.randrange(N-1);b=r.randint(a+1,min(N-1,a+(65 if k%2 else N)))
  edges.add((h[a]+1,h[b]+1))
 out=[f'{N} {L} {B}']+[f'{r.randint(0,100)} {O[i]} {P[i]} {z[i]}' for i in range(N)]
 sr=[];rr=[]
 for i in range(N):
  g=[];q=[]
  for j in range(N):
   a=r.random();b=r.random()
   if kind==1:
    a=.45*a+.48;b=b*b if k%2 else .62*b+.38*a
   if kind==2:
    turn=(G[j]-G[i])%12
    a=.38*a+.62*(1 if turn==1 else .65 if turn in (0,2) else .1)
    b=b*.45+.55*(1-abs(Y[i]-Y[j]))
   if kind==3:a=a**(1+k%3)
   if kind==4:
    a=(a*.60+.4*(1-abs(Y[i]-Y[j])))
    b=b*.75+.25*(1-a)
   g.append(f'{100*a:.3f}' if i!=j else '0')
   q.append(f'{b:.3f}' if i!=j else '0')
  sr.append(' '.join(g));rr.append(' '.join(q))
 out+=sr+rr+[str(M)]+['%d %d'%e for e in sorted(edges)]+['%d %d'%w for w in win]
 name.write_text('\n'.join(out)+'\n')
 root=root.parent/'mirror'
 root.mkdir(exist_ok=True,parents=True)
 out2=out[:1]+[f"{v.split()[0]} {P[i]} {O[i]} {L}" for i,v in enumerate(out[1:N+1])]
 for m in [sr,rr]:out2.extend(' '.join(x)for x in zip(*(v.split()for v in m)))
 out2+=[str(M)]+[f'{b} {a}' for a,b in sorted(edges)]+[f'{N+1-b} {N+1-a}'for a,b in win]
 (root/name.name).write_text('\n'.join(out2)+'\n')
if __name__=='__main__':
 with cf.ProcessPoolExecutor(min(int(os.environ.get('WORKERS',7)),7)) as pool:list(pool.map(generate,[(i,k,int(sys.argv[1]))for i in range(5)for k in range(int(sys.argv[2]))]))
