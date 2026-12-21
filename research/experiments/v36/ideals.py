from diversity import *
import sys
def count(p,q,tie):
 ind={a:i for i,a in enumerate(q)};a=[ind[x]for x in p]
 if tie:a=[t for i,t in enumerate(a)if not i or a[i-1]+1!=t]
 m=len(a)
 ans=[];depth=[]
 for i,u in enumerate(a):
  ans.append(1+sum(z for z,v in zip(ans,a) if u<v));depth.append(1+max([z for z,v in zip(depth,a) if u<v]+[0]))
 return m,sum(ans)+1,max(depth)
for name in sys.argv[1:]:
 for k,z in summarize(name).items():
  if z[0][0]==z[1][0]:continue
  x=list(itertools.combinations(z,2))
  if name=='short':x=x[:5]
  stats=[count(p,q,True)for (_,p),(_,q)in x]
  baseline=[count(p,q,False)[1]for (_,p),(_,q)in x[:4]]
  print(name,k[7:9],*(round(st.median(f))for f in zip(*stats)),'max',max(a[1]for a in stats),'full',round(st.median(baseline)))
