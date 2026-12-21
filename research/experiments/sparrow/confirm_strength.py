"""Judge increments from independent local corroboration. Permutation
shuffles whole official totals among versions, leaving all comparisons
and the number of pairs involving each solver intact. Secondary use only.
"""
from confirm_pairs import *
def contribute(start,end,tags,exclude=(),trios=False):
 o=order0();names=list(o)[start:end];keys=[k for k in names if k not in exclude];n=len(keys)
 y=[o[k]for k in keys];a,b=shape(tags[::2],keys),shape(tags[1::2],keys)
 groups=[[i for i,k in enumerate(keys)if names.index(k)//3==q] for q in range(8)]if trios else [list(range(n))]
 print(start+1,end,'trios' if trios else 'all',*tags,*exclude)
 print('signal Npairs, unique, HHI effective, gain, p(raw, max3), high exposure, min gain removing two')
 U=[];A=[]
 for f in a:
  v=[0]*n;count=[0]*n;ar=[]
  for g in groups:
   for i,j in combinations(g,2):
    u,s=edge(a[f],i,j);w,t=edge(b[f],i,j)
    if u*w<=0 or abs(u)<s or abs(w)<t:continue
    if u<0:i,j=j,i
    v[i]+=1;v[j]-=1;count[i]+=1;count[j]+=1
    ar.append((i,j,y[i]-y[j]))
  div=sum(count)/2
  A.append((ar,div,count,v))
  U.append(unit(v))
 # use all selected comparisons irrespective of ties
 rng=random.Random(25764953);z=unit(y);p=[abs(cross(x,z))for x in U]
 l=[1]*3;h=l.copy();nperm=4999
 for rep in range(nperm):
  if trios and len(groups)>1:
   for q in groups:
    a1=[z[i] for i in q];rng.shuffle(a1)
    for i,v in zip(q,a1):z[i]=v
  else:rng.shuffle(z)
  c=[abs(cross(x,z))for x in U];t=max(c)
  for i in range(3):
   l[i]+=c[i]>=p[i]-1e-12;h[i]+=t>=p[i]-1e-12
 for k,f in enumerate(a):
  ar,m,count,v=A[k]
  if not m:continue
  cs=sorted(range(n),key=lambda i:-count[i])
  def drop(i,j):
   gains=[x for u,w,x in ar if i!=u and i!=w and j!=u and j!=w]
   return sum(gains)/len(gains) if gains else 1e9
  mm,i,j=min((drop(i,j),i,j)for i,j in combinations(range(n),2))
  im=' '.join(f'{keys[i]}({v[i]:+d}/{count[i]})'for i in cs[:3]if count[i])
  print('%-6s %4d %3d %5.1f %+.4f %.4f %.4f %-50s'%(f,m,sum(t>0 for t in count),4*m*m/sum(t*t for t in count),cross(v,y)/m,l[k]/(nperm+1),h[k]/(nperm+1),im),('%.4f %s %s'%(mm,keys[i],keys[j]))if mm<1e8 else 'no pairs')
if __name__=='__main__':
 s,e=map(int,sys.argv[1:3])
 for excl in [[],['swan']]if s==75 else [[]]:
  for t in ([False,True]if e-s==24 else [False]):contribute(s,e,sys.argv[3:],excl,t)
