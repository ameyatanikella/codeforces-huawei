"""Cluster sign-flip screen. Keep a common control and joint sign per
independently generated family so the many variant contrasts are not
assumed independent. The symmetry test is a screening diagnostic only."""
from paired import *
import random
def check(tags,prefix,base,n=1200):
 obj=stack(tags,base)
 arms=sorted(set.intersection(*[set(v)for v in obj.values()]))
 arms=[a for a in arms if a.startswith(prefix+':')and a!=base]
 if not arms:raise ValueError('No complete arm')
 by=defaultdict(list)
 for (p,k),v in obj.items():
  by[p,k[:3]].append([25*(v[a]-v[base]) for a in arms])
 rows=[list(map(st.mean,zip(*v)))for v in by.values()]
 x=list(zip(*rows))
 def scaled(v):return sum(v)/max(1e-9,math.sqrt(sum(y*y for y in v)))
 best=max(range(len(x)),key=lambda i:scaled(x[i]))
 m=scaled(x[best]);r=random.Random(235992)
 den=[max(1e-9,math.sqrt(sum(y*y for y in z)))for z in x]
 hits=0
 for _ in range(n):
  pos=[r.getrandbits(1)for j in rows]
  if any(sum(y if i else -y for y,i in zip(z,pos))>m*norm-1.e-9 for z,norm in zip(x,den)):hits+=1
 print('%s vs %s: %d variants, %d families; best %s %+.3f SE %.3f z %.2f adjusted p %.3f'%(prefix,base,len(arms),len(rows),arms[best],st.mean(x[best]),st.stdev(x[best])/len(rows)**.5,m,(hits+1)/(n+1)))
if __name__=='__main__':check(sys.argv[3:],sys.argv[1],sys.argv[2])
