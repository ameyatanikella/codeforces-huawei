"""Lock fresh 25x4 instance sets. One has the repository's estimated size and
profile mix. The other is an independent collection of large stress cases."""
from pathlib import Path
import sys,random,json,copy
sys.path.insert(0,'research/tools')
from cfbench.families import generate,load_config
base=Path('bin/meridian')
def stress(seed):
 r=random.Random(seed)
 groups=['shared32567','order30256','tight59133','spread65317','high31579','links36301','dag65037','traits80315','loose41137','budget23481','flat64031','wide38681','tough70891']
 profiles=[]
 for i in range(25):
  g=groups[i%len(groups)]
  cfg=json.loads((base/g/'design.json').read_text())
  src=copy.deepcopy(r.choice(cfg['profiles']))
  src['profile']=i+1;src['n']=r.randrange(400,501)
  if 'slot' in src:src['slot']=i+1
  profiles.append(src)
 return dict(format=1,engine='physical',profiles=profiles)
if __name__=='__main__':
 for arg in sys.argv[1:]:
  kind,seed=arg.split(':')
  cfg=load_config() if kind=='mix' else stress(int(seed))
  generate(cfg,int(seed),4,Path('bin/oriel915')/(kind+seed),6)
