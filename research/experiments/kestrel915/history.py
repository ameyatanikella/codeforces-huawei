from pathlib import Path
import csv,statistics as st,collections
d=Path('research/experiments/sparrow')
solvers=['kagu_min','kagu_min:r','dunlin_min','dunlin_min:r','v38_original','v38_original:r','v36d','seriema_min','spoonbill_min','falcon_min']
x=collections.defaultdict(list)
tags=[]
for p in sorted(d.glob('*.csv')):
 if not 9000<p.stat().st_size<2500000:continue
 with p.open()as f:
  r=csv.DictReader(f)
  if not r.fieldnames or r.fieldnames[:4]!=['case','name','points','time']:continue
  a=collections.defaultdict(dict)
  for row in r:
   k=row['name']
   if k in solvers and 1.50<float(row['time'])<2.30 and float(row['points'])>0:a[row['case']][k]=float(row['points'])
  if len(a)<24 or not all(k in next(iter(a.values()))for k in solvers[:4]):continue
  tags.append(p.stem)
  for c,q in a.items():
   if not all(k in q for k in solvers[:4]):continue
   x[c].append(q)
print(len(x),len(tags),sum(map(len,x.values())))
for k in solvers[1:]+['dunlin','variance']:
 z=[]
 for c,rows in x.items():
  v=[]
  for r in rows:
   if k not in r and k not in ('dunlin','variance'):continue
   u,w,a,b=(r[i] for i in solvers[:4])
   if k=='variance':v.append(abs(a-b)-abs(u-w))
   elif k=='dunlin':v.append((a+b-u-w)/2)
   elif k=='kagu_min:r':v.append(w-u)
   else:v.append(r[k]-(u+w)/2)
  if v:z.append(st.mean(v)*25)
 if len(z)>2:print(k,len(z),round(st.mean(z),4),round(st.stdev(z)/len(z)**.5,4),sum(q>1e-6 for q in z),sum(q<-1e-6 for q in z))
