from group_moves import *
from packed_release import shorten,trim_numbers,checksize
sys.path.insert(0,str(k))
import lookahead,frontierstack,torque,pivotal
def options():
 return {60:lookahead.build(mode=2),61:frontierstack.design(mode=24736),62:torque.build(plan=1024),63:pivotal.build(mode=529)}
def release5():
 x={}
 for i,z in options().items():
  n='pathlk'+str(i)
  if len(z)>=123000:z=trim_numbers(shorten(z))
  name='measurev5'+n
  dest=root/'bin/sparrow'/(name+'_min.cpp')
  if not dest.exists():checksize(name,z)
  if not dest.exists():continue
  a=dest.read_bytes();size=len(a)+a.count(b'\n')
  print(n,'cost',size)
  if size<=65536 and len(x)<3:x[n]=z
 return x
if __name__=='__main__':
 x=release5()
 if x:check(x);print(commit(x))
