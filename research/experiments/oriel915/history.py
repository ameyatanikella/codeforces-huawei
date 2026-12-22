"""What transition statistics add information over the sample frequency
of an edge? Labels from independent runs, on procedurally generated data."""
from revisit import *
def path(p):
 label,c=p.stem.split('_',1);g,z=c.split('-p')
 return next(d/g/('p'+z+'.in')for d in dirs if (d/g/('p'+z+'.in')).exists())
def data(p):
 with p.open()as f:
  n,l,b=map(int,f.readline().split())
  info=np.asarray([list(map(float,f.readline().split()))for _ in range(n)])
  g=np.fromstring(f.read(),dtype=float,sep=' ',count=2*n*n)
  g=g.reshape((2,n,n))
 return n,l,b,*info.T,*g
def vec(x,n):
 a=np.bincount(x.ravel(),minlength=n*(n+1))
 return a.reshape(n,n+1)
def block(x,h):
 # Center the score within short time blocks. Detrending avoids
 # attributing normal annealing progress to any particular link.
 pos=np.arange(len(x))//h
 u=np.bincount(pos);m=np.bincount(pos,x)/u
 z=np.bincount(pos,(x-m[pos])**2)/u
 return np.clip((x-m[pos])/(np.sqrt(z[pos])+1.e-10),-4,4)
names='one prevalence counts entries length late last high short advantage cost gain risk quality net win dist gap starts fit dispersion pdisp place future timing'.split()
def extract(p):
 target=B/'feedback'/(p.stem+'.npy')
 if target.is_file():return
 x=load_trace(p)
 if not x:return
 t,seq,nxt,labels=x
 n,l,b,q,o,pi,po,g,e=data(path(p))
 if 'dunlin' not in labels:return
 at=np.arange(n);Q=q.sum()
 ix=(nxt+at*(n+1)).astype(np.int32)
 start=int(np.searchsorted(t,.025))
 if len(t)-start<150:return
 # Fixed-order gains cancel in the comparison. Use the exact F terms.
 z=seq
 lead=np.cumsum(o[z],axis=1)-o[z];cost=-(lead*pi[z]).sum(axis=1)/b;del lead
 links=g[z[:,:-1],z[:,1:]].sum(axis=1)
 grow=np.log(links+Q);risk=-.002*e[z[:,:-1],z[:,1:]].sum(axis=1)
 value=cost+grow+risk
 changes=np.nonzero(np.r_[np.ones((1,n),bool),ix[1:]!=ix[:-1]])
 pos=np.empty_like(seq);pos[np.arange(len(z))[:,None],z]=at
 frames=[]
 for phase in [.2,.38,.56,.78]:
  end=np.searchsorted(t,phase)
  if end<=start+25:continue
  dur=end-start
  freq=vec(ix[start:end],n)
  recent=vec(ix[end-max(15,dur//5):end],n)
  late=vec(ix[end-dur//2:end],n)
  i0=np.searchsorted(changes[0],start);i1=np.searchsorted(changes[0],end)
  num=vec(ix[changes[0][i0:i1],changes[1][i0:i1]],n)
  live=nxt[end-1];freq[at,live]=0;freq[:,n]=0
  top=np.argpartition(-freq,13,axis=1)[:,:13]
  u=np.repeat(at,13);v=top.ravel()
  keep=freq[u,v]>0;u=u[keep];v=v[keep]
  f=freq[u,v]
  cn=num[u,v];r=recent[u,v];a=late[u,v]
  w=block(value[start:end],80)
  def conditional(vec):
   s=np.bincount(ix[start:end].ravel(),weights=np.repeat(vec,n),minlength=n*(n+1))
   return s[u*(n+1)+v]/(7+f)
  q0=Q+links[end-1];unit=.001+38/q0
  direct=g/q0-.002*e
  ev=direct[u,v]/unit
  auc=conditional(w)
  pc=conditional(block(cost[start:end],80))
  gr=conditional(block(grow[start:end],80))
  rk=conditional(block(risk[start:end],80))
  high=conditional((w>.67).astype(float)-.25)
  short=conditional(block(value[start:end],19))
  future=conditional(np.roll(w,-6))
  m=pos[start:end].mean(axis=0);sd=pos[start:end].std(axis=0)
  au=abs(m[u]+1-m[v]);spread=sd[u]+sd[v]+1
  cur=abs(pos[end-1,u]+1-pos[end-1,v])
  def best(dim):
   p=np.partition(-direct,3,axis=dim)
   return -np.take(p,3,axis=dim)
  net=ev-.5*(best(1)[u]+best(0)[v])/unit
  def label(name):
   if name not in labels:return np.full(len(u),-1)
   y=labels[name][u];return np.where((y==live[u])|(y==n),-1,(y==v).astype(int))
  arr=np.array([phase*1024+u,label('dunlin'),label('kagu'),label('kagu@8'),label('own'),
   np.ones_like(f),f/dur,np.log((f+.5)/dur),np.log((cn+.5)/dur),np.log((f+1)/(cn+1)),a/(f+4),r/(f+4),
   high,short,auc,pc,gr,rk,ev,net,
   np.log(1+cur/8.),np.log(1+au/8.),np.minimum(4,au/spread),np.minimum(5,cur/spread),
   np.exp(-au/12),np.log(1+spread/18),abs(sd[u]-sd[v])/spread,(sd[u]-sd[v])/spread,future,
   np.full(len(u),phase)])
  assert arr.shape[0]==len(names)+5,(arr.shape,len(names))
  arr[0]=int(phase*100)*1024+u
  frames.append(arr.T.astype('float32'))
 if frames:np.save(target,np.concatenate(frames,axis=0))
def collect():
 from concurrent.futures import ProcessPoolExecutor
 (B/'feedback').mkdir(exist_ok=True)
 files=sorted((B/'orbits').glob('*.bin'))
 with ProcessPoolExecutor(5)as pool:
  for i,z in enumerate(pool.map(extract,files)):
   if i%50==49:print(i+1,flush=True)
if __name__=='__main__':
 if 'one'in sys.argv:
  (B/'feedback').mkdir(exist_ok=True)
  extract(next((B/'orbits').glob('intro*.bin')))
 else:collect()
