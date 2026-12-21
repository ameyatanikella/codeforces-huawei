from collections import defaultdict
import sys,csv
for f in sys.argv[1:]:
 d=defaultdict(lambda:[[0,0,0] for i in range(5)])
 for x in csv.DictReader(open(f)):
  if not x['log'] or x['arm']!='lab:K=0':continue
  for a in ['all',x['family']]:
   for z,w in zip(d[a],x['log'].split()):
    for k,c in enumerate(w.split('/')):z[k]+=int(c)
 for a,L in d.items():print(a,*['%d/%.1f/%.1f'%(n,i*100/n,h*100/n) if n else '-' for i,h,n in L])
