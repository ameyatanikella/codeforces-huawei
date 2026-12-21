from pathlib import Path
import concurrent.futures as cf,os,signal,threading,hashlib,time,sys,csv,random,subprocess
base=Path(os.environ["D"]).resolve()
name,tl,panels,*other=sys.argv[1:]
arms=['v20','v27b']+other
jobs=[];rng=random.Random(35913)
directory=base/name;directory.mkdir(exist_ok=True)
env={k:v for k,v in os.environ.items() if not k.startswith('ROUTE_') and k not in ('LOG','DOSE')}
if tl!='full':env.update(ROUTE_TL=tl,ROUTE_RNG='12345')
for fam in panels.split(','):
 paths=sorted((Path('../research_v20/bench_shadow_holdout') if fam=='shh' else base/fam).glob('*.in'))
 assert paths,fam
 for x in paths:
  order=arms.copy();rng.shuffle(order)
  jobs.extend((a,x)for a in order)
for prog,_ in jobs:
 assert os.access(base/prog.split(":")[0],os.X_OK),prog
def run(job):
 a,x=job
 out=directory/(x.stem+'_'+a+'.out');log=out.with_suffix('.err')
 b,*cfg=a.split(':')
 binary=str(base/b)
 with x.open('rb') as fi,out.open('wb')as fo,log.open('wb')as fe:
  actions=[(os.POSIX_SPAWN_DUP2,f.fileno(),i) for i,f in enumerate([fi,fo,fe])]
  start=time.monotonic()
  pid=os.posix_spawn(binary,[binary],dict(env,**dict(c.split('=',1)for c in cfg)),file_actions=actions)
  def stop():
   try:os.kill(pid,signal.SIGKILL)
   except ProcessLookupError:pass
  timer=threading.Timer(12,stop);timer.daemon=True;timer.start()
  try:_,status,u=os.wait4(pid,0)
  finally:timer.cancel()
  wall=time.monotonic()-start
 code=os.waitstatus_to_exitcode(status)
 data=subprocess.run([base/'score',x,out],text=True,capture_output=True)
 d=dict(t.split(': ',1)for t in data.stdout.splitlines()if ': ' in t)
 c,B=d.get('cost','0 / 1').split(' / ')
 ok=int(code==0 and d.get('valid')=='yes' and data.returncode==0 and wall<5 and u.ru_maxrss<=268435456)
 if not ok:print(x,a,code,d,wall,flush=True)
 return [a,x.stem,tl,d.get('points',0) if ok else 0,ok,round(wall,6),c,B,d.get('gain',0),d.get('risk',0),round(u.ru_utime+u.ru_stime,6),round(u.ru_maxrss/1048576,4),code,hashlib.sha256(out.read_bytes()).hexdigest()]
with open(name+'.csv','w') as f,cf.ThreadPoolExecutor(min(9,int(os.environ.get('WORKERS',8))))as pool:
 w=csv.writer(f);w.writerow('arm file tl points valid time cost B G E cpu rss exit sha256'.split())
 for i,row in enumerate(pool.map(run,jobs)):
  w.writerow(row);f.flush()
  if i%50==49:print(i+1,'/',len(jobs),flush=True)
