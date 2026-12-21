import csv,subprocess,os,sys,time,random,hashlib,statistics as st,concurrent.futures as fu
from pathlib import Path
d=Path('bin/stride')
out=Path(__file__).parent
seeds=[102211,337541,604141,838351]
def run(tag,folder,tl,*arms):
 extra=out/(tag+'.arms')
 if extra.is_file():arms=(*arms,*extra.read_text().split())
 dest=d/tag;dest.mkdir()
 cases=sorted((d/folder).glob('*.in'))
 jobs=[(f,i) for i in seeds for f in cases];r=random.Random(14088);r.shuffle(jobs)
 specs=dict((k,v or k)for k,_,v in (arg.partition(':')for arg in arms))
 (dest/'cmd.txt').write_text(' '.join(sys.argv)+'\n'+'\n'.join(k+' '+hashlib.sha256((d/v).read_bytes()).hexdigest()for k,v in specs.items()))
 def instance(task):
  f,i,k=task
  p=dest/(f.stem+'_'+str(i)+'_'+k+'.out')
  env=dict(os.environ,ROUTE_RNG=str(i),ROUTE_TL=tl)
  start=time.monotonic()
  with f.open() as inp,p.open('w')as order,p.with_suffix('.log').open('w')as log:
   try:q=subprocess.run([d/specs[k]],stdin=inp,stdout=order,stderr=log,env=env,timeout=float(tl)*(5 if specs[k].endswith("-cpu") else 1)+1.0)
   except subprocess.TimeoutExpired:q=None
  t=round(time.monotonic()-start,4)
  a=subprocess.run([d/'score',f,p],text=True,capture_output=True).stdout.splitlines()
  ok=q and q.returncode==0 and a and a[0]=='valid: yes'
  if not ok:print('invalid',p,a[:2],flush=True)
  return [f.stem,i,k,t]+([a[-1].split()[-1],a[1].split()[1],a[1].split()[-1],a[2].split()[1],a[3].split()[1]] if ok else [0,-1,0,0,0])
 todo=[(f,i,k)for f,i in jobs for k in r.sample(list(specs),len(specs))]
 with (out/(tag+'.csv')).open('x',newline='')as log,fu.ThreadPoolExecutor(int(os.getenv("WORKERS",9)))as pool:
  w=csv.writer(log);w.writerow('case seed arm time points cost budget gain risk'.split())
  for i,row in enumerate(pool.map(instance,todo),1):
   w.writerow(row);log.flush()
   if i%(25*len(specs))==0:print(i,len(todo),flush=True)
 if 'summit' in specs:report([tag])
def report(tags,base='summit'):
 x={}
 for tag in tags:
  for v in csv.DictReader((out/(tag+'.csv')).open()):x.setdefault(v['arm'],{})[v['case'],int(v['seed'])]=float(v['points'])
 for k,a in sorted(x.items()):
  common=sorted(set(x[base])&set(a));fs=sorted({f for f,i in common if all((f,j)in a and (f,j)in x[base]for j in seeds)})
  if not fs:continue
  z=lambda b,f:[b[f,i]for i in seeds]
  diff=[st.mean(z(a,f))-st.mean(z(x[base],f)) for f in fs]
  gains=[25*st.mean(a[f,i]-x[base][f,i] for f in fs)for i in seeds]
  print('%-10s %2d mean25 %8.3f Δ %+.4f se %.4f worst25 %8.3f minΔ %+.4f seeds'%(k,len(fs),25*st.mean(st.mean(z(a,f))for f in fs),25*st.mean(diff),25*st.stdev(diff)/len(fs)**.5 if len(fs)>1 else 0,25*st.mean(min(z(a,f))for f in fs),min(diff)), ' '.join('%+.3f'%m for m in gains))
if __name__=='__main__':
 if sys.argv[1]=='show':report(sys.argv[2:],os.getenv('BASE','summit'))
 else:run(*sys.argv[1:])
