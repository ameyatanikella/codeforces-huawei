from pathlib import Path
import csv,hashlib,sys
for name in sys.argv[1:]:
 p=Path('bin/meridian',name+'.txt') if name.startswith('time_') else Path('versions/compact',name+'.cpp')
 v=p.read_bytes();h=2166136261
 for t in v:h=((h^t)*16777619)&0xffffffff
 digest=hashlib.sha256(v).hexdigest()
 if not name.startswith('time_'):
  assert v==Path('bin/meridian',name+'_min.cpp').read_bytes()
  assert any(x[0]==name and x[-1]==digest for x in csv.reader(open('research/experiments/meridian/smoke.tsv'),delimiter='\t'))
 print(p,len(v),len(v)+v.count(b'\n'),hex(h)[2:])
