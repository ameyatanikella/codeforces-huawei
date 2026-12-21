from generate import *
def design(master):
 r=random.Random(master)
 a=r.choice;f=r.uniform
 prof=[]
 for i in range(25):
  n=r.randint(*a([(230,369),(380,500),(370,500),(430,500),(110,250)]))
  if i<5:n=r.randint(420,500)
  free=a([0,0,0,.1,.25,.5]) if i>=5 else f(.4,1.)
  hnoise=a([.6,1.5,4.,50.])
  edges=a([0,0,.2,.5,1,1.4,2,2.6,4,7,9]) if i>=5 else a([0,.4,.9])
  power=a([.55,.9,1,1.25,2,4,7])
  plant=a([0,0,.08,.19,.26,.33]) if i>=5 else 0.
  params=dict(edges=edges,win=f(.1,.95) if i>=5 else f(.5,1.),free=free,gexp=power,rcorr=f(0,.66),riskanti=a([1,0]),clus=a([0,.15,.35,.5]),locality=a([0,.05,.2]),pinlog=a([0,0,0,1]),plant=plant,shared=f(.0,.95),ncl=a([4,9,19,48]),hnoise=hnoise,slack=f(1.05,1.6),rmax=f(.55,1.),gscale=f(.53,1.),L0=a([2000,15000,120000]),pin=400,omu=6.2,osig=f(.55,1.35),omax=4500,pout=1000,bmode=a([1,0,0,0]),locked=a([0,0,0,.02,.06]) if i>=5 else 0.,smooth=a([0,0,.1,.3]),hubs=a([0,0,.25]),qmax=a([50,100,85]))
  prof.append(dict(profile=i+1,n=n,params=params,family='mix'+str(i+1)))
 return dict(format=1,engine='physical',profiles=prof)
if __name__=='__main__':
 seed=int(sys.argv[1])
 cfg=design(seed)
 generate(cfg,seed,int(sys.argv[2]),'bin/sparrow/'+sys.argv[3],6)
 Path('research/experiments/sparrow/'+sys.argv[3]+'.json').write_text(json.dumps(cfg,indent=2))
