import os,sys,random,csv,time,subprocess as sp,collections,statistics as st
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
d=Path(__file__).parent
b=Path('bin/sparrow')
def report(rows,baseline=None):
 if not baseline:
  from leader import control
  baseline=control(row[1] for row in rows)
 # Fixed-work probes finish at the end of annealing. A timed release
 # on the same input also uses the final sweep and has a different clock.
 timed=[r for r in rows if not r[1].startswith('equal_')]
 fixed=[r for r in rows if r[1].startswith('equal_')]
 if timed and fixed:
  if baseline and not baseline.startswith('equal_'):
   print('Timed releases only vs',baseline)
   report(timed,baseline)
  if any(v[1]=='equal_dunlin'for v in fixed):
   print('Equal attempts before polish vs equal_dunlin')
   report(fixed,'equal_dunlin')
  else:print('No matching equal-attempt Dunlin in this batch. See the fixed-work analysis.')
  return
 a=collections.defaultdict(dict)
 for p,name,score,*_ in rows:a[name][p]=float(score)
 print('arm     N    totals   diff/25    SE  W/L   median/25   low  high')
 for name,t in a.items():
  v=[x-a[baseline][p] for p,x in t.items() if p in a[baseline]]
  if len(v)>1:print(f'{name:17} {len(v):3} {st.mean(t.values())*25:8.3f} {st.mean(v)*25:+7.3f} {st.stdev(v)*25/len(v)**.5:.3f} {sum(x>1e-7 for x in v)}/{sum(x<-1e-7 for x in v)} {st.median(v)*25:+6.3f} {min(v):+.3f} {max(v):+.3f}')
if sys.argv[1]=='report':
 report(list(csv.reader(open(d/(sys.argv[2]+'.csv'))))[1:],*sys.argv[3:]);exit()
tag,group,seeds,tl,*arms=sys.argv[1:]
if group.startswith('@'):group=Path(group[1:])
else:group=Path('bin/stride/'+group)
cases=sorted(p for p in group.glob('p*_s0?_*.in') if p.stem[6] in seeds and (not os.getenv('PANEL') or int(p.stem[1:3]) in list(map(int,os.getenv('PANEL').split(',')))))
assert cases
fixed=tag in ('equalL','equalM','equalNextL','equalNextM')
target_plan=os.getenv('EQUAL_PLAN',tag if fixed else '')
plans={k:v for k,v in (row.split() for row in (b/(target_plan+'.plan')).read_text().splitlines())} if target_plan else {}
if plans:assert set(plans)=={p.stem for p in cases}
if any(a.startswith('cordage:')for a in arms):
 import json
 schedule=json.loads((d/('cordage_'+group.name+'.json')).read_text())['patterns']
 assert {p.stem for p in cases}<=set(schedule)
def run(job):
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
def run_once(job):
 p,name=job
 exe,_,tim=name.partition('@')
 exe,_,opt=exe.partition(':')
 t=tim or tl
 z=b/tag
 out=z/(p.stem+'_'+name+'.out')
 env=dict(os.environ,ROUTE_TL=t,ROUTE_RNG=str(int(os.getenv('SEED','12345'))+int(p.stem[6])*87123),MODE=opt or '0')
 if exe.startswith('equal_'):env['LOCAL_STEPS']=plans[p.stem]
 if exe=='cordage':
  v=int(opt)
  env['CORD_BITS']=str(schedule[p.stem][v]if v<32 else v-32)
 if exe in ('band_low','band_high'):env['BAND_SEED']=str(b/os.environ['BAND_FROM']/(p.stem+'_kagu_min.out'))
 if exe in ('teacher','recorder','ranker','scout','ladder','ember','quill','rowan','rowan_safe','juniper','ripple','tangent','bearing'):env['TRIAL_FILE']=str(out.with_suffix('.samples'))
 if t=='default':env.pop('ROUTE_TL');env.pop('ROUTE_RNG')
 stt=time.monotonic()
 with p.open() as f,out.open('w') as o:
  q=sp.run([b/exe],stdin=f,stdout=o,stderr=sp.PIPE,timeout=10+2*(float(t) if t!='default' else 5),env=env)
 dt=time.monotonic()-stt
 if q.stderr:out.with_suffix('.log').write_bytes(q.stderr)
 v=sp.run(['bin/scorer',p,out],capture_output=True,text=True)
 if q.returncode or v.returncode:print('ERROR',p,name,v.stdout,q.stderr[:150],flush=True);return [p.stem,name,0,dt,0,0,0,0]
 fields=v.stdout.split()
 return [p.stem,name,float(fields[-1]),round(dt,4),fields[3],fields[5],fields[7],fields[9]]
jobs=[(p,name) for p in cases for name in arms]
random.Random(1534).shuffle(jobs)
(b/tag).mkdir(exist_ok=True)
rows=[]
with ThreadPoolExecutor(int(os.getenv('WORK','7'))) as pool,open(d/(tag+'.csv'),'x') as f:
 w=csv.writer(f);w.writerow(['case','name','points','time','cost','budget','gain','risk'])
 for row in pool.map(run,jobs):w.writerow(row);f.flush();rows.append(row)
from leader import control
baseline=control(arms)
print('Comparison control',baseline)
report(rows,baseline)
