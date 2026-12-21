"""Heavy-tailed, planted and clustered families. Cover small through large
instances, easy through adversarial interactions. No named official cases."""
from generate import *
def design(seed):
 rng=random.Random(seed+633);f=rng.uniform;pick=rng.choice
 families=[]
 for i in range(25):
  j=i%5;k=i//5
  n=rng.randint(390,500) if (j*2+k)%4 else rng.randint(110,368)
  group=pick([4,7,11,16,21,42])
  opts=dict(edges=[0,f(.05,.52),f(.65,1.42),f(1.5,3.7),f(4.2,8.9)][j],
   win=pick([.13,.27,.5,.72,.89,1]),free=pick([0,.03,.2,.35,.71,1.]),span=pick([0,0,0,100,35]),
   locked=pick([0,0,.018]),hnoise=pick([.43,.72,1.8,5.8,94.]),
   omu=f(5.1,8.1),osig=f(.71,1.79),otail=pick([0,0,1.09,1.25,1.42]),omax=pick([3200,6000,25000,50000]),
   qmax=f(40,100),qshape=f(.42,1.91),pin=pick([200,1000,6500,10000]),pout=pick([500,7000]),pinlog=pick([0,1,1]),
   L0=pick([rng.randrange(1,10000),rng.randrange(110000,200001)]),slack=f(1.01,1.45) if j%2 else f(1.05,2.27),
   bmode=pick([0,1]),gscale=f(.58,1.),gexp=pick([.85,1.,2.3,4.,6.7,8.1]),ncl=group,shared=f(0,1),
   clus=pick([0,0,.27,.5,.74,.86]),locality=pick([0,0,0,.31]),smooth=pick([0,0,0,.28,.46]),
   hubs=pick([0.,0.,.21]),rcorr=pick([0,0,f(.2,.8)]),riskanti=pick([0,1]),rmax=f(.48,1.),
   plant=[0,0,f(.1,.36),f(.38,.58),f(.63,.91)][k],jitter=f(.02,.88),anti=pick([-1,0,1]),
   chain=pick([0,0,0,3,7,10]),chainfrac=f(.22,.9))
  families.append(dict(profile=i+1,n=n,family='clustered'+str(i+1),params=opts))
 return dict(format=1,engine='physical',profiles=families)
if __name__=='__main__':
 name=sys.argv[3];seed=int(sys.argv[1]);config=design(seed)
 (Path('research/experiments/sparrow')/(name+'.json')).write_text(json.dumps(config,indent=2))
 generate(config,seed,int(sys.argv[2]),'bin/sparrow/'+name,6)
