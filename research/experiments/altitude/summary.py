import sys,csv,statistics as st,math
from pathlib import Path
from collections import defaultdict
root=Path('bin/altitude')/sys.argv[1]
r=defaultdict(dict)
for x in csv.DictReader((root/'scores.csv').open()):r[x['file']][x['arm']]=[float(x[t])for t in ('points','cost','risk')]
def compare(u,v):
 a,c,b=u;x,y,z=v
 k=(a-x)/math.log(a/x) if a!=x else a
 return a-x,(a-x)-(y-c)*k-.002*(z-b)*k,(y-c)*k,(z-b)*.002*k
for arm in sorted(next(iter(r.values()))):
 rows=[];maxp=0
 for f,a in r.items():
  if not(arm in a and 'v38'in a and 'repeat'in a):continue
  u=compare(a[arm],a['v38']);v=compare(a[arm],a['repeat'])
  d=[(x+y)*.5 for x,y in zip(u,v)]
  j=(root/(arm+'_'+f+'.log')).read_text().splitlines()
  ext=[]
  for ln in j:
   if ln.startswith('stats '):
    p=ln.split();maxp=max(maxp,float(p[5]))
    ext+=[float(p[2]),float(p[3]),float(p[7]),float(p[8]),float(p[11])-max(float(p[6]),float(p[10]))]
   if ln.startswith('archive '):ext.append(float(ln.split()[2]))
  rows.append([a[arm][0],*d,*ext])
 if len(rows)>1:
  k=25 if len(rows)>=25 else 1
  print(arm,len(rows),'score delta link bill risk',*[round(st.mean(q)*k,4)for q in list(zip(*rows))[:5]],'se',round(k*st.stdev(x[1]for x in rows)/len(rows)**.5,4),'top',round(maxp,4),'extra',*[round(st.mean(q),4)for q in list(zip(*rows))[5:]])
