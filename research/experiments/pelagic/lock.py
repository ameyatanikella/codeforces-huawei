import subprocess as sp,os,concurrent.futures as cf,random,sys,csv,time
from pathlib import Path
arm=sys.argv[1]
arms=['spinnaker','v38_original','v36d','v38_original',arm,*sys.argv[3:]]
d=Path('bin')/arm
cases=sorted(Path('bin/stride/locked100').glob('p*_s0'+sys.argv[2]+'_*.in'))
assert len(cases)==25
def run(t):
 i,j=t
 p=cases[i]
 out=d/f'{p.stem}_{j}.out'
 exe=(Path('bin/tack') if j<4 else Path('bin')/arms[j])/arms[j]
 start=time.monotonic()
 with p.open() as inp,out.open('w') as o:sp.run([exe],stdin=inp,stdout=o,check=True,timeout=6,env=dict(os.environ,ROUTE_TL='2.0',ROUTE_RNG=str(302261+int(sys.argv[2])*811)))
 dt=time.monotonic()-start
 return float(sp.check_output(['bin/scorer',p,out]).split()[-1]),round(dt,3)
jobs=[(i,j) for i in range(25) for j in range(len(arms))]
rng=random.Random(728);rng.shuffle(jobs)
with cf.ThreadPoolExecutor(3) as ex:
 print('case,arm,rep,score,seconds')
 for (i,j),(v,t) in zip(jobs,ex.map(run,jobs)):print(i+1,arms[j],j,v,t,sep=',',flush=True)
