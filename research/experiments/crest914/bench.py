import csv,random,subprocess as sp,concurrent.futures as cf,sys,os,time
from pathlib import Path
d=Path('bin/crest914')
tag,group,seeds,tl,*arms=sys.argv[1:]
cases=sorted(p for p in Path('bin/stride/'+group+'100').glob('p*_s0?_*.in') if p.stem[6] in seeds and (not os.getenv('PANEL') or int(p.stem[1:3]) in list(map(int,os.getenv('PANEL').split(',')))))
assert cases
def run(job):
 p,j=job
 name=arms[j]
 exe=d/name.split(':')[0]
 out=d/(tag+'_'+p.stem+'_'+str(j)+'.out')
 st=time.monotonic()
 with p.open() as f,out.open('w') as o:
  sp.run([exe],stdin=f,stdout=o,check=True,timeout=10,env=dict(os.environ,ROUTE_TL=tl,ROUTE_RNG=str(140312+int(p.stem[6])*719),MODE=name.split(':')[-1]))
 dt=time.monotonic()-st
 score=sp.check_output(['bin/scorer',p,out]).split()[-1]
 return [p.stem,name,float(score),round(dt,3)]
jobs=[(p,j) for p in cases for j in range(len(arms))]
random.Random(1605).shuffle(jobs)
with cf.ThreadPoolExecutor(7) as pool,open('research/experiments/crest914/'+tag+'.csv','w') as f:
 w=csv.writer(f);w.writerow(['case','name','points','time'])
 for row in pool.map(run,jobs):w.writerow(row);f.flush()
