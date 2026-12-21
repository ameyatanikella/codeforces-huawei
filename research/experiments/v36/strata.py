from pathlib import Path
import os,sys,csv,statistics as st,collections as co
root=Path(os.environ['D'])
env=sys.argv[1]
folder=root/env
label=sys.argv[2] if len(sys.argv)>2 else 'trellis'
d=co.defaultdict(dict)
for row in csv.DictReader(open(env+'.csv')):
 d[row['file']][row['arm']]=float(row['points'])
stat=co.defaultdict(list)
for k,D in d.items():
 for a,z in D.items():
  if not a.startswith(label)or 'v27b' not in D:continue
  log=(folder/(k+'_'+a+'.err')).read_text().splitlines()
  t=next((list(map(float,l.split()[1:]))for l in log if l.startswith('NET ')),[0,0,0,0,0,z,z,0])
  u=next((list(map(float,l.split()[1:]))for l in log if l.startswith('SCAN ')),[0,0,0,t[6],t[6]])
  avg=st.mean(q for l,q in D.items() if l.startswith('v27b'))
  stat[(a,k.split('_')[1])].append([t[5]-avg,t[6]-t[5],u[4]-u[3],z-u[4],z-avg,t[1]*.001,t[2]*.001,t[7]*1e3])
for a in sorted(set(q[0]for q in stat)):
 print(a,'pre,trellis,beam,rest,net,nset K,edges K,time ms')
 res=[]
 for (q,k),v in sorted(stat.items()):
  if q!=a:continue
  r=[st.mean(x) for x in zip(*v)]
  res.extend(v)
  if os.getenv('SHORT'):continue
  print(k,*('%+.4f'%t for t in r[:5]),*('%.1f'%t for t in r[5:]))
 print(len(res),*[round(st.mean(x)*(25 if i<5 else 1),4)for i,x in enumerate(zip(*res))])
