import os,subprocess,csv,concurrent.futures as cf
from pathlib import Path
d=Path(os.environ['D'])
cases=[r["file"]for r in csv.DictReader(open("drift1.csv"))if r["arm"]=="v27b" and int(r["file"].split('_N')[1])>=180]
def one(k):
 r=subprocess.run([d/'checkgraph',d/'drift1'/(k+'_thermalpath')],stdin=(d/k.split('_')[0]/(k+'.in')).open('rb'),env=dict(os.environ,FIT='2',PUSH='0',USED='0',COMBINE='.5'),capture_output=True,text=True)
 assert not r.returncode,(k,r.stderr)
 return tuple(map(int,r.stdout.split()))if r.stdout.strip()else(0,0)
with cf.ThreadPoolExecutor(6)as pool:r=list(pool.map(one,cases))
print(len(r),'cases',sum(x>0 for x,y in r),'usable; sweeps, matched words',sum(x for x,y in r),sum(y for x,y in r))
