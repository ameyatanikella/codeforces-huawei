"""Use only the common minifier and release checks. Input must be constructed from Dunlin."""
from lab import *
import shutil
def publish(batch,goal=65980):
 base()
 for n,z in batch.items():
  assert not (g/n).exists()and not (g/(n+'.cpp')).exists()
  assert 'STUDY' not in z and 'struct Filter{' in z and 'filter0.select('in z
  assert z!=base()
 sys.path.insert(0,'research/experiments/sparrow')
 from workshop import release
 release(batch,level=618,goal=goal)
 for n,z in batch.items():
  text=root/'research/sources/former_names'/('solver_'+n+'.cpp')
  assert text.read_text()==z
  shutil.copyfile(root/'versions/compact'/(n+'.cpp'),g/(n+'.cpp'))
  shutil.copy2(root/'bin/sparrow'/(n+'_min'),g/n)
  print(n,digest(g/(n+'.cpp')),flush=True)
