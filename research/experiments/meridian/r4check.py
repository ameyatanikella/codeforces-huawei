from publish import *
sys.path.insert(0,str(D.resolve()))
from cpu import cpumany,published
import inspect
from hashlib import sha256
def original():
 ref=Path('research/sources/former_names/solver_apexr4b.cpp').read_bytes()
 assert sha256(ref).hexdigest()=='3ababcdd932eace45257685e98868426a21bce0edf73e6c1721ea11ae828bedc'
 return ref.decode()
def r4build(name,z):
 # The preamble of R4b contains an additional SIMD helper.
 a=inspect.getsource(compact).replace('duration_cast duration', 'wpRunSimd duration_cast duration')
 scope=dict(compact.__globals__)
 exec(a,scope)
 scope['compact'](name,z)
if __name__=='__main__':
 z=original()
 if 'base' in sys.argv:
  cpumany({'r4raw':z})
  compile_one('r4raw',z)
 if 'compact' in sys.argv:r4build('mr57',z)
