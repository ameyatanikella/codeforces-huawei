import os,json,random,math,concurrent.futures as cf,sys,hashlib
from pathlib import Path
import gen_param as gen
b=Path(os.environ['BINDIR'])
sizes,pick,alt=[json.load(open(k+'.json'))for k in ('targets','picks2','picks1x')]
def spec(split,i,j):
 z=sizes[str(i)]
 seed=340393217+int(split)*1237301+j*13713+i
 r=random.Random(seed)
 n=z['N'] if j==0 else r.randint(z['Nlo'],z['Nhi'])
 if j==0:params=pick[str(i)][0]
 elif j==1:
  options=[x for x in alt.get(str(i),[])if x!=pick[str(i)][0]]
  params=options[(i+split)%len(options)]if options else dict(pick[str(i)][0],plant=0.,chain=0,win=.65,edges=.5)
 elif j==2:
  params=dict(edges=r.choice([0,.25,.7,1.6,3.8,7]),span=r.choice([50,0]),win=r.choice([.15,.3,.6,1.]),plant=0,chain=0,slack=r.choice([1.03,1.25,1.6,2.1]),pin=6000,omax=45000,hnoise=r.choice([.6,1.4,5]),gexp=r.choice([.5,1,3]),rcorr=r.choice([0,.25,.7]),L0=13000,clus=r.choice([0,.5]),smooth=r.choice([0,.25]))
 else:
  params=dict(edges=r.choice([0,.5,1.5,3]),span=r.choice([0,30]),win=r.choice([.25,.55,.9]),plant=r.choice([0,.15,.3]),chain=r.choice([3,6,11]),chainfrac=r.choice([.35,.7,1]),anti=r.choice([-1,1]),slack=r.choice([1.001,1.1,1.7]),pin=9000,omax=49000,hnoise=r.choice([.35,.8,3]),gexp=r.choice([1,4,9]),rcorr=r.choice([0,.5]),L0=50000,otail=r.choice([0,1.3]),pinlog=r.choice([0,1]))
 return dict(n=n,params=params,seed=seed,profile=i,group=['legacy','alt','free','chain'][j],split=['dev','test','full','extra'][split])
def make(d):
 p=b/d['split']/('%02d_%s.in'%(d['profile'],d['group']));p.parent.mkdir(exist_ok=True,parents=True)
 data=gen.make(d['n'],str(d['seed']),gen.parse([f'{k}={v}'for k,v in d['params'].items()])).encode()
 p.write_bytes(data);return dict(d,sha256=hashlib.sha256(data).hexdigest())
if __name__=='__main__':
 for split in map(int,sys.argv[1:]):
  jobs=[spec(split,i,j)for i in range(1,26)for j in range(4) if split not in [0,2] or j%2==(i+int(j>=2)+int(split==2))%2]
  with cf.ProcessPoolExecutor(7)as e: out=list(e.map(make,jobs))
  json.dump(out,open(out[0]['split']+'_manifest.json','w'),sort_keys=True,indent=1)
  print(out[0]['split'],len(out),flush=True)
