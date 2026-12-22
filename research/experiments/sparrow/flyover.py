"""Keep Kagu's walk including Pivot, Arch and the final Band sweep."""
from glissade_mini import *
import re
from pathlib import Path
def bare(mode,origin=None,mid=False):
 z=kagu()if origin is None else origin
 if mode!=0:z=insert(z,mode)
 if mid:z=medium_gate(z)
 return z

def specialize(z,m):
 if not m:return z
 a=z.index('struct Skylift{')
 end=z.index('struct Filter{',a);t=z[a:end]
 def sub(x,y):
  nonlocal t
  assert t.count(x)==1,(x,t.count(x))
  t=t.replace(x,y)
 sub('mode&128?4:3+path.range(24)','4'if m&128 else '3+path.range(24)')
 sub('mode&16?4:mode&32?6:5',str(4 if m&16 else 6 if m&32 else 5))
 sub('mode&256?1:4',str(1 if m&256 else 4))
 sub('mode&2048?2:path.range(3)','2'if m&2048 else 'path.range(3)')
 sub('mode&2?0.:(mode&4?1.45:mode&8?.72:1.)/invT','0.'if m&2 else ('1.45'if m&4 else '.72'if m&8 else '1.')+'/invT')
 sub('||(mode&512)','||true'if m&512 else '')
 sub('K=8', 'K='+str(4 if m&16 else 6 if m&32 else 5))
 sub(f'static constexpr int mode={m};','')
 z=z[:a]+t+z[end:]
 return z.replace('soft&&(skylift.mode&1)&&','soft&&').replace('(skylift.mode&1024?.72:.962)','.72'if m&1024 else '.962').replace('skylift.mode&64?.012:.036','.012'if m&64 else '.036')
def make(m):
 z=specialize(bare(m),m)
 assert 'skylift.mode'not in z and 'glide %'not in z
 return z
if __name__=='__main__':
 for name in sys.argv[1:]:
  assert not (b/(name+'.cpp')).exists()
  if name=='glidefull':save(name,bare(None))
  else:
   m=dict(tody=1)[name]
   squeeze(name,make(m),616,64000)
