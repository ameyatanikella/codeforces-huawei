"""Evaluate multiple post-processors on the exact same stored history and label set."""
import os,sys,subprocess,csv,hashlib,random,math,statistics as st,collections as co,concurrent.futures as cf
from pathlib import Path
D=Path(os.environ['D'])
name,source,period,*options=sys.argv[1:]
arms=['casebase',*options]
jobs=[];rng=random.Random(391333);outdir=D/name;outdir.mkdir(exist_ok=True)
def score(p,q):
 raw=subprocess.run([D/'score',p,q],capture_output=True,text=True)
 v=dict(x.split(': ',1)for x in raw.stdout.splitlines()if ': 'in x)
 assert raw.returncode==0 and v['valid']=='yes',(p,q,v)
 return float(v['points'])
def one(job):
 k,a=job
 p=D/k.split('_')[0]/(k+'.in');base=D/source/(k+'.start')
 out=outdir/(k+'_'+a+'.out')
 binary,*params=a.split(':')
 f=D/source/(k+'.bin')
 if not f.is_file():
  out.write_bytes(base.read_bytes());z=score(p,out);v=[0.,0.,0.,0.,0.,z,z,0.]
 else:
  e=dict(os.environ,ROUTE_TL=period,ROUTE_RNG='12345',BATCHFILE=str(f),SAVE=str(out))
  e.update(dict(v.split('=')for v in params))
  res=subprocess.run([D/binary,base],stdin=p.open('rb'),capture_output=True,text=True,env=e,timeout=8)
  assert not res.returncode,(a,k,res.stderr[-120:])
  v=list(map(float,res.stdout.split()));z=score(p,out)
  assert abs(v[-2]-z)<1e-8 and v[-1]<2.,(a,k,v,z)
 if a=='casebase':assert abs(v[-3]-score(p,base))<1.e-8
 return [k,a,*v,hashlib.sha256(out.read_bytes()).hexdigest()]
for row in csv.DictReader(open(source+'.csv')):
 if row['arm']!='cabinet':continue
 order=arms.copy();rng.shuffle(order);jobs.extend((row['file'],a)for a in order)
 assert row['valid']=='1',row
for a in arms:assert (D/a.split(':')[0]).is_file()
data=co.defaultdict(dict)
with cf.ThreadPoolExecutor(int(os.environ.get('WORKERS',6)))as pool,open(name+'.csv','w')as f:
 w=csv.writer(f);w.writerow('file arm scans objects span merged won start finish elapsed hash'.split())
 for i,q in enumerate(pool.map(one,jobs)):
  w.writerow(q);k,a=q[:2]
  data[k][a]=q
  if i%250==249:print(i+1,len(jobs),flush=True)
print('cases',len(data),'matched advances over input, paired SE vs casebase, W/L/T, rate, records')
for a in arms:
 t=co.defaultdict(list);values=[];steps=[];wins=0
 for k,r in sorted(data.items()):
  q=r[a]
  assert all(row[-4]==q[-4]for row in r.values())
  values.append(q[-3]-q[-4]);steps.append(q[2]/q[-2]if q[-2]>0 else 0.);wins+=q[6]
  t[k.split('_')[1]].append(q[-3]-r['casebase'][-3])
 d=[25*st.mean(h)for h in t.values()]
 b=sum(t.values(),[])
 print(a,round(st.mean(values)*25,5),round(st.mean(d),5),round(st.stdev(d)/math.sqrt(len(d)),5),*[sum((z>1e-9)-(z< -1e-9)==r for z in b)for r in (1,-1,0)],int(st.mean(steps)),int(wins))
