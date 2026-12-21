import sys,csv,hashlib,subprocess
from pathlib import Path
sys.path.insert(0,'research/tools')
from cfbench.families import made,load_config
root=Path('bin/stride/edges2')
(root/'proof').mkdir(parents=True,exist_ok=True)
models=load_config()['profiles']
with Path(__file__).with_name('edges2.csv').open('w',newline='')as log:
 w=csv.writer(log);w.writerow(['case','kind','side','n','arcs','sha256'])
 for index,n in enumerate([160,200,244,300]):
  base=dict(models[index]['params'],win=1.,free=1.,slack=1.5,bmode=0)
  for h in ['shortlist','band']:
   for j in (0,1):
    m=(n//4 if h=='shortlist'else 3*n)-1+j
    name=h+'_'+str(index)+'_'+str(j)
    raw,p,c=made(n,72812917+index,dict(base,edges=(m+.1)/n))
    a=(root/(name+'.in'));a.write_text(raw)
    b=root/'proof'/(name+'.out');b.write_text(' '.join(str(v+1)for v in p)+'\n')
    assert c['arcs']==m and subprocess.check_output(['bin/stride/score',a,b],text=True).startswith('valid: yes')
    w.writerow([name,h,j,n,m,hashlib.sha256(raw.encode()).hexdigest()])
