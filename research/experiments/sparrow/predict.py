"""Measure cross-version association using complete panels.
The pre-declaration for this analysis is prediction_plan.txt.
Only aggregate scores are used here, never individual contest cases.
"""
from direction import *
from itertools import combinations
def order0():
 return {r[1]:float(r[2])for r in (q.split()for q in (d/'runs.tsv').read_text().splitlines())}
def concord(x,y):
 p=[(a-c)*(b-e)for (a,b),(c,e)in combinations(zip(x,y),2)if a!=c and b!=e]
 return sum(t>0 for t in p),len(p)
def unit(x):
 mu=st.mean(x);s=math.sqrt(sum((t-mu)**2 for t in x))
 return [(t-mu)/s for t in x]if s else [0]*len(x)
def cross(x,y):return sum(a*b for a,b in zip(x,y))
def adjust(x,indices):
 u=unit(indices);m=cross(u,x)
 return [v-t*m for t,v in zip(u,x)]
def corrs(x,y):
 a=unit(x);b=unit(y);n=len(a)
 loo=[corr(x[:i]+x[i+1:],y[:i]+y[i+1:])for i in range(n)]
 w,h=concord(x,y)
 return [cross(a,b),corr(ranks(x),ranks(y)),corr(adjust(x,range(n)),adjust(y,range(n))),min(loo),max(loo),f'{w}/{h}',100*w/h if h else 0]
def shuffle(cols,y,rep):
 # P-values for simple permutation of version labels. Also report
 # a max-absolute-correlation correction across the full exploratory set.
 # Closely related solver families still share development choices.
 rng=random.Random(2749001)
 labels=list(cols)
 X=[unit(cols[h])for h in labels];Y=unit(y)
 c=[abs(cross(x,Y))for x in X]
 out=[1]*len(c);mx=out.copy()
 for _ in range(rep):
  rng.shuffle(Y)
  a=[abs(cross(x,Y)) for x in X]
  b=max(a)
  for i,t in enumerate(c):
   out[i]+=a[i]>=t-1e-12;mx[i]+=b>=t-1e-12
 return {h:(s/(rep+1),m/(rep+1)) for h,s,m in zip(labels,out,mx)}
def test(tags,end=51,start=22,limit=0,rep=0,dump='',simple=False):
 o=order0()
 loc={t:panel(t,list(o)+['dunlin']) for t in tags}
 keys=list(o)[start:end]
 cells={(t,p):row for t,v in loc.items() for p,row in v.items()}
 assert all(len(v)==25 for v in loc.values()),[(k,len(v))for k,v in loc.items()]
 keys=[k for k in keys if all(k in row for row in cells.values())]
 if limit:keys=keys[-limit:]
 assert len(keys)>=4,keys
 y=[o[k]for k in keys];x=raw(cells,keys)
 print(' '.join(tags),len(cells),'local cases',len(keys),'versions',keys[0],'to',keys[-1])
 if simple:x={k:x[k]for k in ['lower bill','score','lower risk','quality','rank']}
 if rep:p=shuffle(x,y,rep)
 print('metric             r     rho detrend   omit one   pairs     %    p   max-p')
 for k,data in x.items():
  print('%-14s %+.3f %+.3f %+.3f %+.2f %+.2f %8s %5.1f'%tuple([k]+corrs(data,y)),('%6.4f %6.4f'%p[k]if rep else ''))
 if dump:
  with (d/(dump+'.csv')).open('w')as f:
   w=csv.writer(f);w.writerow(['version','official']+list(x))
   for i,k in enumerate(keys):w.writerow([k,y[i]]+[v[i]for v in x.values()])
 return keys,x,y
if __name__=='__main__':
 if len(sys.argv)>1:test(sys.argv[1:],rep=1999)
 else:
  test(['rowanP','rowanT'],end=50,rep=3999,dump='discover28')
  for a in ['rowanP rowanT','cedarP cedarT','salmonF salmonD','salmonP salmonT','salmonP salmonT salmonF salmonD cedarP cedarT rowanP rowanT']:
   test(a.split(),end=50,simple=True)
