"""Schedule joint conditional route samples with different overlap
bounds and with optional weak-link prices. Always judge the legal
incumbent on actual objective. Preserve the final beam."""
from glissade_mini import *
fields=dict(cotinga=1,sunangel=17,greenlet=513)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=narrowed(fields[name]);print(name,len(z),fields[name])
  assert 'glide %'not in z and 'envs("MODE"'not in z and z.count('{')==z.count('}')
  if 'inspect'not in os.environ:squeeze(name,z,572,67400)
