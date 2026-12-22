from bench import *
from elements import factor_names
import numpy as np
def report(tag,bytype=False):
 rows=collections.defaultdict(dict)
 for row in csv.DictReader((D/(tag+'.csv')).open()):
  if row['status']!='OK':raise ValueError(row)
  rows[row['case']][row['arm']]=float(row['score'])
 n=len(factor_names);groups=collections.defaultdict(list)
 for k,ar in rows.items():
  if not {'kagu','dunlin','elements:0','surge'}<=ar.keys():continue
  data=[(int(a.split(':')[1]),v)for a,v in ar.items()if a.startswith('elements:')and a!='elements:0']
  if not data:continue
  x=np.array([[(j>>i)&1 for i in range(n)] for j,v in data],float)
  if max(np.ptp(x.sum(axis=0)),1)>1 or len(x)<7:continue
  y=np.array([25*(v-ar['surge'])for j,v in data])
  if np.ptp(x.sum(axis=0))>0:continue
  info=[x-x.mean(axis=0),y-y.mean(),y.mean(),25*(ar['elements:0']-ar['surge']),25*(ar['surge']-(ar['kagu']+ar['dunlin'])*.5)]
  groups['all'].append(info)
  if bytype:groups[k.split('/')[0]].append(info)
 def solve(t):
  x,y,raw,ov,su=map(np.asarray,zip(*t))
  X=x.reshape(-1,n);Y=y.ravel()
  M=np.linalg.pinv(X.T@X);beta=M@X.T@Y
  resid=y-x@beta
  scores=(x*resid[:,:,None]).sum(axis=1)
  cov=M@(scores.T@scores)@M*(len(x)/max(1,len(x)-1))*(len(Y)/max(1,len(Y)-n-len(x)))
  se=np.sqrt(np.maximum(0.,np.diag(cov)))
  # Robust sensitivity measure downweights unusually large excursions.
  w=1/np.maximum(.001,np.std(y,axis=1)+.60)
  M0=X.T@(X*np.repeat(w,y.shape[1])[:,None])
  bhat=np.linalg.pinv(M0)@X.T@(Y*np.repeat(w,y.shape[1]))
  return np.column_stack([beta,se,bhat]),[np.mean(q)for q in [raw,ov,su]]
 if len(groups['all'])<5:return
 print('Matched cases, randomized mean vs surge, switch control vs surge, and surge vs Kagu/Dunlin.')
 result=[]
 for name,t in groups.items():
  if len(t)<4:continue
  est,m=solve(t);result.append((name,est))
  print('%-18s %3d'% (name,len(t)),*['%+.3f'%a for a in m])
 print('effect on points per 25, cluster SE, robust estimate, family effects',*[v[0]for v in result[1:]])
 for i in sorted(range(n),key=lambda i:-result[0][1][i,0]):
  print('%2d %-15s'%(i,factor_names[i]),*['%+.3f'%q for q in result[0][1][i]],*['%+.2f'%e[i,0]for k,e in result[1:]])
if __name__=='__main__':report(sys.argv[1],len(sys.argv)>2)
