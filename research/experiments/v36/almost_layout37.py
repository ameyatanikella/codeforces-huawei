"""Quantify order displacements with respect to a single strong reference."""
from collections import defaultdict
from itertools import groupby
import csv
from pathlib import Path
from support120 import support
def measured(p):
 lo=min(p)
 v=[x-lo for x in p]
 starts=[next(it)[1]for d,it in groupby(enumerate(v),lambda r:r[0]-r[1])]
 rank={x:i for i,x in enumerate(sorted(starts))}
 pieces=[rank[x] for x in starts]
 def stats(seq):
  delta=[0]*(len(seq)+1)
  for i,j in enumerate(seq):
   if i<j:delta[i]+=1;delta[j]-=1
  n=height=acc=0
  for f in delta:
   n+=f;acc+=n; height=max(height,n)
  assert n==0 and sum(abs(i-u)for i,u in enumerate(seq))==acc*2
  return height,max(abs(i-u)for i,u in enumerate(seq)),acc
 a,b,c=stats(v)
 f,g,h=stats(pieces)
 used=[0]*(len(v)+1);used[-1]=1
 mx=now=0
 for y in v:
  now+=int(not used[y-1])-(y+1<len(v)and used[y+1])
  used[y]=1;mx=max(mx,now)
 return dict(gaps=mx,agents=a,displace=b,area=c,blocks=f,jump=g,units=len(pieces),cross=h)
def run():
 scope={'measured':measured}
 exec(Path('support120.py').read_text().split('if __name__')[0].replace('a=support(p)','a={**support(p),**measured(p)}'),scope)
 data=list(scope['records']())
 with open('../v37/almost_layout.csv','w',newline='')as fp:
  w=csv.DictWriter(fp,list(data[0]));w.writeheader();w.writerows(data)
 for tag,rows in [('all',data),('short',[t for t in data if t['span']<=50]),('far',[t for t in data if t['travel']>32])]:
  total=sum(t['gain']for t in rows)
  print(tag,len(rows),round(total,4))
  for k in ('gaps','agents','blocks','displace','jump'):
   print(k,*[round(sum(r['gain']for r in rows if r[k]<=a)/total,4)for a in [1,2,3,4,6,8,10,12,16,24]])
if __name__=='__main__':run()
