import sys,random,json
from pathlib import Path
sys.path.insert(0,'research/experiments/sparrow')
from canyon import make,generate
if __name__=='__main__':
 for i in range(4 if len(sys.argv)==1 else 4+int(sys.argv[1])):
 
  seed=50211385+i*103971
  name='fresh'+str(i)
  models=make(seed,i%2==0)
  r=random.Random(507712*i+24301)
  for j,profile in enumerate(models['profiles']):
   profile['family']=name+'case'+str(j)
   par=profile['params']
   profile['n']=r.randint(170 if i%4>=2 else 340,500)
   if i%4>=2:
    par['gexp']=r.uniform(.65,2.8)
    par['plant']=r.choice([0,0,.16])
    par['win']=r.uniform(.18,1.)
    par['edges']=r.choice([0,.15,.6,1.2,2.6,5.,8.5])
    par['free']=r.choice([.06,.2,.5,1.])
  root=Path('bin/kestrel915')/name
  if not (root/'manifest.json').exists():generate(models,seed,1,str(root),1)
  assert len(list(root.glob('p*.in')))==25