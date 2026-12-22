"""Dunlin control and paired trials on inputs generated after the reset."""
import os,sys,hashlib,csv,random,math,statistics as st,json,subprocess as sp,time,re
from concurrent.futures import ThreadPoolExecutor,as_completed
from pathlib import Path
root=Path.cwd();f=Path(__file__).resolve().parent;g=root/'bin/dunlin_base'
digest=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
def base():
 assert digest(root/'versions/compact/dunlin.cpp')=='f48bc68bf07f2f3f5935b5c723fe6623f3aa5f3571741de7ce15bfb89d58adfa'
 p=f/'base.cpp';assert digest(p)==digest(root/'research/sources/former_names/solver_dunlin.cpp')
 return p.read_text()
def new(name,text):
 assert re.fullmatch('[a-zA-Z0-9_]+',name)
 p=f/(name+'.cpp')
 if p.exists():assert p.read_text()==text
 else:
  with p.open('x')as file:file.write(text)
 return p
def compile_all(*names):
 def cc(n):
  p={'v36d':root/'versions/compact/v36d.cpp','v38':root/'versions/compact/v38_original.cpp','dunlin':root/'versions/compact/dunlin.cpp'}.get(n,f/(n+'.cpp'))
  assert p.exists(),p
  dst=g/n
  tmp=g/(n+'.build')
  q=sp.run(['g++-16','-std=c++23','-O3','-march=native',p,'-o',dst],stdout=sp.PIPE,stderr=sp.STDOUT)
  tmp.write_bytes(q.stdout)
  if q.returncode:print(q.stdout.decode()[:1024]);q.check_returncode()
  sp.run([dst],env=dict(os.environ,ROUTE_TL='.07'),input=Path('research/tests/ex/ex1.in').read_bytes(),stdout=sp.DEVNULL,stderr=sp.DEVNULL,check=True)
  print(n,'ready',flush=True)
 with ThreadPoolExecutor(min(6,len(names)))as pool:list(pool.map(cc,names))
def profiles(group,sib=0):
 p=g/group
 rows=json.load((p/'manifest.json').open())['cases']
 sel=[q for q in rows if q['sibling']==sib]
 assert len(sel)==25 and len(set(q['family']for q in sel))==25
 for q in sel:
  q['src']=p/(q['id']+'.in')
  assert digest(q['src'])==q['sha']
 return sel
refs=['dunlin','dunlin~','v36d','v38','v38~','spoonbill']
def trial(name,group,sib,arms,tl=3.4,seed=12345,include=None):
 tags=refs+arms
 assert len(tags)==len(set(tags))
 sub=g/name
 rows=profiles(group,sib)
 if include:rows=[r for r in rows if r['profile'] in include]
 def extract(t):return t.rstrip('~').partition(':')
 assert all((g/extract(t)[0]).exists()for t in tags)
 jobs=[(r,t)for r in rows for t in tags]
 sub.mkdir()
 rng=random.Random(seed*71+len(tags));rng.shuffle(jobs)
 prog={t:digest(g/extract(t)[0])for t in tags}
 (sub/'info.json').write_text(json.dumps(dict(tags=tags,group=group,sibling=sib,tl=tl,seed=seed,exes=prog,inputs={r['id']:r['sha']for r in rows}),indent=1))
 def worker(j):
  r,t=j;p=r['src'];e,_,m=extract(t)
  k=r['id']+'_'+t
  out=sub/(k+'.out');err=sub/(k+'.log')
  env=dict(os.environ,ROUTE_TL=str(tl),ROUTE_RNG=str(seed),STUDY=m or '0')
  with p.open('rb')as src,out.open('xb')as dst,err.open('xb')as log:
   start=time.monotonic()
   sp.run([g/e],stdin=src,stdout=dst,stderr=log,env=env,check=True,timeout=tl*3+6)
   elapsed=time.monotonic()-start
  z=sp.check_output([root/'bin/scorer',p,out],text=True)
  assert z.startswith('valid: yes'),z
  score=dict(re.findall(r'^(\w+): (\S+)',z,re.M))
  m=int(score['cost']);assert m<=r['budget'] and float(score['points'])>0
  return [r['id'],r['family'],t,score['points'],m,r['budget'],score['gain'],score['risk'],round(elapsed,5)]
 data=f/(name+'.csv')
 with data.open('x')as file:
  w=csv.writer(file);w.writerow('id family tag points cost budget gain risk elapsed'.split())
  with ThreadPoolExecutor(7)as pool:
   pending={pool.submit(worker,j):j for j in jobs}
   try:
    for y in as_completed(pending):
     w.writerow(y.result());file.flush()
   except BaseException:
    for y in pending:y.cancel()
    raise
 print(name,len(jobs),'valid',flush=True)
def read(tags):
 data={}
 for name in tags:
  meta=json.load((g/name/'info.json').open());keys=set(meta['tags'])
  for r in csv.DictReader(open(f/(name+'.csv'))):
   k=name,r['id'];z=data.setdefault(k,{})
   assert r['tag']not in z
   z[r['tag']]=r
  assert {k[1]for k in data if k[0]==name}==set(meta['inputs'])
  assert all(set(a)==keys for k,a in data.items()if k[0]==name)
 return data
def report(tags,choices=None):
 rec=read(tags)
 def wl(v):return str(sum(x>1e-8 for x in v))+'/'+str(sum(x< -1.e-8 for x in v))
 print('name N mean SE first second W/L1 W/L2 drop2')
 for t in choices or next(iter(rec.values())):
  a=[];b=[];groups={}
  for k,row in rec.items():
   v=float(row[t]['points']);a.append(v-float(row['dunlin']['points']));b.append(v-float(row['dunlin~']['points']))
   groups.setdefault(row[t]['family'],[]).append(12.5*(a[-1]+b[-1]))
  y=[st.mean(x)for x in groups.values()]
  print(t,len(a),'%+.3f %.3f %+.3f %+.3f'%(st.mean(y),st.stdev(y)/math.sqrt(len(y)),25*st.mean(a),25*st.mean(b)),wl(a),wl(b),'%+.3f'%st.mean(sorted(y)[:-2]),flush=True)
if __name__=='__main__':
 if sys.argv[1]=='compile':compile_all(*sys.argv[2:])
 else:report(sys.argv[1:])
