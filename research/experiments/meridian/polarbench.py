from panel import *
from polar import labels
from functools import lru_cache
import itertools
@lru_cache(None)
def grid(seed,label):
 r=random.Random(str(seed)+'_'+label)
 cols=list(range(1,16));r.shuffle(cols)
 level=r.randrange(1<<15)
 vals=[sum(((row&j).bit_count()&1)<<k for k,j in enumerate(cols))^level for row in range(16)]
 assert len(set(vals))==16 and all(sum((v>>k)&1 for v in vals)==8 for k in range(len(labels)))
 return vals
def measure(tag,c,tl,seed):
 def assign(label,arm,default):
  return grid(seed,label)[int(default)] if arm.startswith('polar:')else default
 t=['polar:'+str(i)for i in range(16)]
 run(tag,c,tl,seed,'dunlin','mr36','mr37','r4raw','compass:0','channel:0','channel:16',*t,trial_override=assign)
def record(tag):
 for p,v in read(tag).items():
  if any('polar:'+str(i)not in v for i in range(16)):continue
  q=[v['polar:'+str(i)] for i in range(16)]
  grid0=grid(q[0]['seed'],p)
  def row(x):return [1 if x&(1<<i)else -1 for i in range(15)]
  X=[row(k)for k in grid0]
  y=[float(a['points'])*25 for a in q];m=st.mean(y)
  pts=[x-m for x in y]
  if any(not math.isfinite(x)or x<0. for x in y):raise ValueError(p)
  bill=[-m*int(a['cost'])/int(a['budget'])for a in q]
  risk=[-m*.002*float(a['risk'])for a in q]
  def contrasts(j):
   signs=[x[j]for x in X]
   return [sum(a*b for a,b in zip(signs,z))/8 for z in [pts,bill,risk]]
  yield p,[contrasts(i)for i in range(15)]
def summarize(tags):
 train=list(itertools.chain(*(record(t)for t in tags)))
 n=len(train)
 if n<2:print(n,'completed');return
 def byidx(j):return [z[j]for k,z in train]
 def se(s):return st.stdev(s)/len(s)**.5
 print('groups',n,'effect high minus low, SE, W L T, bill risk quality, per panel points')
 for j,a in enumerate(labels):
  r,b,e=zip(*byidx(j))
  p=st.mean(r)
  table=defaultdict(list)
  for (k,_),x in zip(train,r):table[k.split('/')[0]].append(x)
  w=sum(x>1.e-7 for x in r);l=sum(x<-1.e-7 for x in r)
  print('%11s %+.4f %.4f %2d/%2d/%2d %+.3f %+.3f %+.3f'%(a,p,se(r),w,l,n-w-l,st.mean(b),st.mean(e),p-st.mean(b)-st.mean(e)),*('%+.3f'%st.mean(table[k])for k in sorted(table)))
 print('columns',*sorted(table))
if __name__=='__main__':
 if sys.argv[1]=='run':measure(*sys.argv[2:])
 else:summarize(sys.argv[1:])
