"""Compile the submitted code of both controls and verified, stripped
development candidates identically. Do not publish until gates clear."""
from publish import *
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import shutil,hashlib,importlib
dest=B/'localprod'
def source(name):
 if name=='surge':
  import surge
  return surge.surge()
 if name=='steady':
  import steady
  return steady.steady(steady.hot(flags=31))
 from choices import choose
 return choose(name)
def control(k):
 src=Path('versions/compact')/(k+'.cpp')
 if (dest/k).is_file()and src.stat().st_mtime<(dest/k).stat().st_mtime:return
 with (dest/(k+'.build')).open('w')as fp:
  sp.run(['g++-16','-std=c++23','-O2','-Wall','-Wextra','-Wno-unused-parameter',src,'-o',dest/k],stdout=fp,stderr=fp,check=True)
 print(k,'baseline',hashlib.sha256(src.read_bytes()).hexdigest(),flush=True)
def prep(name):
 z=source(name)
 if (B/(name+'.cpp')).is_file():assert trial(z)==(B/(name+'.cpp')).read_text(),name
 z=budget(z,'4.84')
 temp='local_'+name
 for goal in [65750,64700,63500]:
  try:
   release(temp,z,600,goal,write=False)
   break
  except AssertionError:
   if goal==63500:raise
 shutil.copy2(B/temp,dest/name)
 print(name,'packed',flush=True)
def install(tag,name):
 src=S/('solver_'+tag+'.cpp');out=Path('versions/compact')/(tag+'.cpp')
 tmp=B/('local_'+name)
 assert not src.exists()and not out.exists()
 assert tmp.with_suffix('.cpp').read_text()==budget(source(name),'4.84')
 assert tmp.read_bytes()==(dest/name).read_bytes()
 raw=(B/('local_'+name+'_min.cpp')).read_bytes()
 size=len(raw)+raw.count(b'\n')
 assert size<=65536
 with src.open('xb')as f:f.write(tmp.with_suffix('.cpp').read_bytes())
 with out.open('xb')as f:f.write(raw)
 print(tag,'released',size,hashlib.sha256(raw).hexdigest())
if __name__=='__main__':
 if sys.argv[1]=='install':install(*sys.argv[2:])
 else:
  dest.mkdir(exist_ok=True)
  with ThreadPoolExecutor(2) as pool:
   jobs=[pool.submit(control,k)for k in ['kagu','dunlin']]
   for name in sys.argv[1:]:prep(name)
   for j in jobs:j.result()
