from fulvetta import fulvetta as redshank, pintail as petronia, roller as sunbittern
from kagu import *
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}') and 'envs("MODE"'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
