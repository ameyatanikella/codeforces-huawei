import math,statistics as st,csv,os,collections as co,sys
from pathlib import Path
r=Path(os.environ['D'])
def read(rows):
 d=co.defaultdict(dict)
 for value in csv.DictReader(open(rows+'.csv')):
  if value['arm'].startswith('v27b'):
   d[value['file']][value['arm']]=float(value['points'])
 return d
u=read('seeds');d=read('limit')
print('T   8mean  8max    2s    5s   13s   36s   W-L vs best(8),#nontrivial,largest, arcs diff')
out=[]
for k in d:
 if len(d[k])<4:continue
 v=sorted(d[k],key=lambda x:float(x.split('=')[-1]) if '=' in x else 0)
 a=[int(x)for x in (r/'limit'/(k+'_v27b.out')).read_text().split()]
 b=[int(x)for x in (r/'limit'/(k+'_'+v[-1]+'.out')).read_text().split()]
 n=len(a);a=[0]+a+[0];b=[0]+b+[0];f={j:i for i,j in zip(a,a[1:])};g={x:f[y] for x,y in zip(b,b[1:])}
 cc=[]
 while g:
  j=next(iter(g));i=0
  while j in g:i+=1;j=g.pop(j)
  if i>1:cc.append(i)
 row=[st.mean(u[k].values()),max(u[k].values())]+[d[k][x]for x in v]
 print(k[7:9],*[round(v,4)for v in row],round(row[-1]-row[1],4),len(cc),max(cc,default=0),sum(cc))
 out.append(row)
print('sum',*[round(sum(x),5) for x in zip(*out)])
