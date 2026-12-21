from pathlib import Path
import os,sys,csv,statistics as st,math,collections as co
root=Path(os.environ['D'])
data=co.defaultdict(dict)
for n in sys.argv[1:]:
 for r in csv.DictReader(open(n+'.csv')):
  if int(r['file'].split('_N')[1])<200:continue
  a,k=r['arm'],r['file']
  e=root/n/(k+'_'+a+'.err')
  for s in e.read_text().splitlines():
   if not s.startswith('LOOP '):continue
   it,ok,c,z,h,T=map(float,s.split()[1:])
   if c and T and h:data[a][(n,k)]=[it/T,c/T,z/T,h/T,z/c,h/c,z,T]
print('pct vs adjusted at N>=200 | itps roots/s entries/s closures/s calls/root hit/root total_entries walk_time')
for a,p in sorted(data.items()):
 u=data['adjusted'];ix=u.keys()&p.keys()
 if ix:print(a,len(ix),*[round(100*math.expm1(st.mean(math.log(p[k][j]/u[k][j])for k in ix)),2)for j in range(8)])
