from brass import *
def swallow():return fuse(kagu(),1)
def merganser():return fuse(kagu(),0)
def rosella():return fuse(kagu(),1|8)
if __name__=='__main__':
 for k in sys.argv[1:]:
  s=globals()[k]()
  assert '++clips' not in s and 'envs("MODE"'not in s
  print(k,len(s))
  if 'inspect' not in os.environ:squeeze(k,s,565,67400)
