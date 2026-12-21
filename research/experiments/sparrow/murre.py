"""Select once on the three development panels, before validation starts.
Murre uses Skua's repair selector. Redpoll uses the Quill reward selector."""
from skua import *
from gradient import combine
from gradient_holdout import load,fixed,study,names
import json
def select():
 rows=load(study);assert len(rows)==1200
 result={names[j]:('hi' if t>0 else 'lo')for j,t in fixed(rows).items()}
 print('development choices',result,flush=True)
 assert 0<len(result)<=5
 p=d/'murre.json'
 if p.exists():assert result==json.loads(p.read_text())
 else:p.write_text(json.dumps(result,sort_keys=True,indent=2)+'\n')
 return result
def murre():return combine(skua(),json.loads((d/'murre.json').read_text()))
def redpoll():return combine(common(plume()),json.loads((d/'murre.json').read_text()))
if __name__=='__main__':
 if 'select' in sys.argv:select()
 else:
  for name in sys.argv[1:]:
   z=globals()[name]()
   assert 'testBit('not in z and 'gradientMask'not in z
   squeeze(name,z,565,67400)
