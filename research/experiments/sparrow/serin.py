from hollow import *
def serin():return localize(kagu(),1)
def pewee():return localize(kagu(),2)
def shrikebill():return localize(kagu(),3)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'envs("MODE"'not in z and 'hollow.writes'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
