from pathlib import Path
import sys,concurrent.futures as fu,subprocess,os
d=Path('bin/stride')
tag=sys.argv[1]
base=d/(tag+'-verify')
base.mkdir(exist_ok=True)
samples=[f for sub in ('ex','tests_hard','tests_fp') for f in sorted((Path('research/tests')/sub).glob('*.in'))]
def verify(f):
 out=base/(f.stem+'.out')
 with f.open() as g,out.open('w') as h:
  subprocess.run([str(d/tag)],stdin=g,stdout=h,env=dict(os.environ,ROUTE_TL='.48'),timeout=4,check=True)
 s=subprocess.check_output([d/'score',f,out],text=True)
 if not s.startswith('valid: yes'):return (f.name,s[:120])
with fu.ThreadPoolExecutor(8) as pool:
 bad=list(filter(None,pool.map(verify,samples)))
print(len(samples)-len(bad),'of',len(samples),'passed',bad[:7])
