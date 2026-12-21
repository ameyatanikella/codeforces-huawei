from pathlib import Path
from collections import Counter
import statistics as st, csv
def counts():
 for p in sorted(Path('dev').glob('*/*.in')):
  a=[]
  for k in range(201,205):
   b=list(map(int,Path('solutions/'+p.stem+'_'+str(k)).read_text().split()))
   for l,x in enumerate(a):
    y,z=[dict(zip([0]+w,w+[0])) for w in [x,b]]
    rev={z[i]:i for i in range(len(z))}
    todo={i for i in range(len(y)) if y[i]!=z[i]}
    sizes=[]
    while todo:
     j=next(iter(todo));c=0
     while j in todo:todo.remove(j);j=rev[y[j]];c+=1
     sizes.append(c)
    yield p.stem,201+l,k,sum(m*(m-2) for m in sizes)*(1<<(len(sizes)-1))
   a.append(b)
if __name__=='__main__':
 for fam in ['h','f','']:
  d=[r[3] for r in counts() if r[0].startswith(fam)]
  print(fam,len(d),min(d),st.median(d),sum(d),max(d))
