# usage: bench.py TAG SET TL SEEDS arm=bin[:ENV=V,...] ...   (workers=8)
import csv,subprocess,os,sys,time,random,concurrent.futures as fu
from pathlib import Path
S=Path('bin/stride');out=Path(__file__).parent/'runs';out.mkdir(exist_ok=True)
tag,folder,tl,seeds=sys.argv[1:5];seeds=[int(x) for x in seeds.split(',')]
arms={}
for a in sys.argv[5:]:
 k,_,v=a.partition('=');b,_,e=v.partition(':')
 arms[k]=(b,dict(x.split('=') for x in e.split(',') if x))
cases=sorted((S/folder).glob('*.in'));tmp=Path(os.environ.get('TMPD','/tmp'))/tag;tmp.mkdir(parents=True,exist_ok=True)
def job(t):
 f,i,k=t;b,e=arms[k];p=tmp/f'{f.stem}_{i}_{k}.out'
 env=dict(os.environ,ROUTE_RNG=str(i),ROUTE_TL=tl,**e);t0=time.monotonic()
 with f.open() as inp,p.open('w') as o:
  try:q=subprocess.run([S/b],stdin=inp,stdout=o,stderr=subprocess.DEVNULL,env=env,timeout=float(tl)+2)
  except subprocess.TimeoutExpired:q=None
 dt=round(time.monotonic()-t0,3)
 a=subprocess.run([S/'score',f,p],text=True,capture_output=True).stdout.splitlines()
 ok=q and q.returncode==0 and a and a[0]=='valid: yes'
 if not ok:print('INVALID',f.stem,i,k,a[:2],flush=True)
 return [f.stem,i,k,dt,a[-1].split()[-1] if ok else 0]
todo=[(f,i,k) for f in cases for i in seeds for k in arms];random.Random(7).shuffle(todo)
with (out/(tag+'.csv')).open('w',newline='') as g,fu.ThreadPoolExecutor(int(os.getenv('WORKERS',8))) as pool:
 w=csv.writer(g);w.writerow('case seed arm time points'.split())
 for r in pool.map(job,todo):w.writerow(r);g.flush()
