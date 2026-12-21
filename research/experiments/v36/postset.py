import os,sys,concurrent.futures as cf,subprocess,csv
from pathlib import Path
D=Path(os.environ['D']);p=D/'posteriorfit';p.mkdir(exist_ok=True)
cases=[r["file"]for r in csv.DictReader(open("drift1.csv"))if r["arm"]=="v27b" and int(r["file"].split('_N')[1])>=180]
def make(k):
 r=subprocess.run([D/'teachposterior',D/'drift1'/k,p/(k+'.bin')],stdin=(D/k.split('_')[0]/(k+'.in')).open('rb'),capture_output=True,text=True)
 assert not r.returncode,(k,r.returncode,r.stderr[-300:])
 return (p/(k+'.bin')).stat().st_size
with cf.ThreadPoolExecutor(6)as e:r=list(e.map(make,cases))
print(len(cases),sum(r),'bytes',sum(bool(v)for v in r),'nonzero')
