import os,sys,collections as co,csv,statistics as st,math
from pathlib import Path
from orbitparams import names
base=Path(os.environ['D'])
rows=co.defaultdict(dict)
for r in csv.DictReader(open(sys.argv[1]+'.csv')):
 rows[r['file']][r['arm']]=r
for label in ['model','shift','axes']:
 def fit(k):return 'model' if '_N' in k else 'shift' if k.startswith('g')else 'axes'
 d={k:r for k,r in rows.items()if fit(k)==label and len(r)==max(map(len,rows.values()))}
 if not d:continue
 arms=['v20','v27b','stages','vstar','orbit:GRID='+'1'*len(names)]
 print(label,len(d),'delta, quality, token, risk, wins, losses, ties')
 for a in arms:
  vals=[]
  for k,x in d.items():
   v=x['v27b'];u=x[a];q=float(v['points']);w=float(u['points']);z=w-q
   c=z/math.log1p(z/q) if w*q and z else q
   t=(int(v['cost'])-int(u['cost']))*c/float(v['B']);e=.002*c*(float(v['E'])-float(u['E']))
   vals.append([z,z-t-e,t,e])
  print(a.split(':')[0],*[round(25*st.mean(x),4)for x in zip(*vals)],*[sum((z[0]>0)-(z[0]<0)==y for z in vals)for y in [1,-1,0]])
