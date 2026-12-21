from pathlib import Path
import statistics as st,bisect,sys
d=Path('bin/sparrow')
def align(u,v):
 n=len(u)
 q={p:i for i,p in enumerate(v)}
 k=0;a=[];p={}
 for i,x in enumerate(u):
  if not i or q[x]!=q[u[i-1]]+1:a.append(x);k+=1
  p[x]=k-1
 b=[p[x]for x in v if x in set(a)] if False else [p[x]for x in sorted(a,key=q.get)]
 tail=[];prev=[-1]*k
 for x in b:
  r=bisect.bisect_left(tail,x);prev[x]=tail[r-1] if r else -1
  if r==len(tail):tail.append(x)
  else:tail[r]=x
 idx=[];y=tail[-1]
 while y!=-1:idx.append(y);y=prev[y]
 idx.reverse()
 a=range(k);i=j=0;t=set();h=[]
 def poke(x):
  if x in t:t.remove(x)
  else:t.add(x)
  h.append(len(t))
 for x in idx+[k]:
  while i<x or (j<k and b[j]!=x):
   if j==k or b[j]==x or i<x and (i in t or b[j] not in t and i<j):poke(i);i+=1
   else:poke(b[j]);j+=1
  i+=1;j+=1
  h.append(len(t))
 assert not t
 return k,len(idx),k-len(idx),max(h),st.mean(h),sum(1<<min(l,12)for l in h),sum(l>10 for l in h)
def load(f):
 return [int(q) for q in f.read_text().split()]
def run(tag,arms,show=False):
 aa=[]
 for f in sorted((d/tag).glob('*_'+arms[0]+'.out')):
  n=f.stem[:-len(arms[0])-1]
  v1=load(f)
  for m in arms[1:]:
   g=d/tag/(n+'_'+m+'.out')
   if g.exists():
    r=align(v1,load(g));aa.append(r)
    if show:print(n,m,*['%.1f'%w for w in r])
 print(tag,len(aa),*arms,'fragments stationary choices width peak/mean states/cap12 >10')
 for measure in [st.mean,st.median,max]:
  print('%10s'%measure.__name__,*['%7.1f'%measure(v)for v in zip(*aa)])
if __name__=='__main__':run(sys.argv[1],sys.argv[2:],False)
