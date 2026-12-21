import sys,json,random,copy
from pathlib import Path
sys.path.insert(0,'research/tools')
from cfbench.families import generate,load_config
root=Path('bin/stride')
def suites():
 models=load_config()
 # Stratified two per family per suite. Holdout sizes and generator
 # conditions move independently within predeclared intervals.
 generate(models,864171920417,2,root/'dev50',8)
 z=copy.deepcopy(models);g=random.Random(346092271)
 target=json.loads(Path('research/experiments/research_shadow/targets.json').read_text())
 for fam in z['profiles']:
  t=target[str(fam['profile'])]
  fam['n']=g.randint(max(10,t['Nlo']),min(500,t['Nhi']))
  p=fam['params']
  for k in ['win','edges','gexp','hnoise','ncl','clus','plant']:
   if k in p:
    x=p[k]*g.uniform(.86,1.14)
    if k=='ncl':x=max(1,round(x))
    if k in ('win','clus','plant'):x=min(x,1.)
    p[k]=x
  p['slack']=1+(p['slack']-1)*g.uniform(.83,1.17)
 generate(z,727190623301,2,root/'blind50',8)
if __name__=='__main__':suites()
