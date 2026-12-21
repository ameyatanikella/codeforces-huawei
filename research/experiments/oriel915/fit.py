from pathlib import Path
from bench import B,D
import numpy as np,sys
names='bias w edge above out in tax tax5 joint jsmall near other spread apart debt conflict side far dir low high span simple middle invalid prior first margin next'.split()
cols=len(names)+8
def read(p):return np.fromfile(p,dtype='float32').reshape((-1,cols))
files=sorted((B/'features').glob('*.bin'))
def train(rng,indices,which,reg=.02):
 ls=[]
 for i in indices:
  data=read(files[i])
  take=(data[:,which]>0)|(rng.random(len(data))<.088)
  z=data[take]
  z[z[:,which]<.5,7]/=.088
  ls.append(z)
 d=np.concatenate(ls)
 x=d[:,8:].astype('d');y=d[:,which].astype('d');w=d[:,7].astype('d')
 # Fit conditional odds on changing adjacencies. Reweight by sampling probabilities.
 b=np.zeros(x.shape[1]);b[0]=-4
 for i in range(25):
  arg=x@b;p=1/(1+np.exp(-np.clip(arg,-35,35)))
  grad=x.T@(w*(y-p))-reg*b
  mat=(x.T*(w*p*(1-p)))@x+reg*np.eye(len(b))
  db=np.linalg.solve(mat,grad)
  def loss(q):
   a=x@q;return w@np.logaddexp(0,(1-2*y)*a)+reg*(q@q)*.5
  start=loss(b)
  while np.max(np.abs(db))>1e-5 and loss(b+db)>start: db*=.5
  b+=db
  if np.max(np.abs(db))<1e-5:break
 print('train',len(d),'events',int(y.sum()),'iterations',i+1,flush=True)
 return b
def assess(ids,b,which):
 allrows=[]
 for i in ids:
  p=files[i];z=read(p)
  key=(z[:,0]*512+z[:,1]).astype(int)
  sc=z[:,8:]@b
  for col in which:
   ok=z[:,col]>0
   if not np.any(ok):continue
   scoreMin=np.full(512*250,np.inf);scoreMin[key[ok]]=sc[ok]
   rank=np.bincount(key,weights=(sc>scoreMin[key])*z[:,7],minlength=len(scoreMin))[key[ok]]+1
   old=z[ok,6];old[old==0]=500
   allrows.append([p.stem.split('-')[0],col,len(rank),*[int((x<=k).sum())for x in [old,rank] for k in [1,5,12,24]]])
 for col in which:
  for family in ['all']+sorted(set(x[0]for x in allrows)):
   v=[r[2:]for r in allrows if r[1]==col and (family=='all' or family==r[0])]
   if not v:continue
   q=np.sum(v,axis=0)
   print(col,family,q[0],*(round(x/q[0]*100,1) for x in q[1:]))
if __name__=='__main__':
 rng=np.random.default_rng(719)
 which=int(sys.argv[1]) if len(sys.argv)>1 else 4
 train_set=[i for i,p in enumerate(files) if int(p.stem.split('-p')[1][:2])<=15 and (which!=5 or p.stem.split('-')[0] in ['flat64031','traits80315','s1217a','harbor50'])]
 test=[i for i,p in enumerate(files) if int(p.stem.split('-p')[1][:2])>15]
 b=train(rng,train_set,which)
 print(' '.join('%s=%.3f'%(k,x)for k,x in zip(names,b)),flush=True)
 np.savetxt(D/('beta%d.txt'%which),b)
 assess(test,b,[4,5])
