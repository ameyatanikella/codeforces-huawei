from pathlib import Path
import os,sys,random,concurrent.futures as cf,json
sys.path.insert(0,'../calib')
import gen_param as g
p=Path('../research_shadow')
base=Path(os.environ.get('BINDIR','/tmp/ic27'))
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
  for r in range(2):L.append((f'proxyF{r}',t,n,279995623+t+1013*r,cfg[k][0]))
 return L
if __name__=='__main__':
 with cf.ProcessPoolExecutor(min(7,int(os.environ.get("WORKERS",7)))) as e:list(e.map(make,jobs()))
