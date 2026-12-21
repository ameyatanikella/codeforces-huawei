import csv,math,os,sys,concurrent.futures as cf,statistics as st,subprocess
from pathlib import Path
D=Path(os.environ['D'])
cases=[r["file"]for r in csv.DictReader(open("drift1.csv"))if r["arm"]=="v27b"and int(r['file'].split('_N')[1])>=180]
def run(j):
 k,seed,p=j
 x=[D/'drift1'/(k+'_thermalpath'+a)for a in ('',':ROUTE_RNG=93871')]
 if seed:x.reverse()
 r=subprocess.run([D/'checklists',*x],env=dict(os.environ,DUPE=str(p),SWEEPS='3'),stdin=(D/k.split('_')[0]/(k+'.in')).open('rb'),text=True,capture_output=True)
 assert r.returncode==0,(k,seed,p,r.stderr[-220:])
 return [[k,seed,p]+list(map(float,line.split()))for line in r.stdout.splitlines()]
with open('coverage78.csv','w') as f,cf.ThreadPoolExecutor(6)as pool:
 writer=csv.writer(f)
 writer.writerow('file seed price N overlap need any both out in new_overlap new_any new_both new_out new_in change'.split())
 print('dupe observations slots overlap0 overlap1 any0 any1 both0 both1 outgoing0 outgoing1 incoming0 incoming1 delta_avg')
 for p in [-1.2,0,.35,.85,1.6,3.2,8.]:
  z=[]
  for r in pool.map(run,[(k,i,p)for k in cases for i in (0,1)]):
   z.extend(r);writer.writerows(r)
  n,b,d,x,y,l,r,c,X,Y,L,R,g=map(sum,zip(*(row[3:]for row in z)))
  print(p,len(z),d,*[round(t,4) for t in [b/n/5,c/n/5,x/d,X/d,y/d,Y/d,l/d,L/d,r/d,R/d,g/n]],flush=True)
