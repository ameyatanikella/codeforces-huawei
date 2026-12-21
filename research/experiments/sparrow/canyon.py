"""Fresh high-mobility inputs. Cross precedence sparsity with availability
of good directed links. The independent second set also tests more
restricted windows and smaller instances. No observed contest labels."""
from indigo import design
from generate import *
def make(seed,open_set):
 rng=random.Random(seed+2841);pick=rng.choice;f=rng.uniform
 cfg=design(seed)
 for k,r in enumerate(cfg['profiles']):
  i=k%5;j=k//5
  r.update(n=rng.randint(415,500)if open_set or (j+i)%3 else rng.randint(127,393),family=('canyon'if open_set else 'lagoon')+str(1+k))
  r['params'].update(edges=[0.,f(.025,.25),f(.31,.79),f(.9,1.6),f(1.72,3.03)][i]if open_set else [0.,f(.05,.48),f(.6,1.9),f(2.,4.),f(4.,9.)][i],
   pin=pick([455,1400,6900,10000]),pinlog=pick([0,0,1]),omu=f(5.5,8.2),
   qmax=f(30,100),otail=pick([0,0,0,1.32]),qshape=f(.45,1.7),
   rcorr=f(.02,.62),riskanti=pick([0,1]),rmax=f(.55,1.),
   gexp=[f(.58,.9),f(.91,1.21),f(1.28,2.3),f(2.5,5.3),f(5.4,11.2)][j],
   L0=rng.randint(150,92000),slack=1.+10**f(-1.53,.03),hnoise=pick([.19,.52,1.1,3.25,10.,80.]),
   shared=f(.05,.91),plant=pick([0.,0.,f(.06,.37)]),chain=pick([0,0,0,0,3,7]),chainfrac=f(.18,.68),anti=pick([-1,0,1]),jitter=f(.12,.82))
  if open_set:r['params'].update(win=f(.56,1.),free=pick([f(0,.22),f(.24,.71),1.]),locked=0,clus=pick([0,0,f(.05,.39)]),locality=pick([0,0,.14]))
  else:r['params'].update(win=f(.07,.58),free=f(.0,.42),span=pick([0,0,60,122]),locked=pick([0,0,.016,.029]),plant=pick([0,.14,.43,.6]),smooth=f(.0,.48))
 return cfg
if __name__=='__main__':
 for key,seed in [('canyon',69023776),('lagoon',38046282)]:
  cfg=make(seed,key=='canyon')
  p=Path('research/experiments/sparrow')/(key+'.json')
  if p.exists():assert json.loads(p.read_text())==cfg
  else:p.write_text(json.dumps(cfg,indent=2))
  target=Path('bin/sparrow')/key
  if not target.exists():generate(cfg,seed,3,str(target),6)
  assert len(list(target.glob('p*_s0?_*.in')))==75
