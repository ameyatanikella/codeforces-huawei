"""Combine short excursions with weak-join repair pricing."""
from build import *
from combo import combine
def waves(z,flags=0):
 z=combine(z,flags&3)
 if flags&4:
  from focus import focus as cycles
  from resolve import m9
  z=m9(cycles(z,9))
 return z
if __name__=='__main__':
 print({f:len(waves(kagu(),f))for f in range(1,8)})
