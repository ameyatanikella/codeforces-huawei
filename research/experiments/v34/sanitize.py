import csv,os,sys,subprocess as sp,concurrent.futures as cf,random,math
from pathlib import Path
b=Path(os.environ['BINDIR'])
d=b/'special';d.mkdir(exist_ok=True)
for i,n in enumerate((1,2,49,50,51,87,200,500)):
 p=d/f'edge{i}.in'
 r=random.Random(i+80712)
 arr=[n,200000,10**15]
 for j in range(n):
  arr+=[0 if i in (0,5)else 100,50000 if j%3 else 0,10000 if j%2 else 1,10000]
 arr+=['100.000' if j!=k and i!=5 else '0' for j in range(n) for k in range(n)]
 arr+=['1.000'if j!=k else '0' for j in range(n) for k in range(n)]
 arr+=[0]+[v for j in range(n)for v in (1,n)]
 p.write_text(' '.join(map(str,arr))+'\n')
tests=sorted(d.glob('*.in'))+sorted(Path('../../tests/ex').glob('*.in'))+sorted((b/'dev').glob('*.in'))[::2]+[Path('../../tests/tests')/(t+'_'+n+'.in')for t in ['cost','plant','prec','rand','risk']for n in ['060','500']]
def run(job):
 src,mode=job
 v='sani'if mode==0 else 'traced'
 env=dict(os.environ,ROUTE_TL='.36'if mode!=1 else '.6')
 if mode>=2:env['CHECK_OFTEN']='1'
 if mode==3:env['CHECK_EARLY']='1'
 a=sp.run([b/v],env=env,stdin=src.open(),capture_output=True,text=True,timeout=12)
 f=b/('sani_'+str(mode)+'_'+src.stem+'.out');f.write_text(a.stdout)
 assert a.returncode==0,(src,a.stderr[:500])
 z=sp.run([b/'score',src,f],capture_output=True,text=True,check=True)
 assert 'valid: yes'in z.stdout,(src,z.stdout)
 if mode:
  assert a.stderr.startswith('checks ')and len(a.stderr.split())==6,(src,a.stderr[:500])
  terms=list(map(int,a.stderr.split()[1:]))
 else:assert not a.stderr;terms=[0]*5
 return [src.name,mode,*terms]
jobs=[(x,m) for x in tests for m in [0,2,3]]+[(x,1)for x in tests[10:24]]
with cf.ThreadPoolExecutor(6)as e,open('sanitize.csv','w')as f:
 w=csv.writer(f);w.writerow('instance mode episodes batches records interrupted checks'.split())
 rows=list(e.map(run,jobs));w.writerows(rows)
 sums=[sum(x[k]for x in rows)for k in range(2,7)]
 print(len(rows),'runs on',len(tests),'cases. episodes batches records interrupted checks',*sums)
 print('natural frequency events',sum(x[2]for x in rows if x[1]==1))
 assert min(sums)>0
