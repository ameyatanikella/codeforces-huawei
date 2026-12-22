import subprocess as sp,os,resource,sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
from tempfile import TemporaryDirectory
import csv
d=Path(__file__).resolve().parent
def verify(n):
 b=Path('bin/crest914')/n
 s=str(b)+'-san'
 sp.run(['clang++','-O1','-std=c++23','-fsanitize=address,undefined','-fno-sanitize-recover=all','research/sources/former_names/solver_'+n+'.cpp','-o',s],check=True)
 inputs=sorted(Path('research/tests/ex').glob('*.in'))+sorted(Path('research/tests/tests').glob('*500.in'))+sorted(p for p in Path('bin/stride/crest914_100').glob('*s00*.in') if int(p.stem[1:3]) in [1,2,5,6,10,15,20,23,24])
 with TemporaryDirectory() as t:
  out=Path(t)/'out'
  for p in inputs:
   with p.open() as f,out.open('w') as o:
    sp.run([s],stdin=f,stdout=o,env=dict(os.environ,ROUTE_TL='.55'),timeout=8,check=True)
   assert b'valid: yes' in sp.check_output(['bin/scorer',p,out])
 return n,len(inputs)
with ThreadPoolExecutor(3) as pool:
 for a,n in pool.map(verify,sys.argv[1:]):print(a,n,flush=True)
