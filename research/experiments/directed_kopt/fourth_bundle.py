from precise import *
def selection4():
 x={}
 for i,m in [(57,65),(58,4),(59,2049)]:
  z=price(m)
  n='pathlk'+str(i)
  name='measurecost'+n
  dest=root/'bin/sparrow'/(name+'_min.cpp')
  if not dest.exists():checksize(name,z)
  if not dest.exists():continue
  a=dest.read_bytes()
  print(n,'cost',len(a)+a.count(b'\n'))
  if len(a)+a.count(b'\n')<=65536:x[n]=z
 return x
if __name__=='__main__':
 x=selection4()
 if x:check(x);print(commit(x))
