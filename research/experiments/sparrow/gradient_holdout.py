"""Freeze sign and joint candidate before looking at the three reserved panels.
A contrast of randomized coefficients estimates a sum of marginal effects.
An exact solver implementing the combination still needs its own matched test.
"""
from gradient_results import get,names
from lat_effect import fit,inverse,dot,d,b
from collections import defaultdict
import statistics as st,math,sys
study=['gradientC','gradientL','gradientB']
reserve=['gradientX','gradientI','gradientH']
panels=['canyon','lagoon','broad','mixed','indigo','heath']
def pick(rows):
 v=fit(rows,3);raw=fit(rows,2)
 t=[m/max(1.e-8,e)for m,e in v]
 order=sorted(range(len(v)),key=lambda j:-abs(t[j]))
 return {j:(1 if t[j]>0 else -1)for j in order if abs(t[j])>=1.8 and t[j]*raw[j][0]>0} 
def joint(rows,contrast,idx=3):
 x=list(zip(*(r[1]for r in rows)))
 cov=inverse(x,.035)
 a=[sum(q[j]*k for j,k in contrast.items())for q in cov]
 beta=[z[0]for z in fit(rows,idx)]
 y=sum(beta[j]*k for j,k in contrast.items())
 clusters=defaultdict(float)
 for r in rows:clusters[r[0]]+=dot(r[1],a)*(r[idx]-dot(r[1],beta))
 return y,math.sqrt(sum(q*q for q in clusters.values()))
def score(rows,contrast):
 print(len(rows),'pairs','raw, standardized, log steps and log accepts')
 print('  '.join('%+.4f (%.4f)'%joint(rows,contrast,i)for i in [2,3,4,5]))
def fixed(rows):
 h=pick(rows)
 ret=dict(list(h.items())[:5])
 print('above threshold',len(h),'selected',[(names[j],sign)for j,sign in ret.items()])
 score(rows,ret)
 return ret
def load(tags):
 q=get(tags)[0]
 print('pairs per panel',*[sum(r[0][0]==t for r in q)for t in tags])
 return q
def full():
 a=load(study);key=fixed(a)
 if len(a)!=1200:print('incomplete study',len(a));return
 if 'evaluate'in sys.argv:
  z=load(reserve)
  assert len(z)==1200
  score(z,key)
  for t in reserve:score([r for r in z if r[0][0]==t],key)
if __name__=='__main__':full()
