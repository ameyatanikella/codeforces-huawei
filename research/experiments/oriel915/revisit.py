from bench import *
import numpy as np
def successor(orders):
 n=orders.shape[-1]
 seq=orders.reshape((-1,n))
 out=np.empty(seq.shape,dtype=np.int16)
 out[np.arange(len(seq))[:,None],seq]=np.roll(seq,-1,axis=1)
 out[np.arange(len(seq)),seq[:,-1]]=n
 return out.reshape(orders.shape)
def load_trace(p):
 n=int(p.stem.split('_N')[-1])
 h=np.fromfile(p,dtype='uint16').reshape((-1,n+1))
 if not len(h):return None
 t=h[:,0].astype(float)/60000
 seq=h[:,1:].astype(np.int32)
 tag,c=p.stem.split('_',1)
 def load(out):
  return np.array(list(map(int,out.read_text().split())),np.int32)-1
 paths={'own':load(p.with_suffix('.out'))}
 for a in ['kagu@8','dunlin','kagu','lean','oriel02@2.445']:
  file=B/tag/(c+'_'+a+'.out')
  if file.exists():paths[a]=load(file)
 return t,seq,successor(seq),{k:successor(z)for k,z in paths.items()}
def process(p,tot):
 row=load_trace(p)
 if not row:return
 t,seq,nxt,targets=row
 n=nxt.shape[1]
 ids=np.arange(n)
 indices=(nxt+ids*(n+1)).astype('i')
 changed=np.r_[np.ones((1,n),bool),np.diff(indices,axis=0)!=0]
 tag=p.stem.split('_')[0]
 for phase in [.12,.235,.40,.58,.75,.90]:
  end=int(np.searchsorted(t,phase))
  if end<4:continue
  start=int(np.searchsorted(t,.03))
  freq=np.bincount(indices[start:end].ravel(),minlength=n*(n+1)).reshape(n,n+1)
  entries=np.bincount(indices[start:end][changed[start:end]],minlength=n*(n+1)).reshape(n,n+1)
  recent=np.bincount(indices[max(start,end-68):end].ravel(),minlength=n*(n+1)).reshape(n,n+1)
  for method,edges in targets.items():
   if method not in ('own','kagu@8','dunlin'):continue
   ok=edges!=n
   installed=nxt[end-1]==edges;open0=ok&(~installed)
   old=freq[ids,edges]>0
   common=[int(ok.sum()),int((installed&ok).sum()),int((open0&old).sum()),int((open0&(recent[ids,edges]>0)).sum())]
   rank=[]
   for m in [freq,entries,.44*freq+1.68*entries,recent]:
    q=m[ids,edges]
    better=((m>q[:,None])|(m==q[:,None])&(np.arange(n+1)<edges[:,None]))
    better[ids,nxt[end-1]]=False
    at=1+better[:,:n].sum(axis=1)
    rank.extend([int(np.sum(open0&(q>0)&(at<=k))) for k in [1,4,10]])
   for stream in ['all',tag]:tot[stream,method,phase]+=np.array(common+rank)
def main():
 totals=collections.defaultdict(lambda:np.zeros(16))
 paths=sorted((B/'orbits').glob('*.bin'));print('count',len(paths),flush=True)
 for p in paths:process(p,totals)
 print('target phase n installed% others seen% 68recent% top1/4/10 coverage among uninstalled for frequency, entries, both, recent')
 for (tag,method,f),r in sorted(totals.items()):
  if tag!='all' and (len(sys.argv)<2 or tag not in sys.argv[1:]):continue
  print(tag,method,f,int(r[0]),round(100*r[1]/r[0],1),*[round(x,1)for x in 100*r[2:]/(r[0]-r[1])])
if __name__=='__main__':main()
