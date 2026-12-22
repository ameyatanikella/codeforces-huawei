"""Combine only components that have passed a standalone reconstruction audit."""
from matched import compare as show_paired
import duplex,conveyor
from marketrelease import *
def versions():
 # Add a reciprocal exchange to normal repair. The matching and variable
 # carrier variants share the original two-way, small-width closure.
 return {
  'pathlk45':conveyor.compose(4098),
  'pathlk46':prepared(2,duplex.prototype(mode=2)),
  'pathlk47':duplex.prototype(mode=2,parent=(root/'research/sources/former_names/solver_pathlk40.cpp').read_text())
 }
def run_release():
 assert len(read(['lkconveyorproof']))==17
 assert 'checks 'in(j/'validate_compound.log').read_text()
 assert 'full checks 1041589'in(j/'carrier.log').read_text()
 x=versions()
 if not all((g/n).exists()for n in x):
  for n in list(x):
   label='measurejoins'+n
   dst=root/'bin/sparrow'/(label+'_min.cpp')
   if not dst.exists():checksize(label,x[n])
   z=dst.read_bytes()
   if len(z)+z.count(b'\n')>65536:
    print('too large for submission',n)
    del x[n]
 return commit(x)
if __name__=='__main__':print(run_release())
