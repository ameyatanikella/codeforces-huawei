"""Three-arm repeated paired trials at production defaults, with per-instance seeds fixed across arms."""
import os,subprocess,random,csv,time,hashlib,concurrent.futures as cf
from pathlib import Path
root=Path('../research_v20/bench_shadow_holdout')
b=Path(os.environ['BINDIR'])
outdir=b/'repeat';outdir.mkdir(exist_ok=True)
arms=['v27b','v28','v28b'];cases=sorted(root.glob('*.in'))
r=random.Random(3449989)
def work(job):
 src,seed,v=job
 out=outdir/(src.stem+'_'+str(seed)+'_'+v+'.out')
 env={k:val for k,val in os.environ.items() if not k.startswith('ROUTE_')}
 env['ROUTE_RNG']=str(seed)
 ts=time.monotonic()
 with src.open('rb')as fi,out.open('wb')as fo:
  subprocess.run([b/v],env=env,stdin=fi,stdout=fo,check=True,timeout=10)
 dt=time.monotonic()-ts
 q=dict(l.split(': ',1)for l in subprocess.check_output([b/'score',src,out],text=True).splitlines()if ': 'in l)
 assert q['valid']=='yes'
 return [src.name,seed,v,q['points'],q['cost'],q['gain'],q['risk'],out.name,hashlib.sha256(out.read_bytes()).hexdigest(),round(dt,6)]
jobs=[]
for seed in [12345,20264,28183]:
 r.shuffle(cases)
 for src in cases:
  order=arms.copy();r.shuffle(order)
  jobs.extend((src,seed,a) for a in order)
with cf.ThreadPoolExecutor(8)as pool,open('repeat.csv','w')as f:
 w=csv.writer(f);w.writerow('file seed arm points cost gain risk order sha256 wall'.split())
 for i,row in enumerate(pool.map(work,jobs)):
  w.writerow(row);f.flush()
  if i%25==24:print(i+1,flush=True)
