from pathlib import Path
import os, csv,sys,subprocess as sp,concurrent.futures as ft
name,cmd,*conf=sys.argv[1:]
root=Path('bin/launch');out=root/name;out.mkdir()
cases=sorted(Path('bin/cf_local/cases/s1217a').glob('p*_s00*.in'))
source=Path('bin/cf_local/runs/flux100')
def run(pair):
 f,c=pair
 k,*knobs=c.split(',')
 p=out/(k+'_'+f.stem+'.out')
 env=dict(os.environ,ROUTE_TL='2',SAVED=str(source/(f.stem+'_v38_original.out')),**dict(t.split('=')for t in knobs))
 with f.open() as src,p.open('w')as target,p.with_suffix('.log').open('w')as log:
  sp.run([root/cmd],stdin=src,stdout=target,stderr=log,env=env,check=True,timeout=20)
 before=float((source/(f.stem+'_v38_original.score')).read_text().split()[-1])
 result=sp.check_output(['bin/scorer',f,p],text=True).strip()
 assert result.startswith('valid: yes')
 now=float(result.split()[-1])
 assert now>before-1.e-8,(k,f,now,before)
 info=p.with_suffix('.log').read_text().strip().splitlines()[0].split()[4:]
 return [k,f.stem,before,now,now-before,*info]
with ft.ThreadPoolExecutor(8)as pool,(out/'scores.csv').open('w')as dst:
 w=csv.writer(dst)
 rows=list(pool.map(run,[(f,c)for f in cases for c in conf]))
 w.writerows(rows)
 for c in conf:
  k=c.split(',')[0]
  z=[r for r in rows if r[0]==k]
  print(k,'all',round(sum(r[4]for r in z),6),'wins',sum(r[4]>1.e-8 for r in z),'time,sum',*[round(sum(float(r[i])for r in z),3)for i in range(5,len(z[0]))],flush=True)
