"""Independent budget stress tests. Supply an explicit low-cost witness
for every generated instance. Keep all seeds, even unfavorable outcomes."""
from indigo import design as previous
from generate import *
def design(seed):
 rng=random.Random(seed+901);f=rng.uniform;pick=rng.choice
 panels=previous(seed)
 for i,r in enumerate(panels['profiles']):
  j=i%5;k=i//5
  r['n']=rng.randint(270,500)
  r['family']='limited'+str(i+1)
  r['params'].update(hnoise=f(.016,.07) if k==0 else f(.03,.10*k),
      slack=1+f(.002,[.009,.015,.026,.042,.08][k]),bmode=1,
      L0=rng.randint(10,110000),free=pick([1.,f(.0,.3),f(.3,.7)]),
      win=f(.18,.94),bands=pick([0,0,0,0,0,0,32,88]),span=pick([0,0,0,25,90]),
      locked=pick([0.,0.,0.,.01,.025]) if j else 0.,
      pinlog=pick([0,0,1]),pin=pick([350,2000,10000]),pout=pick([550,2400,10000]))
 return panels
if __name__=='__main__':
 name=sys.argv[3];seed=int(sys.argv[1])
 config=design(seed)
 (Path('research/experiments/sparrow')/(name+'.json')).write_text(json.dumps(config,indent=2))
 generate(config,seed,int(sys.argv[2]),'bin/sparrow/'+name,6)
