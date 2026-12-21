"""Time and restart diagnostic only. Under no circumstances submit the long run."""
import csv,concurrent.futures as cf,subprocess,os,random,hashlib,time
from pathlib import Path
b=Path(os.environ['BINDIR'])
root=Path('../research_v20/bench_shadow_holdout')
d=b/'scale'
d.mkdir(exist_ok=True)
def run(p):
 f,t,i=p
 seed=12345+7919*i
 out=d/(f.stem+'_'+str(t)+'_'+str(i)+'.out')
 env=dict(os.environ,ROUTE_RNG=str(seed),ROUTE_TL=str(t))
 ts=time.monotonic()
 with f.open('rb')as fi,out.open('wb')as fo:
  subprocess.run([b/'v28b'],env=env,stdin=fi,stdout=fo,check=True,timeout=t+7)
 duration=time.monotonic()-ts
 a=dict(l.split(': ',1)for l in subprocess.check_output([b/'score',f,out],text=True).splitlines()if ': 'in l)
 assert a['valid']=='yes'
 return [f.name,t,i,seed,a['points'],a['cost'],a['gain'],a['risk'],out.name,hashlib.sha256(out.read_bytes()).hexdigest(),round(duration,6)]
# Randomize the file order inside each length class, balance the longest processes first.
jobs=[];r=random.Random(4168)
for t,n in [(19,1),(4.75,4),(1.1875,4)]:
 q=[(f,t,i) for f in sorted(root.glob('*.in'))for i in range(n)]
 r.shuffle(q);jobs+=q
with cf.ThreadPoolExecutor(8)as pool,open('scale.csv','w')as f:
 w=csv.writer(f);w.writerow('file tl trial seed points cost gain risk order sha256 wall'.split())
 for i,row in enumerate(pool.map(run,jobs)):
  w.writerow(row);f.flush()
  if i%25==24:print(i+1,flush=True)
