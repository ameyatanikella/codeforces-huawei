"""Contrast budgets, signed edge correlation, and the type of ordering constraints."""
from design import *
def custom(mode,seed):
 p=recipe(seed,'dag')
 r=random.Random(seed+714123);c=r.choice;f=r.uniform
 for j,g in enumerate(p['profiles']):
  q=g['params'];g['family']=mode+str(j)
  if mode=='budget':
   g['n']=r.randint(160,475)
   q.update(edges=c([0,0,.14,.28,.54,1.3]),win=f(.34,1.),free=c([.15,.5,.95,1]),locked=0,pin=c([1000,1600,2400,4000]),pout=1800,omu=f(5.5,7.9),osig=f(.24,.91),pinlog=0,bmode=1,hnoise=f(.018,.35),slack=c([1.00055,1.0014,1.0036,1.008,1.023]),L0=r.randint(20,12800),plant=0,gexp=f(.8,2),rmax=1,rcorr=0,gscale=1)
  elif mode=='traits':
   g['n']=r.randint(275,500)
   q.update(edges=c([.55,.96,1.33,2.,3.1,4.2,6.2]),win=f(.21,.69),free=c([0,.1,.2,.35,.65]),qmax=f(65,100),pin=c([500,1000,3500]),slack=f(1.09,1.85),plant=c([0,.05,.13]),gscale=f(.88,1),rmax=f(.84,1),rcorr=f(.0,.22),gexp=c([.78,1,1,1.38,1.7]),ncl=c([5,15,28]),chain=c([0,0,3,5]),chainfrac=f(.1,.37),jitter=f(0,.5),anti=c([0,1,2]),locked=0)
  elif mode=='spread':
   g['n']=r.randint(255,500)
   q.update(edges=c([.12,.68,1.5,2.3,3.,4.8,7.]),win=f(.21,.8),free=c([0,.1,.2,.65,.9]),slack=f(1.15,1.8),omu=f(6.0,8.8),osig=f(.43,1.36),pin=c([300,1500,6000]),ncl=c([4,12,25,80]),span=c([0,0,0,28,70,180]),gscale=f(.84,1),rmax=f(.63,1),rcorr=f(.1,.58),gexp=c([.55,1,1,1.3,2,2.7]),clus=c([0,.12,.25,.36]),plant=c([0,0,.1]),smooth=c([0,.14,.28]),hubs=c([0,.17]))
  else:raise ValueError(mode)
 return p
if __name__=='__main__':
 for a in sys.argv[1:]:
  mode,seed,count=a.split(':');out=Path('bin/meridian')/(mode+seed);assert not out.exists()
  p=custom(mode,int(seed))
  generate(p,int(seed),int(count),str(out),4)
  (out/'design.json').write_text(json.dumps(p,indent=2))
