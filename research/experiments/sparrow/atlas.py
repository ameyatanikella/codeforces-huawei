# Generate a separate varied panel whose seeds are disjoint from discovery suites.
from generate import *
def atlas(seed):
 r=random.Random(seed)
 a=r.choice;f=r.uniform
 prof=[]
 widths=[(.03,.3,.1),(.2,.65,.1),(.35,.8,.3),(.55,1.,.55),(.6,1.,1.)]
 for i in range(25):
  n=r.randrange(120,310) if i%5==0 else r.randrange(345,501) if i%3 else r.randrange(235,450)
  l,h,p=widths[i//5]
  free=p if p==1 else f(.0,p)
  arcs=a([0,.1,.35]) if i%5==1 else a([.8,1.,1.4]) if i%5==2 else a([2.,3.,4.5]) if i%5==3 else a([0,.4,1.5,3.,6.,9.])
  axes=dict(plant=0.,gexp=1,gscale=1.,rcorr=0.,rmax=1.,riskanti=0.,qmax=100)
  mode=(i%5+2*(i//5))%5
  if mode==0:axes.update(clus=f(.15,.54),hubs=f(.0,.2),rcorr=.25)
  if mode==1:axes.update(gexp=a([1,2,4,7]),rcorr=f(.25,.72),riskanti=a([0,1]),plant=f(.03,.20),locality=f(.05,.22))
  if mode==2:axes.update(rmax=f(.15,.8),qmax=r.randint(18,86),gexp=a([.6,1,2,5]),chain=r.choice([0,5,9]),chainfrac=.25)
  if mode==3:axes.update(smooth=f(.05,.43),gscale=f(.3,.75),rcorr=f(0,.35),hubs=.2)
  if mode==4:axes.update(gexp=a([.6,1,2]),plant=r.uniform(0,.11))
  params=dict(edges=arcs,win=f(l,h),free=free,locked=a([0.,0.,.02]) if p<1 else 0.,pinlog=a([0,0,1]),bmode=a([0,0,1]),slack=a([1.005,1.03,1.08,1.13,1.23,1.52,1.75]),shared=f(.1,.95),ncl=a([3,7,13,21]),hnoise=a([.4,1.,3.,40.]),L0=r.randrange(1,160000),pin=3500,pout=6000,omax=a([2000,8000,50000]),omu=f(5.5,8.2),osig=f(.42,1.65),otail=a([0,0,0,1.4]),zero=a([0,0,.08]),span=a([0,0,0,50]),**axes)
  prof.append(dict(profile=i+1,n=n,params=params,family='atlas'+str(i+1)))
 return dict(format=1,engine='physical',profiles=prof)
if __name__=='__main__':
 seed=int(sys.argv[1]);name=sys.argv[3]
 cfg=atlas(seed)
 (Path('research/experiments/sparrow')/(name+'.json')).write_text(json.dumps(cfg,indent=2))
 generate(cfg,seed,int(sys.argv[2]),'bin/sparrow/'+name,6)
