import csv,statistics as st,sys,os,collections as co,json,math
from pathlib import Path
root=Path(os.environ['D'])
sets=sys.argv[1:]
p=co.defaultdict(list)
for g in sets:
 rows=co.defaultdict(dict)
 for r in csv.DictReader(open(g+'.csv')):
  rows[r['file']][r['arm']]=r
 for k,v in rows.items():
  n=int(k.split('_N')[1])
  t=int(k.split('_')[1])
  z=v['rapid'];q=v['v27b'];f=float(q['points']);e=float(z['points'])
  a=list(map(float,(root/g/(k+'_rapid.err')).read_text().split()[1:])) if n>=50 else [0]*5
  c=[float(x['points'])for b,x in v.items()if b.split(':')[0]=='v27b']
  pin=root/k.split('_')[0]/(k+'.in')
  with pin.open() as file:
   for i in range(1+3*n):next(file)
   m=int(next(file))
   for i in range(m):next(file)
   windows=[tuple(map(int,r.split())) for r in file if r.strip()]
  ratio=sum((h-l+1)/(n*n)for l,h in windows)
  gain=e-st.mean(c);extra=a[-1]-a[-2]
  p[t].append([n,m/n,ratio,gain,extra,gain-extra,1e-6*a[1],a[2],e-f,e-f-extra])
print('i N arc win net excess seed visits won (net,seed vs single ctrl)')
for k,v in sorted(p.items()):
 print(k,*[round(st.mean(z),3)for z in zip(*v)])
print('sum',*[round(sum(st.mean(row) for row in term),3)for term in zip(*(list(zip(*v))for v in p.values()))])
