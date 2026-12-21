"""Check the displayed verdict without altering any per-test protocol.
Decimal inputs and the same values first cast to binary32 can sit on
different sides of a half-millipoint. Keep the displayed verdict."""
from decimal import Decimal as D,ROUND_HALF_UP
import struct
def tally(values,display=None):
 raw=list(map(D,values))
 assert len(raw)==25
 def rounded(x):return x.quantize(D('.001'),rounding=ROUND_HALF_UP)
 def single(x):return D(struct.unpack('f',struct.pack('f',float(x)))[0])
 full=sum(rounded(x)for x in raw)
 low=sum(rounded(single(x))for x in raw)
 if display is None:
  if full!=low:raise ValueError(('Read displayed verdict',full,low))
  return full
 actual=D(display)
 if actual not in (full,low):raise ValueError(('Recheck protocol',actual,full,low))
 return actual
