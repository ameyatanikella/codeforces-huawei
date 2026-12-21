import csv,sys,collections
from pathlib import Path
d=Path('bin/sparrow')/sys.argv[1]
profile=sys.argv[2] if len(sys.argv)>2 else '0123'
m=collections.defaultdict(lambda:[0]*16)
count=0
for f in sorted(d.glob('*_motion.log')):
 if len(sys.argv)>3 and int(f.stem[1:3])not in list(map(int,sys.argv[3:])):continue
 count+=1
 for v in csv.reader(f.open()):
  if len(v)!=18 or v[0] not in profile:continue
  for j,x in enumerate(v[2:]):m[int(v[1])][j]+=float(x)
total=sum(b[1]for b in m.values())
print(count,'  hits    ms  work%   ns  join% chain% succ%   ok%  cancel% new%  long%   dist   uniq/t   long/t   kept score')
for arm,d in sorted(m.items()):
 a,b,c,l,h,p,z,r,f,w,k,q,u,o,v,y=d
 print('%6s'%('misc bath four fan fPrev quick qPrev lift other'.split()[arm]),'%4.0f %5.1f %5.1f %4.0f %5.1f %5.1f %5.1f %5.2f %5.1f %5.1f %5.1f %5.1f %7.2f %7.2f %5.1f %6.3f'%(a/count/1e3,b/count/1e6,b/total*100,b/max(a,1),c/max(1,a)*100,l/max(1,a)*100,h/max(1,l)*100,p/max(a,1)*100,o/max(p,1)*100,r/max(z,1)*100,q/max(k,1)*100,w/max(p,1),r*1.e6/max(b,1),q*1.e6/max(b,1),u/count,(v+y)*1.e-6/count))
