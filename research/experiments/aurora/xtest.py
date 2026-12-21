import os,sys,subprocess,concurrent.futures as fu,csv
from pathlib import Path
from four import seeds
d=Path('bin/stride')
out=d/'proofs';out.mkdir(exist_ok=True)
def verify(x):
 f,seed=x; q=out/(f.stem+'_'+str(seed)+'.out')
 with f.open()as inp,q.open('w')as order:
  r=subprocess.run([d/'pivotproof'],env=dict(os.environ,ROUTE_TL='.50',ROUTE_RNG=str(seed)),stdin=inp,stdout=order,stderr=subprocess.PIPE,text=True,timeout=3)
 assert r.returncode==0,(f,seed,r.stderr)
 assert subprocess.check_output([d/'score',f,q],text=True).startswith('valid: yes')
 return f.stem,seed,int(r.stderr)
jobs=[(p,i)for p in sorted((d/'dev50').glob('*.in'))for i in seeds]
with fu.ThreadPoolExecutor(9)as pool:z=list(pool.map(verify,jobs))
with Path(__file__).with_name('moves.csv').open('w',newline='')as f:
 w=csv.writer(f);w.writerow(['case','rng','crossed_moves_verified']);w.writerows(z)
print('verified',sum(x[2]for x in z),'moves in',len(z),'runs')
