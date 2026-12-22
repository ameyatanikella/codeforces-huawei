from common import *
from inputs import panel,generate
if __name__=='__main__':
 for name,seed in [('nine',70016909),('ten',99882071),('eleven',51409547),('twelve',36978717)]:
  settings=panel(seed)
  # Heavier panels for the long moves, with fresh and disjoint sibling seeds.
  rand=random.Random(seed+1)
  for rec in settings['profiles']:
   rec['n']=rand.randint(405,500)
  generate(settings,seed+63,2,str(g/name),6)
  print(name,'ok',flush=True)
