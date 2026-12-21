from pathlib import Path
import subprocess as sp,sys,csv,statistics as st,os,random,concurrent.futures as cf,collections,time
d=Path(__file__).parent
b=Path('bin/sparrow')
tag,exe,tl,*modes=sys.argv[1:]
ref=os.getenv('REF','initial')
arm=os.getenv('ARM','spinnaker')
group=Path(os.getenv('GROUP','bin/stride/crestR3_100'))
cases={r['case']:float(r['points']) for r in csv.DictReader((d/(ref+'.csv')).open()) if r['name']==arm and (not os.getenv('PANEL') or int(r['case'][1:3]) in list(map(int,os.getenv('PANEL').split(','))))}
def run(job):
 name,mode=job
 p=group/(name+'.in');out=b/tag/(name+'_'+mode+'.out')
 env=dict(os.environ,ROUTE_TL=tl,MODE=mode,START=str(b/ref/(name+'_'+arm+'.out')),ROUTE_RNG=str(77137+int(name[6])*14142))
 stt=time.monotonic()
 with p.open() as f,out.open('w') as o:
  r=sp.run([b/exe],env=env,stdin=f,stdout=o,capture_output=False,stderr=sp.PIPE,timeout=30+float(tl))
 dt=time.monotonic()-stt
 v=sp.run(['bin/scorer',p,out],capture_output=True,text=True)
 if v.returncode or r.returncode:raise ValueError((name,mode,r.returncode,v.stdout,r.stderr[:400]))
 pt=float(v.stdout.split()[-1]);diff=pt-cases[name]
 if diff<-1e-7:raise ValueError((name,mode,diff))
 return [name,mode,pt,diff,round(dt,4),r.stderr.decode().strip()]
(b/tag).mkdir(exist_ok=True)
jobs=[(c,m)for c in cases for m in modes];random.Random(521).shuffle(jobs)
by=collections.defaultdict(list)
with cf.ThreadPoolExecutor(int(os.getenv('WORK','7'))) as pool,open(d/(tag+'.csv'),'x')as f:
 w=csv.writer(f);w.writerow(['case','arm','score','delta','time','stats'])
 for row in pool.map(run,jobs):w.writerow(row);f.flush();by[row[1]].append(row[3])
for m,a in by.items():print(m,len(a),'total',round(st.mean(a)*25,4),'SE',round(st.stdev(a)*25/len(a)**.5,4),'wins',sum(x>1e-7 for x in a),round(max(a),4))
