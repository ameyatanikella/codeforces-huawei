from census import *
def waxwing():return indexed(kagu(),5)
def tinamou():return indexed(kagu(),37|256)
def auklet():return indexed(kagu(),5|1024)
if __name__=='__main__':
 for nm in sys.argv[1:]:
  z=globals()[nm]()
  assert 'envs("MODE"' not in z and 'chronicle.show' not in z and '++roots'not in z
  print(nm,len(z))
  if 'inspect'not in os.environ:squeeze(nm,z,565,67400)
