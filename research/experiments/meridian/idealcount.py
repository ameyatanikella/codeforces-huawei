from panel import *
def readarr(p):return [int(k)-1 for k in p.read_text().split()]
def count(a,b,common=False):
 n=len(a)
 pos=[0]*n
 for i,x in enumerate(b):pos[x]=i
 raw=[pos[x] for x in a]
 if common:raw=[x for i,x in enumerate(raw)if not i or x!=raw[i-1]+1]
 # Every ideal of the unanimous order is uniquely specified by its
 # antichain of maximal elements. Antichains are decreasing subsequences.
 ways=[];d=[]
 for j,x in enumerate(raw):
  idx=[k for k in range(j)if raw[k]>x]
  ways.append(1+sum(ways[k]for k in idx))
  d.append(1+max((d[k]for k in idx),default=0))
 return sum(ways)+1,max(d)
def show(tag,first,second):
 info=[]
 for f in sorted((B/tag).glob('*_'+first+'.out')):
  g=Path(str(f)[:-len(first+'.out')]+second+'.out')
  if not g.exists():continue
  a,b=map(readarr,[f,g]);q,d=count(a,b);s,t=count(a,b,True)
  info.append([q,d,s,t])
 if not info:return
 print(tag,first,second,len(info))
 for key,values in zip(['ideals','width','compressed','blockwidth'],zip(*info)):
  v=sorted(values);print(key,*['%.3g'%v[int((len(v)-1)*r)] for r in (0,.1,.25,.5,.75,.9,1)])
if __name__=='__main__':show(*sys.argv[1:])
