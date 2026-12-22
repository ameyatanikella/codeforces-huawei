"""Fresh prespecified distribution for transfer tests. Vary four reward
profiles across the precedence groups. No access to judge rows."""
from canyon import make
from generate import *
root=Path(__file__).parent
items=[('headland',60336701),('scree',61552159),('bayfield',64187311),('narrows',65313251)]
def profile(name,seed):
 cfg=make(seed,True);rng=random.Random(seed+91);f=rng.uniform;c=rng.choice
 # 18 mobile jobs sets, four intermediate sets and three tight sets.
 order=list(range(25));rng.shuffle(order)
 for i,a in enumerate(cfg['profiles']):
  k=order[i];x=i//5
  a['family']=name+str(1+i)
  a['n']=rng.randint(392,500) if k<18 else rng.randint(280,482)
  par=a['params']
  par.update(qmax=f(54.,100.),gscale=f(.76,1.),slack=1+10**f(-1.24,.09),rmax=f(.58,1.),
    qshape=f(.55,1.62),zero=c([0.,0.,.005]),rcorr=f(.02,.48),smooth=c([0.,0.,0.,.16]),bmode=c([0,0,1]),
    omu=f(5.64,8.26),omax=c([4000,16800,50000]),L0=rng.randint(3500,94000))
  if k in (3,8,16):par.update(pinlog=1,otail=f(1.2,1.65))
  if k in (2,11):par.update(rcorr=f(.59,.91),riskanti=1,plant=f(.03,.47))
  if k in (5,14):par.update(hubs=f(.10,.34),clus=f(.15,.57),hnoise=f(.22,.55))
  if k in (6,12):par.update(smooth=0,clus=0,locality=0,hubs=0,plant=0,rcorr=0,gscale=1,rmax=1)
  if k in (1,13):par.update(bmode=1,slack=f(1.002,1.049))
  if k>=18:par.update(edges=f(.45,3.5),free=f(0,.38),span=c([0,0,80]),win=f(.13,.47),plant=f(.05,.58))
  if k>=22:par.update(edges=f(3.,8.),win=f(.042,.125),free=f(.03,.23),locked=c([0,.05]),gscale=f(.85,1.),slack=f(1.25,2.),gexp=f(.5,2.))
 rng.shuffle(cfg['profiles'])
 for i,a in enumerate(cfg['profiles']):a['profile']=i+1
 return cfg
def main():
 for name,seed in items:
  cfg=profile(name,seed)
  p=root/(name+'.json')
  if p.exists():assert json.loads(p.read_text())==cfg
  else:
   with p.open('x')as out:out.write(json.dumps(cfg,indent=2)+'\n')
  out=Path('bin/sparrow')/name
  if not (out/'manifest.json').exists():generate(cfg,seed,2,str(out),6)
  assert len(list(out.glob('p*_s0*.in')))==50
  print(name,'ready',flush=True)
if __name__=='__main__':main()
