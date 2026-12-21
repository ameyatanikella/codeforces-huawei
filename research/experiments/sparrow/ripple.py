"""Journaled, randomly sampled alternative repairs, measured with
the Kagu mechanics. Model input and outcome have separate lifetimes."""
from kagu import *
from quill import build
def trace(z):
 # Use the same trainer hook with the expanded Kagu signature.
 expr='filter0.select(s,m,d,coin,fraction,invT,price,bump,d+grant>bump'
 old=expr+',win,pressure)'
 assert z.count(old)==1
 z=build(z.replace(old,expr+')'))
 assert z.count(expr+')')==1
 z=z.replace(expr+')',old)
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 sub('raw+coin<=cell.room;', 'raw+coin<=cell.room+.024*scal;')
 sub('  float x[48];','  float x[64];')
 sub('  for(int ix=0;ix<48;ix++)q.x[ix]=trial[ix];','''  for(int ix=0;ix<48;ix++)q.x[ix]=trial[ix];
  double rebate=relief.add(s,m)/scal,amt=qo-rebate,objective=amt-cost*(1./price-1.);
  double cap=relief.strength*relief.limit;
  double keep0=h0-(relief.strength&&i<N&&j<N?relief.rebate[i][j]/scal:0.);
  q.x[48]=clamp(rebate,-1.,1.);
  q.x[49]=clamp(amt,-2.,2.);
  q.x[50]=clamp(objective,-2.,2.);
  q.x[51]=clamp(amt+h0,-.4,.4);
  q.x[52]=clamp(qo+keep0,-.4,.4);
  q.x[53]=clamp(keep0,-.5,1.3);
  q.x[54]=clamp(mx-h1,-.4,.4);
  q.x[55]=clamp(amt+h0+.5*h1,-.3,.3);
  q.x[56]=clamp(double(m.dEi)*2e-6/scal,-1.,1.);
  q.x[57]=clamp(m.dGi*.001*s.invQG/scal,-1.,1.);
  q.x[58]=clamp(qo-.74*coin/scal,-1.3,1.);
  q.x[59]=min(1.,cap/scal);
  q.x[60]=double(relief.strength!=0.);
  q.x[61]=clamp(qo-bump/scal+keep0,-.4,.4);
  q.x[62]=clamp(amt+h0+mx-h1,-.4,.4);
  q.x[63]=clamp(amt+h0-cost*.32,-.28,.28);''')
 # Count with deterministic surrogate as well as time.
 sub('fprintf(stderr,"quill %ld','fprintf(stderr,"ripple %ld')
 return z
if __name__=='__main__':
 z=trace(kagu())
 print('ripple',len(z),flush=True)
 if 'inspect'not in os.environ:
  path=b/'ripple.cpp'
  if path.exists() and z!=path.read_text():
   assert path.read_text()==z.replace("objective=amt-cost","real=amt-cost").replace("clamp(objective,-2.","clamp(real,-2.")
   (b/'ripple_first.cpp').open('x').write(path.read_text())
   path.write_text(z)
  elif not path.exists():path.open('x').write(z)
