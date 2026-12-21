import sys,statistics as st,csv,math,collections as co
for name in sys.argv[1:2]:
 r=co.defaultdict(dict)
 for x in csv.DictReader(open(name+'.csv')):r[x['file']][x['arm']]=x
 arms=sys.argv[2:]or [a for a in next(iter(r.values()))if a[0]!='v' or a[1].isalpha()]
 f=co.defaultdict(list)
 for k,y in r.items():
  if 'v27b' not in y:continue
  x=y['v27b']
  for a in arms:
   if a not in y:continue
   z=y[a];t=float(z['points']);q=float(x['points']);d=t-q
   w=d/math.log1p(d/q)if d and t*q>0 else q
   c=w*(int(x['cost'])-int(z['cost']))/float(z['B']);e=.002*w*(float(x['E'])-float(z['E']))
   f[k.split('_')[1] if '_N' in k else k.split('_')[0],a].append([d,d-e-c,c,e])
 print('d G C E',*arms)
 for k in sorted(set(k for k,a in f)):
  print(k,' '.join(' '.join('%+.3f'%st.mean(x)for x in zip(*f[k,a]))for a in arms))
