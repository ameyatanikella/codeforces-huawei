"""Frozen comparison, including every chronological version with a
scored submission. Require matching and complete case sets."""
from predict import *
def outcomes(tags,start,end,rep=1999):
 o=order0()
 names=list(o)[start:end]
 data={t:panel(t,o)for t in tags}
 assert len(o)>=end and all(len(v)==25 for v in data.values())
 assert all(all(k in v for k in names)for h in data.values()for v in h.values())
 keys,x,y=test(tags,end,start,rep=rep,simple=True)
 assert keys==names
 a=x['lower bill'];b0=x['score']
 q=receipts(end)
 for col in ['lower bill','score']:
  vec=x[col]
  rs=[corr(vec,[sum(q[k])-q[k][i]for k in keys])for i in range(25)]
  print('omitting a single test',col,'range %.3f to %.3f'%(min(rs),max(rs)))
 # How much stronger is the bill correlation than the score?
 idx=list(range(len(y)));rng=random.Random(20265532);gaps=[]
 for _ in range(800):
  pick=rng.choices(idx,k=len(y))
  l=[y[i]for i in pick]
  gaps.append(corr([a[i]for i in pick],l)-corr([b0[i]for i in pick],l))
 gaps.sort()
 print('bill r minus mean r %+.3f with exploratory percentile interval %+.3f, %+.3f'%(corr(y,a)-corr(y,b0),gaps[20],gaps[779]))
 print('cost-risk r %.3f score-controlled r %.3f'%(corr(a,x['lower risk']),corr(adjust(a,b0),adjust(y,b0))))
if __name__=='__main__':
 outcomes(sys.argv[3:],int(sys.argv[1]),int(sys.argv[2]))
