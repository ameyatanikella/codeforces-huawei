"""New transfer distributions. No selection by reference or candidate scores.
Directory names are only for tracking seeds in the experimental harness."""
from reserve import *
def suite(kind,seed):
 r=random.Random(seed);rand=r.uniform;pick=r.choice
 profiles=[]
 for i in range(25):
  n=r.randint(345,500) if i%5==0 else r.randint(400,500)
  params=dict(edges=pick([0.,0.25,.5,1.,1.,2.,2.,3.5]),win=rand(.23,1.),free=rand(0,.72),locked=pick([0,0,0,rand(.01,.055)]),hnoise=pick([.18,.47,1.,3.,12.,88.]),omu=rand(5.3,7.6),osig=rand(.42,1.9),otail=0,omax=pick([3000,15000,50000]),qmax=rand(45,100),qshape=rand(.6,1.9),pin=pick([200,1000,4900,10000]),pout=pick([200,2500,6000,9500]),pinlog=pick([1,0]),L0=r.randint(20,16000),slack=rand(1.065,1.95),bmode=pick([0,0,1]),zero=0,gscale=rand(.8,1),gexp=pick([1.,1.,2.,3.,5.]),ncl=r.randrange(4,64),shared=r.random(),clus=rand(0,.5),locality=pick([0,0,rand(.05,.28)]),smooth=pick([0,0,rand(.05,.26)]),hubs=0,rcorr=pick([0,rand(0,.8)]),riskanti=pick([0,1]),rmax=rand(.55,1.),plant=0,chain=0,chainfrac=rand(.10,.65),anti=pick([0,1,2]),jitter=rand(.05,1.1),span=pick([0,0,0,55,110,180]))
  if kind=='path':
   params.update(plant=rand(.28,.85),jitter=rand(.03,1.),chain=pick([0,0,0,4,7,10]),gexp=pick([1.,2.,5.,8.]),gscale=rand(.55,1.),clus=rand(.24,.84),free=rand(0,.34),bmode=0,slack=pick([rand(1.05,1.4),rand(1.45,2.4)]),rcorr=pick([0,0,.5,.9]),riskanti=0)
  elif kind=='loose':
   params.update(free=rand(.58,1.),locked=0,edges=pick([0,0,.25,.5,1.,1.5]),chain=0,gexp=rand(.7,2.),clus=rand(0,.19),smooth=0,gscale=1.,rmax=1.,rcorr=rand(0,.22),locality=0)
  elif kind=='dense':
   params.update(win=rand(.15,.63),free=rand(.0,.32),edges=rand(1,6.5),plant=pick([0,.05,.2,.5]),chain=pick([0,0,0,3,6,8]),span=pick([0,0,40,110]),slack=rand(1.04,1.64))
  elif kind=='market':
   params.update(gexp=rand(1.2,7.5),gscale=rand(.5,1.),riskanti=0,rmax=1.,rcorr=pick([0,0,.5,.9]),clus=rand(.25,.95),hubs=rand(.06,.37),free=rand(.13,.67),plant=pick([0.,0.,.1,.38,.6]))
  elif kind=='simple':
   params.update(win=rand(.35,1.),free=rand(.24,.92),edges=rand(0.,2.6),rcorr=0,clus=0,gexp=1.,gscale=1.,rmax=1.,smooth=0,locality=0,chain=0)
  elif kind=='drift':
   params.update(win=rand(.45,1.),free=rand(.14,.61),edges=rand(.25,2.6),rcorr=rand(.0,.42),plant=rand(0.,.26),chain=pick([0,0,4,7]),gexp=rand(.65,3.),gscale=rand(.85,1.),bmode=0)
  else:raise ValueError(kind)
  profiles.append(dict(profile=i+1,n=n,family=kind,params=params))
 return dict(format=1,engine='physical',profiles=profiles)
if __name__=='__main__':
 for item in sys.argv[1:]:
  kind,seed,count=item.split(':')
  generate(suite(kind,int(seed)),int(seed),int(count),Path('bin/oriel915')/(kind+seed),7)
