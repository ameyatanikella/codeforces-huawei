from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import subprocess,os,sys
folder=Path('bin/sparrow')
args=sys.argv[1:]
names=args if args else ['relax']
cases=list((folder/'broad').glob('*.in'))+list(Path('bin/stride/crestR3_100').glob('*_s00*.in'))
def one(triple):
 i,k,p=triple
 opt=[257,264,293,308,277][i%5]
 out=folder/(k+'Debt'+str(i)+'.out')
 with p.open()as f,out.open('w')as dest:
  q=subprocess.run([folder/k],env=dict(os.environ,MODE=str(opt),ROUTE_TL='.29',ROUTE_RNG=str(137*i+3)),stdin=f,stdout=dest,capture_output=False,stderr=subprocess.PIPE,timeout=4)
 w=subprocess.run(['bin/scorer',p,out],capture_output=True)
 if q.returncode or w.returncode:return str((i,k,p,q.returncode,w.returncode,w.stdout[:90],q.stderr[:90]))
with ThreadPoolExecutor(6)as pool:
 bad=list(filter(None,pool.map(one,((i,k,p)for i,p in enumerate(cases)for k in names))))
 print('soft constraints check',len(cases)*len(names)-len(bad),'/',len(cases)*len(names),*bad[:4],flush=True)
 if bad:exit(1)
