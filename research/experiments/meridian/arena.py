"""Hard mixed held-out families. Sample multiple siblings for confirmation."""
from design import *
def arena(seed,kind):
 p=recipe(seed,'dag')
 r=random.Random(seed+781247);c=r.choice;f=r.uniform
 for i,g in enumerate(p['profiles']):
  x=i//5;y=i%5
  g['family']=kind+'_'+str(i)
  g['n']=r.randint(377,500) if kind!='scale' else r.randint(138+54*x,244+56*x)
  q=g['params']
  q.update(edges=c([[0,0,.04,.07],[.13,.27,.48,.54],[.66,.9,1.12,1.5],[1.65,1.95,2.3,2.6],[2.85,3.5,4.2,6.3]][y]),span=c([0,0,0,0,88,186]),pin=c([150,2000,5000,10000]),pout=3200,omu=f(5.85,8.75),osig=f(.23,1.02),omax=c([2500,5500,15000,50000]),pinlog=0,win=f(.4,1),free=c([.08,.23,.59,.89,1,1]),locked=0,qmax=f(76,100),qshape=f(.73,1.1),L0=r.randint(120,42000),hnoise=c([.32,1.1,2.6,4.,9.,71.]),bmode=c([0,0,1]),slack=f(1.13,1.91),gscale=1,gexp=c([.74,.94,1.,1.,1.45,1.85,2.61]),rcorr=f(.0,.12),riskanti=c([0,1]),rmax=f(.82,1.),ncl=c([4,14,23,60]),shared=f(.32,1.),hubs=0.,plant=0.,clus=0.,smooth=0.,locality=0.,chain=0)
  if x==1:q.update(gexp=f(2.4,5.3),hnoise=f(1.35,7.0))
  if x==2:q.update(clus=f(.15,.37),plant=c([0,0,.068]),shared=f(.65,1.))
  if x==3:q.update(locality=f(.03,.14),smooth=f(.05,.15),hubs=c([.12,.22,0]),rmax=1.)
  if x==4:q.update(gexp=1,rcorr=f(.15,.36),gscale=f(.87,1),win=f(.2,.6),free=f(.17,.67))
  if kind=='loose':q.update(free=c([1.,.98,.91]),win=1.,locked=0,slack=f(1.3,2.24))
  elif kind=='high':q.update(gscale=1.,free=c([.18,.37,.6,.84,1]),qmax=100,qshape=1,osig=f(.56,1.04),bmode=0,rmax=1.)
  elif kind=='tight':q.update(free=f(0,.3),win=f(.14,.54),locked=c([0,0,.008,.025]),slack=f(1.16,1.8),gexp=f(1,2.6),rmax=1)
  elif kind=='flat':q.update(gscale=1.,rmax=1.,gexp=1.,rcorr=0,clus=0,hubs=0,smooth=0,plant=0,locality=0,qmax=100,qshape=1)
  elif kind not in ['shared','scale']:raise ValueError(kind)
 return p
if __name__=='__main__':
 for a in sys.argv[1:]:
  mode,seed,count=a.split(':');out=Path('bin/meridian')/(mode+seed);assert not out.exists()
  p=arena(int(seed),mode)
  generate(p,int(seed),int(count),str(out),6)
  (out/'design.json').write_text(json.dumps(p,indent=2))
