import csv,sys,math,statistics as st
from collections import defaultdict,Counter
from pathlib import Path
root=Path('bin/cf_local/runs')/sys.argv[1]
r=defaultdict(dict);stat=defaultdict(list)
for x in csv.DictReader((root/'scores.csv').open()):
 f=x['file'];a=x['arm'];status=x['status'];assert status=='OK',x
 r[f][a]=float(x['points'])
 p=root/(f+'_'+a+'.err')
 if p.is_file():
  lines=[j for j in p.read_text().splitlines() if j.startswith('stats ')]
  if lines:
   u=list(map(float,lines[0].split()[1:]))
   z=next((float(j.split()[-1])for j in p.read_text().splitlines() if j.startswith('archive ')),0.)
   stat[a].append([*u,z])
for a,tables in stat.items():
 print(a,len(tables))
 tab=list(zip(*tables))
 for i,name in enumerate(('parents','children','survived','patches','slowest_parent','parent_best','reassign','improved','matcher_time','constructed','score','moves','reconstruction')):
  if max(tab[i])!=0: print(name,'mean, median, max',*[round(z,5)for z in (st.mean(tab[i]),st.median(tab[i]),max(tab[i]))])
 print('mean gain after initial phase',round(st.mean(x[10]-max(x[5],x[9])for x in tables),6))
 keys=[k for k,v in r.items()if a in v and 'v38_original'in v and 'repeat38'in v]
 d=defaultdict(list)
 for f in keys:d[f[:3]].append(r[f][a]-.5*(r[f]['v38_original']+r[f]['repeat38']))
 print('profile averages',[(f,round(st.mean(z),3)) for f,z in sorted(d.items(),key=lambda x:st.mean(x[1]))][:10])
if len(r)==100:
 print('selector among fresh solvers',round(st.mean(max(z[a]for a in stat)-.5*(z['v38_original']+z['repeat38']) for z in r.values())*25,6))
