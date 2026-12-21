import os,subprocess,hashlib
from pathlib import Path
from results import rescore
root=Path(os.environ['D'])
for a in ['ref','obs']:
 tags=sorted((root/'witness').glob('*_'+a+'.err'))
 t=[p.read_text().splitlines()[-1].split()[1:]for p in tags]
 print(a,len(t),'calls iters dp_calls records',*[sum(map(int,z))for z in zip(*t)])
for p in tags:
 rows=p.read_text().splitlines()
 if len(rows)<5:continue
 name=p.stem[:-4];src=root/'dev0'/(name+'.in')
 print(name,hashlib.sha256(src.read_bytes()).hexdigest())
 for label,o in zip(['prior','repaired','relaxed'],rows[1:4]):
  dest=Path(name+'_'+label+'.out')
  dest.write_text(o.strip()+'\n')
  r=subprocess.run([root/'score',src,dest],text=True,capture_output=True)
  print(label,' '.join(r.stdout.splitlines()))
  if label!='relaxed':
   assert r.returncode==0
   q=rescore(src,[int(v)-1 for v in o.split()])
   assert abs(q[-1]-float(r.stdout.split()[-1]))<1e-8
  else:assert r.returncode==1
 break
