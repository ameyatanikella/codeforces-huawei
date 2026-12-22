import sys,hashlib
from pathlib import Path
import subprocess as sp
def read(p):return b''.join(sp.check_output(['g++-16','-std=c++23','-E','-P',p]).split())
for name in sys.argv[1:]:
 p=Path('versions/compact/'+name+'.cpp')
 b=p.read_bytes()
 assert read(p)==read('research/sources/former_names/solver_'+name+'.cpp')
 assert len(b)+b.count(b'\n')<=65536 and b'\r' not in b
 print(name,len(b)+b.count(b'\n'),hashlib.sha256(b).hexdigest())
