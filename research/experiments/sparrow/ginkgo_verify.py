"""Separate repetition on last two panels from all-case estimates."""
from collections import defaultdict
import statistics as st,math,csv
from pathlib import Path
d=Path(__file__).parent
def read(n):
 x=defaultdict(list)
 for row in csv.DictReader((d/f'parts{n}.csv').open()):
  x[row['switch']].append(row)
 return x
def se(v):
 return st.mean(v),st.stdev(v)/math.sqrt(len(v))
def metric(rows,k):
 return se([float(r[k]) for r in rows])
def report():
 old=read(50);q=read(100)
 for k,v in q.items():
  assert len(v)==100 and old[k]==v[:50]
 def choose(group):
  return sorted(old,key=lambda k:-abs(st.mean(float(z[group])for z in old[k]))/st.stdev(float(z[group])for z in old[k]))[:4]
 print('Discovery mean, verification mean SE, overall mean SE     factorial and direct')
 for k in sorted(old,key=lambda k:-metric(old[k],'score')[0]):
  vals=[]
  for m in ['score','direct']:
   vals+=[metric(old[k],m)[0],*metric(q[k][50:],m),*metric(q[k],m)]
  print('%-18s'%k,*['%+.3f'%z for z in vals])
 for m in ['score','direct']:
  keys=choose(m);vals=[[(1 if metric(old[k],m)[0]>0 else -1)*float(r[m])for r in q[k][50:]]for k in keys]
  v,e=se(list(map(st.mean,zip(*vals))))
  print(m,','.join(keys),'mean signed transfer %+.4f SE %.4f'%(v,e))
if __name__=='__main__':report()
