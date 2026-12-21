import subprocess as sp,os,concurrent.futures as cf,sys,csv
from pathlib import Path
d=Path('bin/mosaic')
tag=sys.argv[1];out=d/tag;out.mkdir()
def run(job):
 f,span,dep,fan=job
 a=Path('bin/cf_local/runs/window39c100')/(f.stem+'_v38_original.out')
 t=out/(f.stem+'_'+span+'.out')
 with f.open('rb')as inp,t.open('wb') as o:
  r=sp.run([d/'tileprobe',a],stdin=inp,stdout=o,stderr=sp.PIPE,text=True,env=dict(os.environ,SPAN=span,DEPTH=dep,FAN=fan,ROUTE_TL=os.getenv('TL','.42')),check=True)
 v=sp.check_output(['bin/scorer',f,t],text=True)
 assert 'valid: yes' in v
 return [f.stem,span]+r.stderr.split()
fs=sorted(Path('bin/cf_local/cases/s1217a').glob('p*_s00*.in'))
jobs=[(f,*q.split('-')) for f in fs for q in sys.argv[2:]]
with (out/'data.csv').open('w') as log,cf.ThreadPoolExecutor(9)as pool:
 w=csv.writer(log)
 for x in pool.map(run,jobs):w.writerow(x);log.flush()
for spec in sys.argv[2:]:
 tab=[(r[0],list(map(float,r[2:])))for r in csv.reader((out/'data.csv').open()) if r[1]==spec.split('-')[0]]
 print(spec,'sum',sum(t[1] for f,t in tab),'time',sum(t[2] for f,t in tab)/len(tab),'visited',sum(t[3] for f,t in tab),'evaluated',sum(t[5] for f,t in tab))
 for f,t in tab:
  if t[1]>1.e-8:print(f,t[1],list(map(int,t[6:])))
