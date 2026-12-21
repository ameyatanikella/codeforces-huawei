"""Can a cheap description of an instance predict *changes* in performance?
Every label is a within-input randomized contrast. Each prediction is
made without all 25 instances from the held-out family generator."""
from pathlib import Path
import json,sys,csv,math,statistics as st
from collections import defaultdict
d=Path(__file__).parent;b=Path('bin/sparrow')
features=['jobs','precedence','span','baseline','pressure']
def covariates(c,root):
 n=c['n'];o=p=op=0
 with (b/root/(c['id']+'.in')).open()as f:
  N,L,B=map(int,next(f).split());assert N==n
  cost=0;q=0.
  for _ in range(n):
   a,x,y,z=next(f).split();x,y,z=map(int,[x,y,z])
   cost+=x*z+L*y;o+=x;p+=y;op+=x*y;q+=float(a)
 assert abs(q-c['qsum'])<1e-5
 return [n/500,math.log1p(c['arcs']/n),c['mean_span']/n,q/n/100,min(2.,(cost+.5*(o*p-op))/B)]
def data(other=False):
 panels=dict(zip(['coniferA','coniferR','coniferC','coniferG'],['ascent','arroyo','crater','clearing']))if other else dict(zip(['hemlockW','hemlockA','hemlockS','hemlockB'],['willow','aspen','spruce','birch']))
 look={(tag,r['id']):r for tag,root in panels.items() for r in json.loads((b/root/'manifest.json').read_text())['cases']}
 raw=defaultdict(dict)
 for r in csv.DictReader((d/('conifer100.csv' if other else 'hemlock100.csv')).open()):
  k=(r['panel'],r['case'])
  raw[k][r['axis'if other else 'factor']]=float(r['gain'if other else 'points'])
 keys=list(next(iter(raw.values())))
 assert len(raw)==100 and len(keys)==16 and all(list(r)==keys for r in raw.values())
 return keys,[(t,c,covariates(look[t,c],panels[t]),list(row.values()))for (t,c),row in raw.items()]
def solve(X,Y):
 a=[x[:]+y[:]for x,y in zip(X,Y)];n=len(a)
 for i in range(n):
  h=a[i][i];assert h>1e-9;a[i]=[x/h for x in a[i]]
  for k in range(n):
   if k!=i:
    h=a[k][i];a[k]=[u-v*h for u,v in zip(a[k],a[i])]
 return [r[n:]for r in a]
def fit(train,indices,penalty=1.,cap=.55):
 def mean(r):return st.mean(r)
 def cut(x):return max(-cap,min(cap,x))
 ai=[1]+[mean(x[k]for _,_,x,_ in train)for k in indices]
 scale=[1]+[1./max(.02,st.pstdev(x[k]for _,_,x,_ in train))for k in indices]
 xs=[[1]+[(x[k]-ai[j])*scale[j]for j,k in enumerate(indices,1)]for _,_,x,_ in train]
 ys=[[cut(y)for y in r]for _,_,_,r in train]
 def dot(x,y):return sum(u*v for u,v in zip(x,y))/len(x)
 X=list(zip(*xs))
 A=[[dot(x,y)+(penalty if i and i==j else 0.)for j,y in enumerate(X)]for i,x in enumerate(X)]
 C=[[dot(x,y)for y in zip(*ys)]for x in X]
 weights=solve(A,C)
 out=[]
 for q in zip(*weights):
  w=[u*s for u,s in zip(q,scale)]
  out.append([w[0]-sum(a*v for a,v in zip(ai[1:],w[1:])),*w[1:]])
 return out
def predict(model,x,indices):return [w[0]+sum(v*x[k]for v,k in zip(w[1:],indices))for w in model]
def meanse(a):return '%+.4f(%.4f)'%(st.mean(a),st.stdev(a)/len(a)**.5)
def study(other=False):
 keys,rows=data(other)
 groups=list(dict.fromkeys(t for t,c,x,y in rows))
 print('changes are high minus low, points /25. Logically sum gains only under main-effects approximation.')
 configs=[([],1.)]+[([k],1.)for k in range(5)]+[([1,2],1.),(range(5),4.),(range(5),1.),(range(5),.25)]
 for indices,pen in configs:
  raw=[];gain=[];delta=[];values=[];array=[]
  for t in groups:
   tr=[v for v in rows if v[0]!=t]
   plain=fit(tr,[]);model=fit(tr,indices,pen)
   for tag,c,x,y in rows:
    if tag!=t:continue
    f=predict(model,x,indices);ref=predict(plain,x,[])
    def policy(a):return [max(-1.,min(1.,v/.07))for v in a]
    g=[(u-v)*z for u,v,z in zip(policy(f),policy(ref),y)]
    raw.append(sum((1 if u>0 else -1)*z for u,z in zip(f,y)))
    gain.append(sum(g));array.append(g)
    delta.append(sum((abs(u-z)-abs(v-z))for u,v,z in zip(f,ref,y)))
    values.append(sum((u-v)*(2*z-v-u)for u,v,z in zip(f,ref,y)))
  print(('+'.join(features[k]for k in indices)or 'common')[:14],pen,meanse(raw),meanse(gain),meanse(values),' '.join('%+.3f'%st.mean(gain[i:i+25])for i in range(0,100,25)))
  if len(indices)==5 and pen==1.:
   print(' '.join('%s%+.3f'%(k,st.mean(a))for k,a in zip(keys,zip(*array))))
if __name__=='__main__':study('conifer'in sys.argv)
