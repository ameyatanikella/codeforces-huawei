import csv,math,statistics as st,sys,bisect
from pathlib import Path
from collections import Counter,defaultdict
d=Path(__file__).parent
def lcs(x,y):
 n=len(x)
 pos={v:i for i,v in enumerate(x)}
 t=[];g=[];par=[]
 for k,v in enumerate(y):
  a=pos[v];j=bisect.bisect_left(t,a)
  par.append(g[j-1]if j else -1)
  if j>=len(t):t.append(a);g.append(k)
  else:t[j]=a;g[j]=k
 a=b=n;k=g[-1];pairs=[];src={};pr=list(range(len(t)+1))
 while 1:
  u=pos[y[k]] if k>=0 else -1
  i=len(pairs)
  pairs.append((x[u+1:a],y[k+1:b]))
  for v in x[u+1:a]:src[v]=i
  if k<0:break
  a=u;b=k;k=par[k]
 def root(j):
  while j!=pr[j]:j=pr[j]
  return j
 for j,(p,q)in enumerate(pairs):
  for v in q:pr[root(j)]=root(src[v])
 c=Counter(root(j) for j in src.values())
 links=len(set(zip(x,x[1:])).intersection(zip(y,y[1:])))
 return [n,links/n,len(t)/n,len(c),max(c.values(),default=0)/n,sum(k for k in c.values() if k>=3 and k<=n*.15)/n]
for t in sys.argv[1:]:
 dic=defaultdict(dict)
 for rec in csv.DictReader((d/(t+'.csv')).open()):
  if rec['name'] not in ('rook_min','spinnaker','spinnaker:r','swift_min','finch_min','spinnaker@8'):continue
  dic[rec['case']][rec['name']]=list(map(int,(Path('bin/sparrow')/t/(rec['case']+'_'+rec['name']+'.out')).read_text().split()))
 for a in ['rook_min','spinnaker:r','swift_min','spinnaker@8']:
  sample=[lcs(r['spinnaker'],r[a]) for r in dic.values() if a in r and 'spinnaker' in r]
  if sample:print(t,a,len(sample),*[round(st.mean(x),3)for x in zip(*sample)])
