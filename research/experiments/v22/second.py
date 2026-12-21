from pathlib import Path
import os,sys,random,concurrent.futures as cf,json
sys.path.insert(0,'../calib')
import gen_param as g
p=Path('../research_shadow')
base=Path(os.environ.get('BINDIR','/tmp/ic22'))/'second'
cfg=json.load(open(p/'picks2.json')); alt=json.load(open(p/'picks1x.json'));sizes=json.load(open(p/'targets.json'))
def make(j):
 group,t,n,seed,params=j
 root=base/group;root.mkdir(exist_ok=True,parents=True)
 x=root/f'{group}_{t:02}_N{n}.in'
 d=g.parse([f'{k}={v}'for k,v in params.items()])
 x.write_text(g.make(n,str(seed),d))
def jobs():
 L=[]
 for t in range(1,26):
  k=str(t);n=int(sizes[k]['N'])
  for r in range(3):L.append((f'proxy{r}',t,n,839023723+t+1013*r,cfg[k][0]))
  for r in range(1):
   v=alt.get(k,[]) or cfg[k]
   d=v[(2*r+1)%len(v)].copy()
   L.append((f'other{r}',t,n,9217435+2011*r+t,d))
  for r in range(1):
   h=random.Random(7301527+t*10+r)
   d=dict(edges=h.choice([0,.5,1,4,7]),span=h.choice([0,35,100]),win=h.choice([.25,.55,1]),slack=h.choice([1.05,1.2,1.7]),hnoise=h.choice([.8,2,99]),qmax=h.choice([50,100]),L0=h.choice([2000,100000,200000]),rmax=h.choice([.5,1]),rcorr=h.choice([0,.2,.5]),gexp=h.choice([1,2,3]),plant=h.choice([0,.2,.5]),smooth=h.choice([0,.3]),clus=h.choice([0,.4]),chain=h.choice([0,3,7]),anti=h.choice([-1,0,1]),omu=6,omax=50000,pin=h.choice([200,10000]),pinlog=h.choice([0,1]),otail=h.choice([0,1.25]))
   L.append((f'shift{r}',t,h.randint(300,500),123975613+2017*r+t,d))
 return L
if __name__=='__main__':
 with cf.ProcessPoolExecutor(min(7,int(os.environ.get("WORKERS",7)))) as e:list(e.map(make,jobs()))
