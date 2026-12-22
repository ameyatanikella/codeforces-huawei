"""Randomized, matched wall-clock comparison. Run from repository root."""
import os, sys, csv, time, collections, random, math, statistics as st, subprocess as sp
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor, as_completed
B=Path('bin/oriel915')
D=Path(__file__).parent
exeDir=Path(os.getenv('EXECDIR',str(B)))
scorer=B/os.getenv('SCORER','scorer')
dirs=[B,Path('bin/cf_local/cases'),Path('bin/meridian'),Path('bin/stride'),Path('research/tests')]
def suite(spec):
 for part in spec.split(','):
  group,_,ids=part.partition(':')
  root=next(d/group for d in dirs if (d/group).is_dir())
  cases=[p for p in sorted(root.glob('*.in')) if (not ids or p.stem[6] in ids) and (not os.getenv('FILTER') or int(p.stem[1:3]) in list(map(int,os.environ['FILTER'].split(','))))]
  if not cases: raise ValueError(group)
  for p in cases: yield group+'/'+p.stem,p
def report(rows,ref,detail=False):
 by=collections.defaultdict(dict)
 for row in rows: by[row['arm']][row['case']]=float(row['score'])
 def stats(g,t,b,arm):
  v=[t[k]-b[k] for k in t.keys()&b.keys() if k.startswith(g)]
  if not v: return
  print(f'{g:13} {arm:21} {len(v):3} {25*st.mean(v):+7.3f} {(25*st.stdev(v)/math.sqrt(len(v)) if len(v)>1 else 0):5.3f} {sum(x>1e-7 for x in v):3}/{sum(x<-1e-7 for x in v):3} {25*st.median(v):+7.3f} {min(v):+.3f}/{max(v):+.3f}',flush=True)
 print('vs',ref,'                 count    +/25    SE    W/L  med*25   min/max')
 for g in ['']+(sorted({k.split('/')[0]+'/' for k in by[ref]}) if detail else []):
  for arm,t in sorted(by.items()):
   if arm!=ref:stats(g,t,by[ref],arm)
def run(job):
 key,p,arm=job
 if (D/(tag+'.stop')).exists():return None
 var,_,tl=arm.partition('@')
 exe,_,mode=var.partition(':')
 label=key.replace('/','-')+'_'+arm
 out=folder/(label+'.out')
 tl=tl or limit
 env=dict(os.environ,ROUTE_TL=tl,ROUTE_RNG=os.getenv('SEED','12345'),MODE=mode or '0')
 if tl=='default':
  del env['ROUTE_TL'],env['ROUTE_RNG']
 if '+' in mode:
  for arg in mode.split('+')[1:]:
   k,v=arg.split('=');env[k]=v
 for _ in range(3):
  ms,utc=time.monotonic(),time.time()
  with p.open() as f,out.open('w') as o:
   proc=sp.run([exeDir/exe],stdin=f,stdout=o,stderr=sp.PIPE,env=env,timeout=18+2*(float(tl) if tl!='default' else 5))
  dt=time.monotonic()-ms
  if abs(time.time()-utc-dt)<.5:break
 if proc.stderr: out.with_suffix(out.suffix+'.log').write_bytes(proc.stderr)
 v=sp.run([scorer,p,out],capture_output=True,text=True)
 if v.returncode or proc.returncode:
  print('INVALID',label,proc.returncode,v.stdout[:120],proc.stderr[:200],flush=True)
  return [key,arm,0.,round(dt,4),0,0,0,0,'ERR']
 words=v.stdout.split()
 return [key,arm,float(words[-1]),round(dt,4),words[3],words[5],words[7],words[9],'OK']
if __name__=='__main__':
 if sys.argv[1]=='report':
  rows=[]
  for nm in sys.argv[2].split(','):rows.extend(csv.DictReader((D/(nm+'.csv')).open()))
  report(rows,sys.argv[3],len(sys.argv)>4)
  sys.exit()
 tag,spec,limit,*arms=sys.argv[1:]
 jobs=[(k,p,a) for k,p in suite(spec) for a in arms]
 assert all((exeDir/a.split('@')[0].split(':')[0]).is_file() for a in arms)
 assert len({(k,a) for k,p,a in jobs})==len(jobs)
 folder=B/tag;folder.mkdir(exist_ok=True)
 csvfile=D/(tag+'.csv')
 old=[]
 if csvfile.exists():
  old=list(csv.DictReader(csvfile.open()))
  completed={(r['case'],r['arm']) for r in old}
  jobs=[j for j in jobs if (j[0],j[2]) not in completed]
 # Randomize the inputs and the treatment order within each matched block.
 # This spreads thermal effects over solvers and gives useful interim estimates.
 rand=random.Random(6591)
 blocks=collections.defaultdict(list)
 for row in jobs:blocks[row[0]].append(row)
 order=list(blocks);rand.shuffle(order)
 jobs=[]
 for k in order:
  rand.shuffle(blocks[k]);jobs.extend(blocks[k])
 print(tag,len(jobs),'jobs +',len(old),'cached',flush=True)
 start=time.monotonic()
 with ThreadPoolExecutor(min(9,int(os.getenv('WORK','7')))) as pool,csvfile.open('a') as f:
  w=csv.writer(f)
  if not old:w.writerow('case arm score sec cost budget gain risk status'.split())
  for i,future in enumerate(as_completed([pool.submit(run,job) for job in jobs]),1):
   value=future.result()
   if value is not None:
    w.writerow(value);f.flush()
   if i%200==0:print(i,round(time.monotonic()-start,1),'sec',flush=True)
 rows=list(csv.DictReader(csvfile.open()))
 print('Done',round(time.monotonic()-start,2),'s',sum(x['status']!='OK' for x in rows),'invalid',flush=True)
 report(rows,arms[0],',' in spec)
