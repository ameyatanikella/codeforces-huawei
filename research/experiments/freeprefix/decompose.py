from collections import defaultdict
from pathlib import Path
from statistics import mean
import sys,csv,math,re
root=Path('bin/freeprefix')/sys.argv[1]
a=defaultdict(dict)
for r in csv.DictReader((root/'scores.csv').open()):a[r['file']][r['arm']]=r
print('name profile   change    edges     tokens     risk   credit   trials')
for name in sorted(next(iter(a.values()))):
 if name in ['v38','repeat','v36d']:continue
 for p in ['p03','p10','p23']:
  m=[]
  for f,R in a.items():
   if not f.startswith(p) or not set(('v38','repeat',name))<=R.keys():continue
   def g(k):return [float(R[k][b]) for b in ('points','cost','risk')]
   z,c,r=g(name);diff=x=y=0
   for n in ['v38','repeat']:
    t,b,s=g(n);w=((t-z)/math.log(t/z) if t!=z else t)*.5
    diff+=(z-t)*.5;x+=w*(b-c);y+=w*.002*(s-r)
   log=(root/(name+'_'+f+'.log')).read_text()
   info=re.findall('trials (\\d+) mean ([.0-9]+)',log)
   tim,bal=info[0] if info else (0,0)
   m.append([diff,diff-x-y,x,y,float(bal),float(tim)/1e6])
  if m: print('%-8s %s   %+.5f  %+.5f  %+.5f  %+.5f    %.4f   %.2f'%(name,p,*map(mean,zip(*m))))
