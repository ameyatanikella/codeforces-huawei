"""Separate era association from the ability to rank related solvers.
Report each panel, pooled and split by era. Precedence of a new variant
over its control is assessed on the same official 25-case total. The
number of wins aggregates all non-tied version pairs, which are dependent.
"""
from predict import *
def center(x):return [p-st.mean(x)for p in x]
def demean(x,b):
 return sum((center(x[i:j])for i,j in zip(b,b[1:])),[])
def profile(tags):
 o=order0();ks=list(o)[:51];y=[o[k]for k in ks]
 groups=[panel(t,ks)for t in tags]
 assert all(len(g)==25 and all(len(r)==51 for r in g.values())for g in groups)
 M=[raw(g,ks)for g in groups];Y=center(y);bounds=[0,22,51];t=demean(y,bounds)
 print('Data',*tags,'51 versions. Between is correlation contributed by the generation means.')
 print('Metric          all  between  within   r(pre) r(post) panel r(pre,post)  pairs(pre,post,across)')
 for label in ['score','rank','zscore','lower bill','lower risk','quality','stable']:
  u,v=[p[label]for p in M];x=[(w+h)*.5 for w,h in zip(u,v)];X=center(x);s=demean(x,bounds)
  total=corr(X,Y);between=total-cross(s,t)/(cross(X,X)*cross(Y,Y))**.5
  periods=[slice(22),slice(22,51)];parts=[corr(x[h],y[h])for h in periods]
  agree=[corr(u[h],v[h])for h in periods]
  pc=[concord(x[h],y[h])for h in periods];a,b=concord(x,y)
  pc+=[(a-sum(j[0]for j in pc),b-sum(j[1]for j in pc))]
  print('%-13s'%label,*['%+.3f'%z for z in [total,between,corr(s,t),*parts,*agree]],'  ',*['%d/%d'%z for z in pc])
 print('Within is the correlation of deviations from era means, on their own scale.')
 print('The eras are the first 22 entries and the next 29. Coefficients do not enter a solver.')
if __name__=='__main__':profile(sys.argv[1:]or['wakeF','wakeD'])
