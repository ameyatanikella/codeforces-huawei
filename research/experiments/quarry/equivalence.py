from pathlib import Path
import subprocess as sp,sys
from concurrent.futures import ThreadPoolExecutor
d=Path('bin/quarry/tests');d.mkdir(exist_ok=True)
names=sys.argv[1:] or ['quarry','strata36','contrast36']
def build(pair):
 name,packed=pair
 src=(Path('versions/compact')/(name+'.cpp')) if packed else Path('research/sources/former_names')/('solver_'+name+'.cpp')
 s=src.read_text()
 target=d/(name+str(int(packed)))
 key='#else\nstatic double elapsed(){'
 assert s.count(key)==1
 s=s.replace(key,key+'static long long step=0;return .00029*(++step);')
 test=target.with_suffix('.cpp')
 test.write_text(s)
 sp.run(['clang++','-std=c++23','-O3','-march=native',test,'-o',target],check=True)
def compare(params):
 name,f=params
 results=[]
 for i in range(2):
  dest=d/('%s_%s%d.out'%(name,f.stem,i))
  with f.open('rb') as raw,dest.open('wb') as out:
   sp.run([d/(name+str(i))],stdin=raw,stdout=out,timeout=20,check=True)
  result=sp.check_output(['bin/scorer',f,dest],text=True)
  assert result.startswith("valid: yes")
  results.append(dest.read_bytes())
 assert results[0]==results[1],(name,f)
 return True
with ThreadPoolExecutor(4) as pool:
 list(pool.map(build,[(n,i)for n in names for i in range(2)]))
files=sorted(Path('research/tests/ex').glob('*.in'))+sorted(Path('bin/cf_local/cases/s1217a').glob('p*_s00_*.in'))
with ThreadPoolExecutor(8) as pool:
 for name in names:
  jobs=list(pool.map(compare,[(name,f)for f in files]))
  print(name,sum(jobs),'matched pairs, all outputs valid',flush=True)
