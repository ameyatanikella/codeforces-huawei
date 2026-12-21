from pendulum import *
def honeyguide():return vary(kagu(),1)
def rosefinch():return vary(kagu(),2)
def thrasher():return vary(kagu(),4)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=globals()[name]()
  assert z.count('{')==z.count('}')and 'getenv("MODE")'not in z and 'pn.verified'not in z
  print(name,len(z),flush=True)
  if 'inspect'not in os.environ:squeeze(name,z,565,67400)
