"""Compare both joint-order DPs with independent exhaustive enumeration."""
from build import *
import random,itertools,math
def test(seed):
 r=random.Random(seed);n=r.randint(3,9)
 a=r.sample(range(n),n);b=r.sample(range(n),n)
 odds=[r.randint(1,14) for _ in a];prices=[r.randint(1,11) for _ in a]
 risk=[[r.randint(0,1000)/1000 if i!=j else 0. for j in range(n)]for i in range(n)]
 lo=[min(a.index(i),b.index(i)) for i in range(n)]
 hi=[max(a.index(i),b.index(i)) for i in range(n)]
 if seed%2:lo=[0]*n;hi=[n-1]*n
 pairs=[(u,v)for u,v in itertools.permutations(a,2)if a.index(u)<a.index(v)and b.index(u)<b.index(v)]
 stick=[(x,y)for x,y in zip(a,a[1:]) if b.index(x)+1==b.index(y)]
 def pt(p):
  c=0;o=100
  for v in p:c+=o*prices[v]+odds[v];o+=odds[v]
  e=sum(risk[u][v]for u,v in zip(p,p[1:]))
  return 100*(42*n+33*(n-1))/(42*n+100*(n-1))*math.exp(-c/50000-.002*e)
 best=max(pt(a),pt(b));large=small=best
 def check(p,eligible):
  nonlocal large,small
  if not eligible:
   val=pt(p);large=max(val,large)
   if all(p.index(u)+1==p.index(v)for u,v in stick):small=max(val,small)
   return
  for z in eligible:
   if lo[z]<=len(p)<=hi[z] and not any(v==z and u in eligible for u,v in pairs):check(p+[z],eligible-{z})
 check([],set(a))
 text=[f'{n} 100 50000']+[f'42 {o} {p} 1' for o,p in zip(odds,prices)]
 for i in range(n):text+=[' '.join('33' if i!=j else '0'for j in range(n))]
 text+=[' '.join(map(str,k))for k in risk]+['0']+[f'{x+1} {y+1}'for x,y in zip(lo,hi)]
 env=dict(os.environ)
 for label,v in [('FIRST',a),('SECOND',b)]:
  p=B/('quorum'+label+'.out');p.write_text(' '.join(str(t+1)for t in v)+'\n');env[label]=str(p)
 t=sp.run([B/'jointprobe'],input='\n'.join(text)+'\n',capture_output=True,text=True,check=True,env=env)
 q=list(map(float,t.stdout.split()))
 assert abs(q[0]-best)<1e-7 and abs(q[7]+best-small)<1e-7 and abs(q[13]+best-large)<1e-7,(seed,q,best,small,large)
if __name__=='__main__':
 for i in range(100):test(i+726818)
 print('100 exact checks for each of two joint-order variants')
