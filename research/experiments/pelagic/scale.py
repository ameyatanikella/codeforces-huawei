import subprocess as sp,os,concurrent.futures as cf,random,sys,csv,time
from pathlib import Path
arm='timescalex'
arms=['spinnaker','v38_original','v36d','v38_original','undertow','doubletime','quadtime','octtime']
d=Path('bin')/arm
cases=sorted(Path('bin/stride/coast100').glob('p*_s0'+'1'+'_*.in'))
assert len(cases)==25
def run(t):
 i,j=t
 p=cases[i]
 out=d/f'{p.stem}_{j}.out'
 exe=(Path('bin/tack') if j<4 else Path('bin/undertow'))/(arms[j] if j<4 else 'undertow')
 start=time.monotonic()
 with p.open() as inp,out.open('w') as o:sp.run([exe],stdin=inp,stdout=o,check=True,timeout=22,env=dict(os.environ,ROUTE_TL=str(2<<max(0,j-4)),ROUTE_RNG=str(819122+int('1')*811)))
 dt=time.monotonic()-start
 return float(sp.check_output(['bin/scorer',p,out]).split()[-1]),round(dt,3)
jobs=[(i,j) for i in range(25) for j in range(len(arms))]
rng=random.Random(728);rng.shuffle(jobs)
with cf.ThreadPoolExecutor(3) as ex:
 print('case,arm,rep,score,seconds')
 for (i,j),(v,t) in zip(jobs,ex.map(run,jobs)):print(i+1,arms[j],j,v,t,sep=',',flush=True)
