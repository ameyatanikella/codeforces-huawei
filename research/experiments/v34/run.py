"""Run matched controls, randomize arm order within cases, save permutations."""
import csv,sys,random,os,hashlib,time,statistics,subprocess,threading,signal,concurrent.futures as cf
from pathlib import Path
b=Path(os.environ['BINDIR']).resolve()
tag,split,tl,arms=sys.argv[1:5]
def h(p):return hashlib.sha256(p.read_bytes()).hexdigest()
ps=sorted((b/split).glob('*.in')); assert ps
save=b/tag;save.mkdir(exist_ok=True)
arms=arms.split(',')
assert 'v27b'in arms and 'v20'in arms
def get(a):return b/('v27b' if a=='repeat'else a.split(':')[0])
hashes={a:h(get(a))for a in arms}
jobs=[];r=random.Random(109337);r.shuffle(ps)
for p in ps:
 z=arms.copy();r.shuffle(z)
 jobs.extend((p,a) for a in z)
def work(job):
 p,arm=job
 env={k:v for k,v in os.environ.items()if not k.startswith('ROUTE_')and k not in ['LOG','DOSE']}
 if tl!='default':env['ROUTE_TL']=tl
 if arm=='repeat': env['ROUTE_RNG']='209813'
 if ':'in arm:env.update(dict(pair.split('=') for pair in arm.split(':')[1:]))
 out=save/(p.stem+'_'+arm.replace(':','-')+'.out');err=out.with_suffix('.err')
 with p.open('rb')as fi,out.open('wb')as fo,err.open('wb')as fe:
  actions=[(os.POSIX_SPAWN_DUP2,f.fileno(),i)for i,f in enumerate([fi,fo,fe])]
  v=str(get(arm));t=time.monotonic()
  pid=os.posix_spawn(v,[v],env,file_actions=actions)
  def timeout():
   try:os.kill(pid,signal.SIGKILL)
   except ProcessLookupError:pass
  timer=threading.Timer(9,timeout);timer.daemon=True;timer.start()
  try:_,status,u=os.wait4(pid,0)
  finally:timer.cancel()
  wall=time.monotonic()-t
 code=os.waitstatus_to_exitcode(status);cpu=u.ru_utime+u.ru_stime
 mem=u.ru_maxrss/(1048576 if sys.platform=='darwin'else 1024)
 q=subprocess.run([b/'score',p,out],capture_output=True,text=True)
 d=dict(a.split(': ',1) for a in q.stdout.splitlines() if ': 'in a)
 c,B=d.get('cost','0 / 1').split(' / ')
 good=int(code==0 and not q.returncode and d.get('valid')=='yes' and wall<5 and err.stat().st_size==0)
 t,g=p.stem.split('_')
 return [p.name,int(t),g,arm,good,d.get('points','0')if good else 0,d.get('gain',''),d.get('risk',''),c,B,round(wall,6),round(cpu,6),round(mem,4),code,h(out),hashes[arm]]
with open(tag+'.csv','w')as f,cf.ThreadPoolExecutor(min(8,int(os.getenv('WORKERS','8'))))as e:
 w=csv.writer(f);w.writerow('file profile group arm valid points gain risk cost B wall cpu mb exit sha256 binary'.split())
 for i,row in enumerate(e.map(work,jobs)):
  w.writerow(row);f.flush()
  if not row[4]:print('failed',row[:9],flush=True)
  if i%25==24:print(i+1,len(jobs),flush=True)
