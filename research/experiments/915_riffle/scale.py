from pathlib import Path
import csv,subprocess as sp,os,re,random
from concurrent.futures import ThreadPoolExecutor
d=Path(__file__).parent
cases=sorted(Path('bin/cf_local/cases/riffle8915').glob('*_s02_*.in'))
assert len(cases)==25
random.Random(7575).shuffle(cases)
def run(f):
 rows=[]; data=f.read_bytes()
 for tt in (1.025,2.05,4.1,8.2):
  v=sp.run([d/'crowd'],input=data,capture_output=True,env=dict(os.environ,ROUTE_RNG='12345',ROUTE_TL=str(tt)),check=True)
  out=d/('scale'+f.stem+str(tt)+'.out');out.write_bytes(v.stdout)
  ans=sp.check_output(['bin/scorer',f,out],text=True);assert 'valid: yes' in ans
  rows.append([f.stem,str(tt),float(re.search('points: (\\S+)',ans)[1]),*map(float,v.stderr.decode().splitlines()[-1].split())])
 return rows
with open(d/'scale.csv','w') as h,ThreadPoolExecutor(2) as pool:
 w=csv.writer(h);w.writerow(['case','arm','points','iters','accepted','distinct','coverage','separation','count'])
 for x in pool.map(run,cases):w.writerows(x);h.flush()
