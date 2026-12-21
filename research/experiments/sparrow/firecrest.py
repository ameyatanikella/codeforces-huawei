from latch import *
def firecrest():return travel(kagu(),2)
def flycatcher():return travel(kagu(),128)
def wagtail():return travel(kagu(),2176)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and 'latch.show'not in z
  for tag in 'asked paid deep opened attempts direct later checks continued'.split():assert 'latch.'+tag not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
