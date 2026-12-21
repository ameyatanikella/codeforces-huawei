"""Seeded synthetic panels for the routing experiments. One family per draw."""
from pathlib import Path
import sys,random,json
sys.path.insert(0,'research/experiments/sparrow')
from canyon import make,generate
from indigo import design
def recipe(seed,mode):
 r=random.Random(seed+1703469);f=r.uniform;c=r.choice
 p=make(seed,mode=='wide')if mode in ['wide','thin']else design(seed)
 for j,row in enumerate(p['profiles']):
  row['family']=mode+str(j)
  if mode in ('wide','thin','mix'):continue
  row['n']=r.randint(325,500)
  q=row['params']
  q.update(qmax=f(55,100),qshape=f(.72,1.3),pin=c([150,1000,3000,10000]),pinlog=c([0,0,0,1]),omu=f(5.8,8.3),osig=f(.36,1.25),omax=c([3000,5000,13000,50000]),L0=r.randint(70,78000),otail=0,zero=0,hnoise=c([.55,1.,2.,3.,9.,100.]),slack=f(1.04,1.9),bmode=c([0,0,1]),plant=c([0,0,0,.08,.16]),gscale=f(.73,1.),gexp=c([.84,1.,1.,1.72,2.5,4.8]),rcorr=f(0,.36),rmax=f(.63,1.),riskanti=c([0,1]),hubs=0,locality=c([0,0,.1]),shared=f(.15,1.),smooth=0,clus=c([0,0,.18,.42]),locked=0)
  if mode=='open':q.update(edges=c([0,0,.05,.25,.45]),win=f(.5,1.),free=c([.18,.52,.8,1.,1.]))
  if mode=='dag':q.update(edges=[f(.4,.78),f(.78,1.6),f(1.8,2.7),f(2.9,4.8),f(5.,9.5)][j%5],win=f(.44,1.),free=c([.05,.24,.6,1.]))
  if mode=='order':q.update(edges=c([0.,.12,.34,.7,1.2,2.]),win=f(.1,.45),free=c([0.,.09,.17]),locked=c([0.,.008,.024]))
  if mode=='links':q.update(edges=c([0.,.3,.75,1.05,1.8,2.45]),win=f(.24,1.),free=c([0.,.18,.38,.64,1.]),gexp=f(.71,1.6),clus=c([0,.12,.37]),rcorr=0,rmax=1,gscale=1,plant=0)
  if mode=='tough':q.update(edges=c([0.,.2,.3,.7,1.,1.6,2.4]),win=f(.4,1.),free=c([.22,.37,.57,1.]),gexp=f(2.,7.),rmax=f(.74,1.),gscale=1,plant=0,clus=c([0,.14]),rcorr=f(0,.18),pinlog=0,osig=f(.27,.94))
 return p
if __name__=='__main__':
 for spec in sys.argv[1:]:
  mode,seed,n=spec.split(':')
  root=Path('bin/meridian')/(mode+seed);assert not root.exists()
  cfg=recipe(int(seed),mode)
  generate(cfg,int(seed),int(n),str(root),5)
  (root/'design.json').write_text(json.dumps(cfg,indent=2))
  print('generated',root,flush=True)
