"""Check the effect estimates on different operators. No runtime choice by input."""
from firstdesign import *
def choices():
 # Keep P65's direct continuation after paid moves.
 t=base65()
 g=frontierstack.design(16384,t)
 first=policy(g,changes=1.82,cooling=.091,relief=.73,price=.35,depth=9,gate=.91,reflect=.461,late=1.5)
 # Compare to a small coordinated change confined to the running P65 walk.
 second=policy(t,changes=1.82,cooling=.088,relief=.78,price=.35,depth=10,gate=.87,reflect=.44)
 # P47's carried string with only the internal (rescue) continuation. Add
 # the competing-arc subsearch. Do not select the variant on the judge.
 b=base65(moves(two=False))
 third=policy(b,changes=1.74,cooling=.098,relief=.71,price=.45,depth=8,gate=.92,reflect=.46,late=1.5)
 return {i:compact(z) for i,z in enumerate([first,second,third],87)}
if __name__=='__main__':
 assert 'verified 26018' in (j/'validate_circuit.log').read_text()
 packgroup(choices(),'balanced14')
