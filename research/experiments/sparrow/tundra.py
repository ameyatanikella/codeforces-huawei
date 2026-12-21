"""Two frozen panels for prospective comparisons of placement and repair.
Cross precedence density with the structure and price of handoffs.
Vary each remaining parameter independently of solver performance."""
from indigo import design
from generate import *
def random_panel(seed,tag):
 t=design(seed);r=random.Random(seed+3695);u=r.uniform;pick=r.choice
 for i,g in enumerate(t['profiles']):
  j=i%5;k=i//5
  g['family']=tag+str(i+1);g['n']=r.randint(384,500)if tag=='tundra'or (j+k)%4 else r.randint(155,383)
  h=g['params']
  h.update(edges=[0.,u(.035,.33),u(.38,.92),u(1.,2.6),u(2.8,6.3)][j],
   win=u(.39,1.)if tag=='tundra'else u(.10,.83),free=pick([1.,u(.02,.42),u(.48,.94)]),
   hnoise=pick([.13,.45,1.1,2.3,11.,119.]),
   omu=u(5.4,8.3),L0=r.randint(100,126000),slack=1.+10**u(-1.55,.14),
   qmax=u(29.,100.),qshape=u(.43,1.81),gexp=[u(.41,.9),u(.91,1.16),u(1.38,2.3),u(2.6,4.6),u(5.1,8.9)][k],
   rcorr=u(0,.64),riskanti=pick([1,0]),rmax=u(.59,1),pinlog=pick([0,1]),
   plant=pick([0.,0.,0.,u(.065,.34)]),shared=u(.04,.94),clus=pick([0.,0.,u(.05,.36)]))
  if tag=='prairie':h.update(chain=pick([0,0,3,9]),chainfrac=u(.09,.63),locked=pick([0,0,.008,.025]),span=pick([0,0,0,40,121]),smooth=u(.01,.34))
 return t
if __name__=='__main__':
 for name,seed in [('tundra',68974857),('prairie',44283821)]:
  cfg=random_panel(seed,name)
  p=Path('research/experiments/sparrow')/(name+'.json')
  if p.exists():assert json.loads(p.read_text())==cfg
  else:p.write_text(json.dumps(cfg,indent=2))
  path=Path('bin/sparrow')/name
  if not path.exists():generate(cfg,seed,3,str(path),6)
  assert len(list(path.glob('*.in')))==75
