from pathlib import Path
import itertools,collections
data=[]
for p in sorted(Path('dev').glob('*/*.in')):
 a=[]
 for k in range(201,205):
  b=list(map(int,Path('solutions/'+p.stem+'_'+str(k)).read_text().split()))
  for x in a:
   inv={v:i for i,v in enumerate(x)}
   for mode in ['slot','edge']:
    y,z=x,b
    if mode=='edge':
     y,z=[dict(zip([0]+w,w+[0])) for w in [x,b]]
    rev={z[i]:i for i in range(len(z))}
    todo={i for i in range(len(y)) if y[i]!=z[i]}
    c=0
    while todo:
     j=next(iter(todo));c+=1
     while j in todo:todo.remove(j);j=rev[y[j]]
    data.append((c,mode,p.stem))
  a.append(b)
for mode in ['slot','edge']:
 vals=[item for item in data if item[1]==mode]
 print(mode,collections.Counter(v[0] for v in vals),max(vals),sum(2**v[0] for v in vals))
