import os,sys,csv,subprocess,statistics as st,concurrent.futures as cf
from pathlib import Path
root=Path(os.environ['D'])
name,group,sec,*apps=sys.argv[1:]
src=list(csv.DictReader(open(group+'.csv')))
folder=root/name;folder.mkdir(exist_ok=True)
def one(job):
 r,arm=job
 k=r['file'];p=root/k.split('_')[0]/(k+'.in')
 binary,*params=arm.split(':')
 a=root/group/(k+'_'+r['arm']+'.out')
 out=folder/(k+'_'+arm+'.out')
 r=subprocess.run([root/binary,a],env=dict(os.environ,ROUTE_TL=sec,SAVE=str(out),**dict(x.split('=')for x in params)),stdin=p.open('rb'),capture_output=True,text=True)
 if r.returncode:print(k,arm,r.returncode,r.stderr);return
 t=subprocess.check_output([root/'score',p,out],text=True);data=list(map(float,r.stdout.split()))
 v=float(t.split()[-1]);assert abs(v-data[-2])<1e-8
 return [arm,k,v-data[-3],*data]
jobs=[(r,a)for r in src if r['arm']=='v27b' for a in apps]
with cf.ThreadPoolExecutor(min(9,int(os.environ.get('WORKERS',7))))as w,open(name+'.csv','w')as f:
 out=csv.writer(f)
 rows=[]
 for r in w.map(one,jobs):
  if r:out.writerow(r);f.flush();rows.append(r)
for a in apps:
 t=[v for v in rows if v[0]==a]
 z=list(zip(*(v[2:] for v in t)))
 print(a,len(t),'net, wins, sums',round(sum(z[0]),5),sum(v>0 for v in z[0]),*[round(sum(u),4) for u in z[1:]])
