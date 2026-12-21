from pathlib import Path
import subprocess as sp,sys,csv,os,hashlib,collections as co
D=Path(os.environ['D']);label,*arms=sys.argv[1:];folder=D/('smoke_'+label);folder.mkdir(exist_ok=True)
T=Path('../../tests')
paths=sorted((T/'ex').glob('*.in'))
for t in ['cost','plant','prec','rand','risk']:
 for n in [10,60,500]:paths.append(T/'tests'/f'{t}_{n:03}.in')
paths+=sorted((T/'tests_fp').glob('*.in'))[::5]
paths+=sorted((T/'tests_hard').glob('*.in'))[::4]
paths+=sorted(Path('../research_v20/bench_shadow_holdout').glob('*.in'))[::4]
assert all(x.is_file()for x in paths)
env={k:v for k,v in os.environ.items() if not k.startswith('ROUTE_')}
env.update(ROUTE_TL='.45',ROUTE_RNG='12345',UBSAN_OPTIONS='halt_on_error=1:print_stacktrace=1',ASAN_OPTIONS='detect_leaks=0:abort_on_error=1')
ok=0
with open('smoke_'+label+'.csv','w')as f:
 row=csv.writer(f);row.writerow('input arm exit valid points sha256'.split())
 for x in paths:
  for a in arms:
   out=folder/(x.stem+'_'+a+'.out');err=out.with_suffix('.err')
   p=sp.run([D/a],env=env,stdin=x.open('rb'),stdout=out.open('wb'),stderr=err.open('wb'),timeout=10)
   if err.stat().st_size or p.returncode:
    print(a,x,'exit',p.returncode,err.read_text()[:2000],flush=True)
   assert not err.stat().st_size and not p.returncode
   q=sp.run([D/'score',x,out],capture_output=True,text=True)
   fields=dict(z.split(': ',1)for z in q.stdout.splitlines()if ': 'in z)
   row.writerow([x,a,p.returncode,fields['valid'],fields['points'],hashlib.sha256(out.read_bytes()).hexdigest()]);f.flush()
   if q.returncode:print(a,x,q.stdout)
   else:ok+=1
print('Sanitizer checks:',ok,'valid of',len(paths)*len(arms))
assert ok==len(paths)*len(arms)
