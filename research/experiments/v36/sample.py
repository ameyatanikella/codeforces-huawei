import os,sys,subprocess,concurrent.futures as cf
from pathlib import Path
root=Path(os.environ['D'])
base=root/'learn';base.mkdir(exist_ok=True)
def run(p):
 k=p.stem.rsplit('_',1)[0];x=root/k.split('_')[0]/(k+'.in')
 name=base/(p.stem+'.bin')
 o=subprocess.check_output([root/'samplepath',p,name],stdin=x.open('rb'),env=dict(os.environ,WIDTH='128',CAP='8',JITTER='.03',DEG='13'),text=True)
 return list(map(int,o.split()))
with cf.ThreadPoolExecutor(7)as w:
 r=list(w.map(run,sorted((root/'traces').glob('*.log'))));print(len(r),*[sum(q)for q in zip(*r)])
