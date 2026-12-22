import csv,os,random,re,sys,tempfile,subprocess as sp
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
out,panel,fams,limit,arms,seeds=sys.argv[1:]
R=Path('../../../bin').resolve()
cases=[c for f in fams.split(',') for c in sorted((R/'cf_local/cases'/panel).glob('p'+f+'_s00_*.in'))]
assert cases
rng=random.Random(2412)
jobs=[]
for seed in range(int(seeds)):
 rng.shuffle(cases)
 for c in cases:
  order=arms.split(',')
  rng.shuffle(order)
  jobs.extend((c,a,seed) for a in order)
def run(job):
 c,a,k=job
 env=dict(os.environ,ROUTE_RNG=str(12345+911*k),ROUTE_TL=limit,TUNE=str(int(a) if a.isdigit() else 0))
 with tempfile.NamedTemporaryFile() as f,open(c) as inp:
  p=sp.run(['./finish26' if a.isdigit() else './base24'],stdin=inp,stdout=f,stderr=sp.PIPE,env=env,check=True)
  q=sp.check_output([R/'scorer',c,f.name],text=True)
  assert 'valid: yes' in q,(job,q)
  return [panel+'/'+c.name,a,k,re.search(r'points: (\S+)',q)[1],p.stderr.decode().strip()]
with open(out+'.csv','x') as f,ThreadPoolExecutor(5) as pool:
 w=csv.writer(f);w.writerow(['case','arm','seed','points','timing'])
 for r in pool.map(run,jobs):w.writerow(r);f.flush()
print(len(jobs),'valid')
