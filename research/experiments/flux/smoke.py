import sys,csv,statistics as st,subprocess as sp,os,concurrent.futures as cf
from pathlib import Path
from collections import defaultdict
arm=sys.argv[1]
def run(job):
 f,q=job
 a=sp.run(['bin/flux/'+arm],stdin=f.open(),text=True,capture_output=True,env=dict(os.environ,ROUTE_TL='.14',CHECK='1',MODE=str(q)),timeout=5)
 out=Path('bin/flux')/('smoke_'+str(q)+'_'+f.stem+'.out')
 out.write_text(a.stdout)
 b=sp.run(['bin/scorer',f,out],text=True,capture_output=True)
 if not b.stdout.startswith('valid: yes'):print(f.name,q,a.returncode,a.stderr[-150:],b.stdout[:70]);return False
 return True
with cf.ThreadPoolExecutor(8)as pool:
 r=list(pool.map(run,[(f,q) for f in sorted(Path('bin/cf_local/cases/s1217a').glob('p*.in')) for q in (0,1)]))
 print(len(r),sum(r))
