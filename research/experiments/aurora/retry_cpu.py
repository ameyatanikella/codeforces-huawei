"""Rerun only interrupted diagnostic process-time measurements.

Keep raw results as written, including interruptions. Require a process-CPU
build, identical binary and empty output after the outer harness timeout.
Never substitute a new observation for a completed result and never run
this on release, clock-stress or budget tests.
"""
import sys,csv,subprocess,os,time,hashlib,concurrent.futures
from pathlib import Path
from four import seeds
base=Path(__file__).parent
root=Path('bin/stride')
def replay(tag):
 src=base/(tag+'.csv')
 orig=(root/tag/'cmd.txt').read_text().splitlines()
 _,run,folder,tl,*args=orig[0].split()
 assert tag==run and folder.endswith('50') and 0<float(tl)<3
 specs=dict(a.split(':')for a in args)
 assert all(exe.endswith('-cpu')for exe in specs.values())
 digests=dict(a.split()for a in orig[1:])
 for name,exe in specs.items():
  assert hashlib.sha256((root/exe).read_bytes()).hexdigest()==digests[name]
 with src.open()as f:
  t=csv.DictReader(f);fields=t.fieldnames;data=list(t)
 assert len(data)==len(specs)*len(seeds)*50
 assert {(r['case'],r['seed'],r['arm'])for r in data}=={(f.stem,str(i),name)for f in (root/folder).glob('*.in')for i in seeds for name in specs}
 out=root/(tag+'_paired');out.mkdir()
 (out/'cmd.txt').write_text('\n'.join(orig).replace(' '+tag+' ',' '+tag+'_paired '))
 def test(row):
  if int(row['cost'])>=0:return row
  k,seed,name=[row[key]for key in ('case','seed','arm')]
  source=root/folder/(k+'.in');dest=out/f'{k}_{seed}_{name}.out'
  empty=root/tag/dest.name
  assert float(row['time'])>=float(tl)*5+1 and empty.stat().st_size==0 and empty.with_suffix('.log').stat().st_size==0,row
  t0=time.monotonic()
  with source.open()as f,dest.open('w')as g,dest.with_suffix('.log').open('w')as log:
   subprocess.run([root/specs[name]],stdin=f,stdout=g,stderr=log,env=dict(os.environ,ROUTE_RNG=seed,ROUTE_TL=tl),timeout=90,check=True)
  wall=time.monotonic()-t0
  a=subprocess.check_output([root/'score',source,dest],text=True).splitlines()
  assert a[0]=='valid: yes'and int(a[1].split()[1])<=int(a[1].split()[-1])
  return dict(zip(fields,[k,seed,name,round(wall,4),a[-1].split()[-1],a[1].split()[1],a[1].split()[-1],a[2].split()[1],a[3].split()[1]]))
 n=sum(int(q['cost'])<0 for q in data)
 print(tag,'Interrupted diagnostics',n,'of',len(data),flush=True)
 with concurrent.futures.ThreadPoolExecutor(3)as pool:
  rs=list(pool.map(test,data))
 with (base/(tag+'_paired.csv')).open('x',newline='')as f:
  w=csv.DictWriter(f,fieldnames=fields);w.writeheader();w.writerows(rs)
if __name__=='__main__':replay(sys.argv[1])
