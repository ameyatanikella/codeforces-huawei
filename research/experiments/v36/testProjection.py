"""Locked replay of the post-anneal DP on fixed stored histories."""
import random, os, sys, hashlib, statistics as st, math, csv, collections as co
from pathlib import Path
import subprocess, concurrent.futures as cf
D=Path(os.environ['D'])
name,source,seconds,*args=sys.argv[1:]
archive=D/name
archive.mkdir(exist_ok=True)
if not args:raise ValueError('Choose at least one candidate')
def rows():
 data={}
 for r in csv.DictReader(open(source+'.csv')):
  if not r['arm'].startswith('trellis:'):continue
  k=r['file'];log=D/source/(k+'_'+r['arm']+'.bin')
  if not log.exists():
   assert int(k.split('_N')[-1])<50
   continue
  data[k]=log
 assert len(data)==96
 return data
cohort=rows()
arms=['trellis','indexed',*args]
labels={n:i for i,n in enumerate(arms)}
assert len(arms)==len(labels)
for arm in arms:assert (D/arm.split(':')[0]).is_file()
rng=random.Random(454771)
tasks=[]
for case in sorted(cohort):
 order=arms.copy();rng.shuffle(order)
 tasks.extend((case,label)for label in order)
def one(task):
 k,a=task
 inst=D/k.split('_')[0]/(k+'.in')
 dest=archive/(k+'_'+str(labels[a]))
 out=dest.with_suffix('.out')
 binary,*options=a.split(':')
 e=dict(os.environ,ROUTE_TL=seconds,SAVE=str(out),ROWS='1680')
 e.update(dict(x.split('=')for x in options))
 with inst.open('rb')as stream:
  r=subprocess.run([D/binary,cohort[k]],env=e,stdin=stream,capture_output=True,text=True,timeout=8)
 dest.with_suffix('.err').write_text(r.stderr)
 assert not r.returncode,(k,a,r.returncode,r.stderr[-300:])
 z=subprocess.check_output([D/'score',inst,out],text=True)
 dest.with_suffix('.score').write_text(z)
 val=float(z.split()[-1]);m=list(map(float,r.stdout.split()))
 assert len(m)==8 and abs(val-m[6])<1e-8,(a,k,val,m)
 h=hashlib.sha256(out.read_bytes()).hexdigest()
 return dict(file=k,arm=a,**dict(zip('rows cells links probes overflow initial points elapsed'.split(),m)),sha=h,dest=out.name)
data=co.defaultdict(dict)
with open(name+'.csv','w')as file,cf.ThreadPoolExecutor(int(os.getenv('WORKERS','4')))as pool:
 for i,r in enumerate(pool.map(one,tasks)):
  if i==0:
   w=csv.DictWriter(file,fieldnames=list(r))
   w.writeheader()
  w.writerow(r);data[r['file']][r['arm']]=r
  if (i+1)%100==0:print(i+1,'/',len(tasks),flush=True);file.flush()
print('96 cached starts, four panels including four unchanged N=30 cases')
print('method delta25 vs ordinary pairedSE W/L/T seconds p90 overflow cells(k) checks(k) arcs(k)')
for a in arms:
 d=co.defaultdict(list);items=[]
 for k,n in data.items():
  x=n[a];y=n['trellis'];items.append(x)
  assert y['initial']==x['initial'] and x['points']>=x['initial']-1e-8
  if a=='indexed'and y['overflow']==x['overflow']==0 and max(x['elapsed'],y['elapsed'])<float(seconds)*.98:
   assert abs(x['points']-y['points'])<1e-8,(k,x,y)
   assert x['links']==y['links']and x['cells']==y['cells'],(k,x,y)
  d[k.split('_')[1]].append(x['points']-y['points'])
 gains=[st.mean(v)for v in d.values()]+[0]
 allv=sum(d.values(),[])+[0]*4
 limits=sorted(x['elapsed']for x in items)
 print(a,round(sum(x['points']-x['initial'] for x in items)/4,6),round(sum(gains),6),round(st.stdev(gains)*5,6),*[sum((z>1.e-8)-(z< -1.e-8)==j for z in allv)for j in (1,-1,0)],round(st.mean(limits),5),round(limits[int(.90*len(limits))],5),int(sum(x['overflow']for x in items)),*[round(st.mean(x[t]for x in items)*.001,2)for t in ('cells','probes','links')])
