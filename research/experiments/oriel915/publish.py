"""Create an auditable single file for GNU C++23 from the readable solver."""
from thin import *
import re,ast,hashlib,csv
sys.path.insert(0,'research/experiments/kestrel915')
import dictionary as pack
pack.b=B;sys.path.insert(0,str(D))
def compile_check(name,compressed):
 out=B/name
 with open(B/(name+'.build'),'w') as w:
  r=sp.run(['g++-16','-std=c++23','-O2','-Wall','-Wextra','-Wno-unused-parameter',compressed,'-o',out],stdout=w,stderr=w)
 if r.returncode:
  print((B/(name+'.build')).read_text()[:1200]);r.check_returncode()
 for case in Path('research/tests/ex').glob('*.in'):
  tmp=B/(name+'.sample')
  with case.open() as f,tmp.open('w') as o:sp.run([out],env=dict(os.environ,ROUTE_TL='.085'),stdin=f,stdout=o,check=True,timeout=6)
  sp.check_output([B/'scorer',case,tmp])
def release(name,z,level=582,goal=66850,write=True):
 target=Path('versions/compact',name+'.cpp');src=S/('solver_'+name+'.cpp')
 assert not (target.exists() or src.exists()),name
 assert not any(word in z for word in ['"TRIAL"','"MODE"','fprintf(stderr','abort();','"START"'])
 pack.squeeze(name,z,level,goal)
 compressed=B/(name+'_min.cpp')
 metadata=compressed.with_suffix('.map')
 m=ast.literal_eval(metadata.read_text())
 keep='always_inline duration_cast duration nanoseconds time_since_epoch find iota accumulate partial_sum size_t vector_size class alignof __builtin_ctz __builtin_ctzll __builtin_popcount __builtin_popcountll __builtin_expect __builtin_clz __builtin_clzll __builtin_prefetch __builtin_memcmp __vector_size__ __attribute__ exp2 log2 log10 float_t roundf'.split()
 if 'time_since_epoch' in z:keep.append('count')
 rem={m.pop(k):k for k in keep if k in m}
 if rem:
  compressed.write_text(pack.ps.lex.sub(lambda x:rem.get(x[0],x[0]),compressed.read_text()))
  metadata.write_text(repr(m))
 code=Path('research/experiments/sparrow/lexcmp.py').read_text().replace('bin/sparrow',str(B))
 sp.run([sys.executable,'-c',code,name],check=True)
 raw=compressed.read_bytes()
 size=len(raw)+raw.count(b'\n')
 assert size<=65536 and b'\r' not in raw,size
 compile_check(name,compressed)
 if write:
  for p,b in [(target,raw),(src,z.encode())]:
   with p.open('xb')as f:f.write(b)
 print(name,'bytes (CRLF)',size,'sha256',hashlib.sha256(raw).hexdigest(),flush=True)
def budget(z,tl='4.82'):
 return one(z,'"ROUTE_TL","4.75"','"ROUTE_TL","'+tl+'"').replace('The hard CPU target stays at 4.75 s','The CPU target is '+tl+' s')
if __name__=='__main__':
 for name in sys.argv[1:]:
  import candidates
  release(name,getattr(candidates,name)())
