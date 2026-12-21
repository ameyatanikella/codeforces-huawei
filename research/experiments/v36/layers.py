import sys,os,collections as co,statistics as st,csv
from pathlib import Path
root=Path(os.environ['D']);rows=co.defaultdict(list)
for name in sys.argv[1:]:
 f=co.defaultdict(dict)
 for r in csv.DictReader(open(name+'.csv')):
  f[r['file']][r['arm']]=float(r['points'])
 n=max(map(len,f.values()))
 for k,v in f.items():
  if len(v)<n:continue
  ref=v['v27b'];ctrl=st.mean(x for a,x in v.items()if a.split(':')[0]=='v27b')
  for a,x in v.items():
   if a.startswith('v'):continue
   log=(root/name/(k+'_'+a+'.err')).read_text().splitlines()
   scan=[q for q in log if q.startswith('SCAN')]
   if scan:
    c,d,w,before,after=map(float,scan[0].split()[1:]);gain=after-before;extra=x-after
   else:gain=extra=c=w=d=0
   idx=k.split('_')[1]
   rows[a].append((idx,[x-ref,x-ctrl-gain-extra,gain,extra,x-ctrl,w,c,d/1e6]))
for a,v in rows.items():
 n=len(v)
 print(a,n,'delta,pre vs avg,beam,rest,net vs avg,wins per case,scans,Mnodes',*[round(st.mean(s)*(25 if i<5 else 1),4)for i,s in enumerate(zip(*(x[1]for x in v)))])
 if a=='fullhist':
  print('per panel')
  for i in range(0,n,25):
   if i+25>n:break
   print(i//25,*[round(sum(t),4)for t in list(zip(*[j[1] for j in v[i:i+25]]))[:5]],'wlt',*[sum((z[0]>1.e-8)-(z[0]<-1e-8)==h for k,z in v[i:i+25])for h in [1,-1,0]])
