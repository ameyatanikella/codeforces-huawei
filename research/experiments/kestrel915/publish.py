from build import *
def finalize(name,z):
 build(name,z,True)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=base()
  if name=='k915a':z=pair(z)
  elif name=='k915b':z=bridge(z)
  else:raise KeyError(name)
  finalize(name,z)
