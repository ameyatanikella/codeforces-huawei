"""What does a replicated local lead buy on the preliminary judge?
Pre-specified in prediction_plan.txt, Dec 20 14:34 UTC. Case groups
are generated independently in each side of the split.
"""
from predict import *
def shape(tags,keys):
 values=[row for tag in tags for row in panel(tag,keys).values()]
 assert len(values)==25*len(tags) and all(len(row)==len(keys) for row in values)
 x=[[q[k][0]for k in keys] for q in values]
 z=[[q[k][1]for k in keys] for q in values]
 return {'score':x,'rank':[ranks(v)for v in x],'bill':z}
def edge(M,i,j):
 # absolute scale except for rank. SE is within the selected panel
 n=len(M);a=b=0.
 for r in M:
  x=r[i]-r[j];a+=x;b+=x*x
 return a/n,math.sqrt(max(0,b-a*a/n)/(n*(n-1)))
def summarize(q,keys):
 if not q:return '   .       .       .       .      .'
 gain=sum(h[-1]for h in q)/len(q)
 def impact(k):
  a=[x for i,j,x in q if i!=k and j!=k]
  return (sum(a)/len(a)if a else gain)
 loo=[impact(k) for k in range(len(keys))]
 return '%4d %4d %5.1f %+.4f %+.4f %+.4f'%(len(q),sum(z>0 for i,j,z in q),100*sum(z>0 for i,j,z in q)/len(q),gain,min(loo),max(loo))
def analyze(start,end,tags,trios=False,exclude=()):
 o=order0();names=list(o)[start:end];assert len(names)==end-start
 keys=[k for k in names if k not in exclude];g=[names.index(k)//3 for k in keys]
 y=[o[k]for k in keys]
 a,b=shape(tags[::2],keys),shape(tags[1::2],keys)
 print(start+1,end,len(keys),'trios' if trios else 'all','omit',*exclude,'panels',*tags)
 print('signal filter       pairs wins   pct    gain  leave 1 out min/max')
 for feature in a:
  samples=defaultdict(list);ties=0
  for i,j in combinations(range(len(keys)),2):
   if trios and g[i]!=g[j]:continue
   x,se=edge(a[feature],i,j);z,sz=edge(b[feature],i,j)
   if y[i]==y[j]or not x or not z:ties+=1;continue
   pts=y[i]-y[j] if x>0 else y[j]-y[i]
   for group,condition in [('first',1),('disagree',x*z<0),('agree',x*z>0),('both 1SE',x*z>0 and abs(x)>=se and abs(z)>=sz)]:
    if condition:samples[group].append((i,j,pts))
  for group in ['first','disagree','agree','both 1SE']:
   print('%-6s %-11s'%(feature,group),summarize(samples[group],keys),'ties '+str(ties)if group=='first'else'')
if __name__=='__main__':
 start,end=map(int,sys.argv[1:3]);tags=sys.argv[3:]
 for omit in [[],['swan']]if start==75 else [[]]:
  for trios in ([False,True]if end-start==24 else [False]):analyze(start,end,tags,trios,omit)
