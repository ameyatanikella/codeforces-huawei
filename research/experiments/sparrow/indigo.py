"""Independent validation. Randomize job statistics, transitions, and
constraints separately within five families of precedence density."""
from generate import *
def design(seed):
 rng=random.Random(seed);choice=rng.choice;f=rng.uniform
 families=[]
 for i in range(25):
  j=i%5; k=i//5
  n=rng.randint(396,500) if (j+k)%4 else rng.randint(170,389)
  group=choice([2,5,12,25,70])
  opts=dict(edges=[0,f(.07,.6),f(.7,1.43),f(1.8,3.4),f(4.,9.)][j],
   win=[f(.10,.29),f(.3,.55),f(.42,.78),f(.6,.92),1][k],
   free=[f(0.,.14),f(.03,.29),f(.14,.51),f(.42,.90),1.][k],
   locked=0. if k>2 else choice([0.,0.,.012,.037]),hnoise=choice([.53,1.,1.8,5.8,80.]),
   omu=f(4.8,8.9),osig=f(.43,1.78),otail=choice([0,0,0,1.22]),omax=choice([2800,4800,15000,50000]),
   qmax=f(27.,100.),qshape=f(.43,2.),pin=choice([135,2000,10000]),pout=choice([500,7800,10000]),pinlog=choice([0,0,1]),
   L0=rng.randrange(1,170000),slack=f(1.01,1.89),bmode=choice([0,0,1]),zero=choice([0,0,.03]),
   gscale=f(.58,1.),gexp=choice([.61,.84,1.,1.36,2.,4.,7.]),ncl=group,shared=f(0,1),
   clus=choice([0,.095,.21,.48,.52]),locality=choice([0,0,.13,.28]),smooth=choice([0,0,.12,.32]),
   hubs=choice([0.,0.,.145,.28]),rcorr=f(0,.68),riskanti=choice([0,1]),rmax=f(.34,1.),plant=choice([0,0,0,.06,.22]))
  families.append(dict(profile=1+i,n=n,family='holdout'+str(1+i),params=opts))
 return dict(format=1,engine='physical',profiles=families)
if __name__=='__main__':
 name=sys.argv[3];seed=int(sys.argv[1])
 config=design(seed)
 (Path('research/experiments/sparrow')/(name+'.json')).write_text(json.dumps(config,indent=2))
 generate(config,seed,int(sys.argv[2]),'bin/sparrow/'+name,6)
