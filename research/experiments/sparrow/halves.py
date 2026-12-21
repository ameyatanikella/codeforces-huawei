"""Does consistently outperforming the field on some judge tests predict
points on different judge tests? Use no information about test identity.
Use raw points for evaluation, regardless of the ranking method. The
splits share both solvers and tests. Do not treat those as iid trials."""
from predict import *
def by_score(v):
 mu=st.mean(v);s=st.stdev(v);m=st.median(v)
 return {'points':v,'rank':ranks(v),'beats median':[float(t>m)-float(t<m)for t in v],
         'log':[math.log(t)for t in v],
         'clipped z':[min(2.5,max(-2.5,(t-mu)/max(1.e-7,s)))for t in v]}
def trial(a,iterations=400):
 k=len(a);total=[sum(x)for x in a]
 data=[by_score(v)for v in zip(*a)]
 rng=random.Random(119837)
 x=defaultdict(list)
 for z in range(iterations):
  ids=rng.sample(range(25),12)
  hold=[s-sum(v[j]for j in ids)for s,v in zip(total,a)]
  av=sum(hold)/k
  for name in data[0]:
   t=list(map(sum,zip(*(data[j][name]for j in ids))))
   scores=[v for v,u in zip(hold,t)if u==max(t)]
   x[name].append((corr(t,hold),25*(sum(scores)/len(scores)-av)/13))
 return {key:tuple(map(st.mean,zip(*vs)))for key,vs in x.items()}
def group(n):
 old=receipts(n)
 q=list(old.values())
 for lab,m in [('all',q[:51]),('development',q[:22]),('later',q[22:51]),('later through latest',q[22:]),('new',q[51:])]:
  if len(m)<10:continue
  print(lab,len(m),'correlation & 25-test heldout advantage of selected solver')
  print(' '.join('%s %+.3f/%+.3f'%(j,x,y)for j,(x,y)in trial(m).items()))
if __name__=='__main__':group(int(sys.argv[1])if len(sys.argv)>1 else len(order0()))
