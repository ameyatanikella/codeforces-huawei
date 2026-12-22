"""First family-level prediction. Decisions set before the second group runs."""
from twelfth_bundle import *
def moves(shuttle=True,two=False,corridor=False,sweep=True,parent=None):
 z=parent or precise.narrow()
 if not two:
  z=cut(z,'struct TwoStrings{','static bool retried;')
  z=z.replace('two.phase=frac;','').replace('if(depth&&two.search(s,w,g,room,price,pressure,depth))return true;','')
  assert 'two.' not in z
 if not shuttle:
  z=cut(z,'struct Shuttle{','static void anneal(State&s')
  z=cut(z,'   if(soft&&!(iters&2047)){','   if(soft&&frac>=archStart')
  z=z.replace('RNG grow(rng.s^0xc0371793ULL);','')
 if corridor:z=corridorfill.build(2,z)
 if sweep:z=frontierstack.design(16384,z)
 return z
def policy(z,changes=1.62,cooling=.076,relief=.76,price=.58,depth=9,gate=.72,late=2,reflect=.385,window=.959):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('.72*(.45+frac)',f'{gate}*(.45+frac)')
 sub('factor=1.82,initprice=.35,pEnd=0.747;',f'factor={changes},initprice={price},pEnd=0.747;')
 sub('fade=.058;',f'fade={cooling};')
 sub('  strength=.855;',f'  strength={relief};')
 sub('if(frac>=.12&&frac<.959)',f'if(frac>=.12&&frac<{window})')
 sub(' double reflect=.385;',f' double reflect={reflect};')
 if late!=2:
  expr={1.5:'u*sqrt(u)',3:'u*u*u'}[late]
  sub('control*pow(2.0/.075,u*u);',f'control*pow(2.0/.075,{expr});')
 sub('   layers=frac<.44?12:12;',f'   layers={depth};')
 assert 'STUDY' not in z
 return z
def compact(z):return trim_numbers(shorten(z))
def choices():
 x={84:policy(moves()),
    85:policy(moves(shuttle=False,corridor=True),changes=1.54,cooling=.086,relief=.68,price=.68,depth=8),
    86:policy(moves(shuttle=True,two=True),changes=1.68,cooling=.071,relief=.805,price=.48,depth=10)}
 return {n:compact(z)for n,z in x.items()}
if __name__=='__main__':
 assert 'verified' in (j/'verify_active.log').read_text()
 packgroup(choices(),'early13')
