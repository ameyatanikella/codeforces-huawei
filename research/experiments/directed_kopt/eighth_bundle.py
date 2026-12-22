from seventh_bundle import *
from packed_release import trim_numbers,shorten,checksize
import precise,mosaic
def together():
 a=frontierstack.design(24736,precise.narrow())
 c=heatstrip.design(frontierstack.design(16384),128)
 assert not ('abort();' in c or 'abort();' in a)
 return {69:trim_numbers(shorten(a)),70:c,71:mosaic.build(128)}
def pack8():
 x={}
 for i,z in together().items():
  if i==71 and ('checked' not in (j/'validate_mosaic.log').read_text()or 'strict improvements' not in(j/'mosaic_retest.log').read_text()):continue
  n='pathlk'+str(i);q='sized8'+n
  dest=root/'bin/sparrow'/(q+'_min.cpp')
  if not dest.exists():checksize(q,z)
  if not dest.exists():continue
  data=dest.read_bytes()
  size=len(data)+data.count(b'\n')
  print('measured',n,len(z),size)
  if size<=65536:x[n]=z
 if x:check(x);print(commit(x))
if __name__=='__main__':
 from sequential import run
 run('tracecut validate_closure:revalidate_closure')
 pack8()
