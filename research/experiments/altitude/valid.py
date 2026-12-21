import os,sys,concurrent.futures as ft,subprocess as sp
from pathlib import Path
base=Path('bin/altitude/validate'+sys.argv[1]);base.mkdir(exist_ok=True)
cases=sorted(Path('research/tests').glob('tests*/*.in'))
def run(f):
 out=base/(f.parent.name+'_'+f.stem+'.out')
 with f.open()as src,out.open('w')as target:
  sp.run(['bin/altitude/'+sys.argv[1]],stdin=src,stdout=target,env=dict(os.environ,ROUTE_TL='.28'),timeout=7,check=True)
 p=sp.run(['bin/scorer',f,out],capture_output=True,text=True)
 if p.returncode or not p.stdout.startswith('valid: yes'):
  print(f,p.stdout[:100],flush=True)
  return 0
 return 1
with ft.ThreadPoolExecutor(8) as pool:
 print(sum(pool.map(run,cases)), 'valid of',len(cases))
