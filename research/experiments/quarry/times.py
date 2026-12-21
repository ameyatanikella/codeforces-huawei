import subprocess as sp, time,sys
from pathlib import Path
root=Path('bin/quarry/tests')
keys=['quarry','strata36','contrast36']
full=next(Path('bin/cf_local/cases/s1217a').glob('p23_s00*.in'))
for n in [k+'_450' for k in keys]+keys:
 p=root/(n+'.test')
 with full.open() as f,p.open('wb') as dst:
  t=time.monotonic()
  sp.run([root/n],stdin=f,stdout=dst,timeout=8,check=True)
  elapsed=time.monotonic()-t
 check=sp.check_output(['bin/scorer',full,p],text=True)
 assert check.startswith('valid: yes')
 print(n,'wall_s %.3f'%elapsed,check.splitlines()[0],flush=True)
