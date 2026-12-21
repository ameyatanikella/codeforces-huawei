"""Collect disjoint changes made by earlier offline operators, indexed by original interval."""
from pathlib import Path
import concurrent.futures as cf,math,os,csv,statistics as st,collections as co
D=Path(os.environ["D"]);out=D/'tutor';out.mkdir(exist_ok=True)
cfg=('head1','spread1','stitch1','relay1','premise1','fund1','strand1','tail1')
data=co.defaultdict(dict)
for name in cfg:
 for r in csv.reader(open(name+'.csv')):
  arm,k,z,*stats=r
  if float(z)>1e-7 and '_N'in k:data[k][(name,arm)]=stats[-3]
def get(f):return tuple(map(int,f.read_text().split()))
def candidates(k):
 p=get(D/'ranks1'/(k+'_trellis:ROWS=1680.out'));n=len(p)
 rank={x:i for i,x in enumerate(p)}
 changes=co.Counter();disagree=0
 for (name,arm),v in data[k].items():
  if abs(float(v)-float(next(iter(data[k].values()))))>1e-6:
   disagree+=1;continue
  q=list(map(rank.get,get(D/name/(k+'_'+arm+'.out'))));assert sorted(q)==list(range(n))
  end=-1;a=0
  for i,x in enumerate(q):
   end=max(x,end)
   if i==end:
    if i>a:changes[tuple(q[a:i+1])]+=1
    a=i+1
 with open(out/(k+'.paths'),'w')as f:
  for t,w in changes.most_common():print(w,len(t),*t,file=f)
 return (len(changes),sum(changes.values()),disagree)
if __name__=='__main__':
 with cf.ThreadPoolExecutor(5)as e:
  r=list(e.map(candidates,sorted(data)))
 print(len(r),'inputs, distinct, total, inconsistent reference',*map(sum,zip(*r)))
