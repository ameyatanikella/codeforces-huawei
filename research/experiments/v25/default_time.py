"""Time the actual solver process, including startup. wait4 accounts for one PID at a time."""
import concurrent.futures as cf, csv, hashlib, os, random, signal, statistics, subprocess, sys, threading, time
from pathlib import Path
base=Path(os.environ["BINDIR"]).resolve()
src=Path("../research_v20/bench_shadow_holdout")
arms=['v20','v24','v25','legacy24']
env={k:v for k,v in os.environ.items() if not k.startswith('ROUTE_') and k not in ('LOG','DOSE')}
paths=sorted(src.glob('*.in'))
assert len(paths)==25
for a in arms:
 print(a,hashlib.sha256(Path('../../../versions/compact',('v24' if a=='legacy24' else a)+'.cpp').read_bytes()).hexdigest(),flush=True)
jobs=[];rng=random.Random(21612)
for p in paths:
 order=arms.copy();rng.shuffle(order)
 jobs.extend((p,a)for a in order)
def run(job):
 p,a=job
 out=base/'orders'/(p.stem+'_'+a+'.out')
 log=out.with_suffix('.err')
 with p.open('rb') as fi,out.open('wb')as fo,log.open('wb')as fe:
  actions=[(os.POSIX_SPAWN_DUP2,f.fileno(),i)for i,f in enumerate([fi,fo,fe])]
  binary=str(base/a)
  start=time.monotonic()
  pid=os.posix_spawn(binary,[binary],env,file_actions=actions)
  def stop():
   try:os.kill(pid,signal.SIGKILL)
   except ProcessLookupError:pass
  timer=threading.Timer(18,stop);timer.daemon=True;timer.start()
  try:_,status,usage=os.wait4(pid,0)
  finally:timer.cancel()
  wall=time.monotonic()-start
 code=os.waitstatus_to_exitcode(status)
 data=subprocess.run([base/'score',p,out],text=True,capture_output=True)
 d=dict(x.split(': ',1)for x in data.stdout.splitlines() if ': ' in x)
 c,B=d.get('cost','0 / 1').split(' / ')
 valid=int(code==0 and d.get('valid')=='yes' and data.returncode==0)
 cpu=usage.ru_utime+usage.ru_stime;rss=usage.ru_maxrss/(1048576 if sys.platform=='darwin' else 1024)
 return [a,p.parent.name,p.name,12345,d.get('points',0),valid,round(wall,6),c,B,d.get('gain',''),d.get('risk',''),log.read_text()[:150],round(cpu,6),round(rss,4),code,int(wall<5.0),hashlib.sha256(out.read_bytes()).hexdigest()]
if __name__=='__main__':
 (base/'orders').mkdir(exist_ok=True)
 rows=[]
 with open('language.csv','w') as f,cf.ThreadPoolExecutor(max_workers=min(6,int(os.environ.get('WORKERS','6'))))as pool:
  w=csv.writer(f);w.writerow('arm family file seed points valid time cost B G E log cpu_s peak_mib exit under_5s sha256_order'.split())
  for row in pool.map(run,jobs):
   rows.append(row);w.writerow(row);f.flush()
   if len(rows)%15==0:print(len(rows),'runs completed',flush=True)
 for a in arms:
  z=[r for r in rows if r[0]==a]
  print(a,len(z),'valid',sum(r[5]for r in z),'under 5s',sum(r[15]for r in z),'total',round(sum(float(r[4])for r in z),10),'mean/max wall, max CPU, peak MiB',round(statistics.mean(r[6] for r in z),5),*[max(r[i]for r in z)for i in [6,12,13]])
 assert len(rows)==100 and all(r[5] and not r[11] for r in rows)

 with open('standard_restart.csv','w') as f:
  w=csv.writer(f);w.writerow('arm family file seed points valid time cost B G E log cpu_s peak_mib exit under_5s sha256_order'.split())
  w.writerows(row for row in rows if row[0]!='legacy24')
