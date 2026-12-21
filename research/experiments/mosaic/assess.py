import csv,statistics as st,math
from pathlib import Path
from collections import defaultdict
r=Path('bin/cf_local/runs')
a=defaultdict(list)
for d in r.iterdir():
 if not (d/'scores.csv').exists():continue
 for row in csv.DictReader((d/'scores.csv').open()):
  if row['arm'] not in ['v38_original','repeat38','v38_rep'] or row['status']!='OK':continue
  f=Path('bin/cf_local/cases/s1217a')/(row['file']+'.in')
  if not f.exists():continue
  a[row['input_sha']].append((float(row['points']),d/(row['file']+'_'+row['arm']+'.out'),float(row['cost'])/float(row['B']),float(row['E'])))
from hashlib import sha256
M=st.mean
profiles=defaultdict(list)
for f in sorted(Path('bin/cf_local/cases/s1217a').glob('p*.in')):
 b=a[sha256(f.read_bytes()).hexdigest()]
 p=f.name[:3]
 frag=f.read_text().split();n=int(frag[0]);i=3+4*n+2*n*n;m=int(frag[i])
 win=list(map(int,frag[i+1+m*2:]))
 sol=[list(map(int,q[1].read_text().split()))for q in b if q[1].exists()]
 arcs=[set(zip(q,q[1:]))for q in sol]
 dis=[(n-1-len(x&y))/(n-1)for j,x in enumerate(arcs)for y in arcs[:j]]
 orders=[[0]*(n+1)for _ in sol]
 for t,q in zip(orders,sol):
  for j,v in enumerate(q):t[v]=j
 disps=[st.stdev(s)for s in zip(*orders)]
 tight=M([(win[2*v-1]-k-1<=2 or k+1-win[2*v-2]<=2)for k,v in enumerate(sol[0])])
 profiles[p].append([n,m,round(M(win[1::2])-M(win[::2])),len(b),M(x[0] for x in b),max(x[0]for x in b)-M(x[0]for x in b),M(dis),M(disps),tight,M(x[2] for x in b),st.stdev(x[2] for x in b)*M(x[0]for x in b)])
print('p   N   arc    w  k   avg    best   diff  disp  tight   c/B    c_sd')
for p,z in profiles.items():print(p,'%3d %4d %3d %2d %6.2f %+.4f %.3f %5.1f %.3f %.4f %.4f'%tuple(M(x) for x in zip(*z)))
print('best over all controls',sum(M(t[5] for t in z) for z in profiles.values()))
