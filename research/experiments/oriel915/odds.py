"""Conditional logit on edges seen entering the current path. Grouped by
tail, per instance and phase. Entire separate instance groups held back."""
from history import *
def grouped(p,col):
 q=np.load(p);d=q[q[:,col]>=0]
 if len(d)==0:return
 first,count=np.unique(d[:,0],return_counts=True)
 count=count.astype(np.int64)
 i=np.cumsum(count)-count
 valid=np.repeat(np.add.reduceat(d[:,col],i)==1,count)
 if not valid.any():return
 v=d[valid];a,n=np.unique(v[:,0],return_counts=True)
 return v[:,5:],v[:,col],n,a//1024
def fit(ds,features):
 ns=np.array([names.index(k)for k in features.split()])
 x,y,num=[np.concatenate([q[i]for q in ds]) for i in range(3)]
 i=np.cumsum(num)-num;k=np.repeat(np.arange(len(i)),num)
 x=x[:,ns].astype('d');b=np.zeros(len(ns))
 if 2 in ns:b[list(ns).index(2)]=1.
 ridge=10.
 def obj(u):
  s=x@u;s-=np.maximum.reduceat(s,i)[k]
  return np.log(np.add.reduceat(np.exp(s),i)).sum()-s@y+ridge*np.sum(u*u)*.5
 for it in range(9):
  z=x@b;z-=np.maximum.reduceat(z,i)[k]
  p=np.exp(z);p/=np.add.reduceat(p,i)[k]
  mu=np.add.reduceat(x*p[:,None],i,axis=0)
  grad=x.T@(y-p)-ridge*b
  mat=x.T@(x*p[:,None])-mu.T@mu+ridge*np.eye(len(b))
  delta=np.linalg.solve(mat,grad);loss=obj(b);step=1.
  while step>.001 and obj(b+step*delta)>loss:step*=.5
  b+=step*delta
  if np.linalg.norm(delta)<1.e-5:break
 print(len(i),'events',it+1,'passes', ' '.join('%s=%.3f'%(names[j],v)for j,v in zip(ns,b)),flush=True)
 full=np.zeros(len(names));full[ns]=b
 return full
def evaluate(ds,weights,label):
 x,y,n,ph=[np.concatenate([q[i]for q in ds])for i in range(4)]
 i=np.cumsum(n)-n;k=np.repeat(np.arange(len(i)),n)
 print(label,len(n),'events, rank 1 / 2 / 4 / 8, log loss and top1 by phase')
 for name,b in weights.items():
  z=x@b
  a=z[y>0];rank=np.add.reduceat(z>a[k]+1.e-6,i)+1
  z-=np.maximum.reduceat(z,i)[k]
  loss=(np.log(np.add.reduceat(np.exp(z),i)).sum()-z@y)/len(n)
  print(name,*['%.2f'%(np.mean(rank<=j)*100)for j in [1,2,4,8]],'%.4f'%loss,*['%.1f'%(100*np.mean(rank[ph==j]==1))for j in np.unique(ph)])
def main():
 files=sorted((B/'feedback').glob('*.npy'))
 print('files',len(files),flush=True)
 def group(include,col):
  return [d for p in files if include(p)and(d:=grouped(p,col))is not None]
 training=group(lambda p:not p.stem.startswith('intro'),1)
 tests=group(lambda p:p.stem.startswith('intro'),1)
 ones=np.eye(len(names))
 model={'count':ones[2],'visits':ones[3]}
 for a,h in [('time','prevalence counts entries late last'),('energy','prevalence counts entries late last high short advantage cost gain risk'),('place','prevalence counts entries late last quality net win dist gap dispersion pdisp place'),('all','prevalence counts entries late last high short advantage cost gain risk quality net win dist gap dispersion pdisp place future')]:
  model[a]=fit(training,h)
 np.savez(D/'odds.npz',**model)
 evaluate(tests,model,'Dunlin')
 for i,name in enumerate(['Kagu','Kagu @8','own'],2):evaluate(group(lambda p:p.stem.startswith('intro'),i),model,name)
if __name__=='__main__':main()
