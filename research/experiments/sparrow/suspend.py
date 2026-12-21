"""Add a host suspend guard around the local benchmark.
All interruption evidence stays local. Do not inspect the returned score
when deciding whether a timed run was interrupted."""
from pathlib import Path
p=Path(__file__).with_name("bench.py")
s=p.read_text()
assert s.count("def run(job):")==1 and "def run_once" not in s
with p.with_name('bench_pre_suspend.py').open('x') as f:f.write(s)
s=s.replace('def run(job):','''def run(job):
 # A portable monotonic clock can exclude time spent suspended, while a
 # solver timer can include it. Preserve the interrupted files separately.
 for attempt in range(64):
  ms,utc=time.monotonic(),time.time()
  result=run_once(job)
  dt=time.monotonic()-ms
  excess=(time.time()-utc)-dt
  if abs(excess)<.40:return result
  folder=b/(tag+'_suspended')
  folder.mkdir(exist_ok=True)
  stem=job[0].stem+'_'+job[1]
  stamp=str(round(utc*1000))
  for ext in ['out','log','samples']:
   prev=b/tag/(stem+'.'+ext)
   if prev.exists():prev.rename(folder/(stem+'_'+stamp+'.'+ext))
  with (folder/(stem+'_'+stamp+'.csv')).open('x')as handle:
   csv.writer(handle).writerow([utc,dt,excess,*result])
  print('REPEAT after suspended host',tag,stem,round(excess,2),flush=True)
 raise RuntimeError('Too many clock discontinuities')
def run_once(job):''')
compile(s,str(p),'exec')
p.write_text(s)
