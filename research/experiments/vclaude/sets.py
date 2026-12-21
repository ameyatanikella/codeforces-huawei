# Fresh sets for vclaude. Dev selects, hold confirms once. Profile
# parameters are perturbed per set so choices cannot fit one model.
import sys,json,random,copy
from pathlib import Path
sys.path.insert(0,'research/tools')
from cfbench.families import generate,load_config
root=Path('bin/stride')
target=json.loads(Path('research/experiments/research_shadow/targets.json').read_text())
def perturbed(seed):
 z=copy.deepcopy(load_config());g=random.Random(seed)
 for fam in z['profiles']:
  t=target[str(fam['profile'])]
  fam['n']=g.randint(max(10,t['Nlo']),min(500,t['Nhi']))
  p=fam['params']
  for k in ['win','edges','gexp','hnoise','ncl','clus','plant']:
   if k in p:
    x=p[k]*g.uniform(.85,1.15)
    if k=='ncl':x=max(1,round(x))
    if k in ('win','clus','plant'):x=min(x,1.)
    p[k]=x
  p['slack']=1+(p['slack']-1)*g.uniform(.82,1.18)
 return z
if __name__=='__main__':
 generate(perturbed(5150091),918273645512,2,root/'vc_dev',8)
 generate(perturbed(7713029),556677889901,2,root/'vc_hold',8)
