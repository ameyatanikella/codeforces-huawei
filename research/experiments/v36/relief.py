"""Heterogeneous families for sensitivity checks. No access to scores or solvers."""
from pathlib import Path
import csv,sys,os,concurrent.futures as cf,random,math
groups='open currency patch block volatile narrow tracks dual cliff source'.split()
def make(arg):
 name,seed,t,k=arg
 r=random.Random(1241003*seed+t*66821+k*57)
 n=[312,384,430,480,500,500][k%6]
 case=f'{name}_{t*100+k:03}_N{n}'
 root=Path(os.environ['D'])/name;root.mkdir(exist_ok=True)
 h=list(range(n));r.shuffle(h)
 # Cost ranges between nearly homogeneous and dominated by sparse extremes.
 broad=t in [1,4,8]
 def amount(limit):
  return 1+int((limit-1)*r.random()**(5.7 if broad else 1.1))
 O=[amount(45000)for _ in h];P=[amount(9600)for _ in h];F=[amount(9600)for _ in h]
 if t in [3,7]:O=[3*x+r.randint(0,2500)for x in P]
 if t in [5,8]:h.sort(key=lambda a:math.log(O[a]/P[a])+r.gauss(0,.5))
 if t in [4,9]:h.sort(key=lambda a:math.log(O[a]/P[a])+r.gauss(0,2))
 L=r.randint(0,200000)
 def cost(path):
  ex=L;y=0
  for v in path:y+=ex*P[v]+O[v]*F[v];ex+=O[v]
  return y
 slack=([1.15,1.7,1.12,1.02,1.025,1.06,1.10,1.4,1.001,1.08][t])*(1+.045*(k%3))
 B=int(cost(h)*slack);assert B>0 and B<=10**15
 s=[0]*n
 for i,v in enumerate(h):s[v]=i
 out=[f'{n} {L} {B}']+[f'{r.randrange(100001)/1000:.3f} {O[v]} {P[v]} {F[v]}'for v in range(n)]
 W=[1,.8,.65,.6,.8,.055,.9,.35,.65,.48][t]
 sides=[(1,n)if t==0 or (t in [1,3,4]and k%3==2)else (max(1,i+1-r.randint(0,int(W*n))),min(n,i+1+r.randint(0,int(W*n))))for i in s]
 if t in [2,5,6,8]:
  for v in r.sample(h,n//20):
   i=s[v];sides[v]=(max(1,i+1-r.randint(0,4)),min(n,i+1+r.randint(0,4)))
 m=min(5000,n*([0,0,1,2,3,4,6,0,1,2][t]+(1 if k%3==2 and t in [2,3,8]else 0)))
 arcs=set()
 while len(arcs)<m:
  if t in (2,6,9):
   i=r.randrange(n-1);j=r.randint(i+1,min(n-1,i+n//8))
  else:i,j=sorted(r.sample(range(n),2))
  arcs.add((h[i]+1,h[j]+1))
 role=[r.random()for _ in h];x=[r.random()for _ in h];tag=[r.randrange(10)for _ in h]
 currency=[(O[u]/45000-P[u]/9600)for u in range(n)]
 noise=[r.random()for _ in h]
 risks=[]
 for i in range(n):
  gv=[];rv=[]
  for j in range(n):
   if i==j:gv.append('0');rv.append('0');continue
   u=r.random();v=r.random()
   if t==0:g=u;e=v
   elif t==1:g=u**3;e=v*(.1+.9*noise[i])
   elif t==2:
    same=tag[i]==tag[j];g=.27*u+.73*(u**.25 if same else .14*u);e=v
   elif t==3:
    g=.35*u+.65*(1 if (tag[i]+1)%10==tag[j] else u*.5);e=v*.6+.4*x[j]
   elif t==4:g=u**2;e=1-u if v<.15 else v
   elif t==5:g=u;e=v
   elif t==6:
    g=.4*u+.6*(1-abs(x[i]-role[j]));e=.6*v+.4*abs(x[j]-role[i])
   elif t==7:
    g=.5*u+.5*(1-abs(role[i]-role[j]));e=.7*g+.3*v
   elif t==8:
    g=.55*u+.45*(.5+.25*(currency[i]-currency[j]));e=v
   else:
    g=u**3 if u<.95 else .97+.03*noise[i];e=v if v>.07 else .015*role[j]
   gv.append(f'{100*g:.3f}');rv.append(f'{e:.3f}')
  out.append(' '.join(gv));risks.append(' '.join(rv))
 out+=risks+[str(m)]+['%d %d'%z for z in sorted(arcs)]+['%d %d'%z for z in sides]
 (root/(case+'.in')).write_text('\n'.join(out)+'\n')
 return [case,groups[t],n,seed,k,W,slack,m,cost(h),B]
if __name__=='__main__':
 name,seed,R=sys.argv[1:]
 with cf.ProcessPoolExecutor(6)as pool,open(name+'.meta','w')as f:
  w=csv.writer(f);w.writerow('file family N seed number win slack edges cost budget'.split())
  for row in pool.map(make,[(name,int(seed),t,k)for t in range(len(groups))for k in range(int(R))]):w.writerow(row)
