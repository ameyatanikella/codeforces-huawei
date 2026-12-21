# usage: python3 bench.py OUT BINS DIRS TL SEEDS [STRIDE] [WORKERS]   (first bin = baseline)
#        python3 bench.py OUT.csv [BASE]                               (summarize)
import concurrent.futures as cf,os,random,csv,sys,subprocess,tempfile,re,statistics as st
from pathlib import Path
D=Path(__file__).resolve().parent
def summary(src,base=None):
 data={};order=[]
 for r in csv.DictReader(open(src)):
  data.setdefault(r['suite'],{}).setdefault(r['solver'],{}).setdefault(r['file'],{})[r['seed']]=float(r['points'])
  if r['solver'] not in order:order.append(r['solver'])
 base=base or order[0]
 allg={}
 for d,r in sorted(data.items()):
  ref=r.get(base)
  if not ref:continue
  for b,u in sorted(r.items()):
   if b==base:continue
   inds=sorted(i for i in ref.keys()&u.keys() if ref[i].keys()==u[i].keys())
   if len(inds)<2:continue
   bs=[st.mean(ref[i].values()) for i in inds]
   g=[st.mean(u[i].values())-x for i,x in zip(inds,bs)]
   allg.setdefault(b,[]).extend(zip(bs,g))
   n=len(inds);tt=st.mean(g)*n**.5/max(st.stdev(g),1e-12)
   print('%-8s %-9s %2d %9.3f %+8.3f %+.3f%% %2dW %2dL t=%+.2f'%(d,b,n,sum(bs),sum(g),100*sum(g)/sum(bs),sum(x>1e-7 for x in g),sum(x< -1e-7 for x in g),tt))
 for b,v in allg.items():
  g=[x[1] for x in v];bs=sum(x[0] for x in v);n=len(g);tt=st.mean(g)*n**.5/max(st.stdev(g),1e-12)
  print('%-8s %-9s %2d %9.3f %+8.3f %+.3f%% %2dW %2dL t=%+.2f'%('ALL',b,n,bs,sum(g),100*sum(g)/bs,sum(x>1e-7 for x in g),sum(x< -1e-7 for x in g),tt))
if len(sys.argv)<6:
 summary(Path(sys.argv[1]),sys.argv[2] if len(sys.argv)>2 else None);sys.exit()
out,bins,dirs,tl,seeds=sys.argv[1:6]
stride=int(sys.argv[6]) if len(sys.argv)>6 else 1
workers=int(sys.argv[7]) if len(sys.argv)>7 else 5
jobs=[]
for d in dirs.split(','):
 inst=sorted(Path(d).glob('*.in'))[::stride]
 assert inst,d
 for i in inst:
  for seed in seeds.split(','):
   for b in bins.split(','):jobs.append((i,seed,b))
random.Random(41257).shuffle(jobs)
def run(t):
 i,seed,b=t
 name,_,arm=b.partition('@')
 with tempfile.NamedTemporaryFile() as f,open(i) as fi:
  arm,*kv=arm.split(':')
  env=dict(os.environ,ROUTE_TL=tl,ROUTE_RNG=seed,ARM=arm or '0',ROUTE_VERBOSE='1',**dict(x.split('=') for x in kv))
  a=subprocess.run([str(D/name)],stdin=fi,stdout=f,env=env,check=True,stderr=subprocess.PIPE,text=True,timeout=30)
  score=subprocess.check_output([str(D/'score'),str(i),f.name],text=True)
  if 'valid: yes' not in score:print('INVALID',i,seed,b,score,file=sys.stderr)
  pts=score.split()[-1] if 'valid: yes' in score else '0'
  return [i.parent.name,i.name,seed,b,tl,pts,a.stderr.strip().splitlines()[-1] if a.stderr.strip() else '']
src=D/(out+'.csv')
with open(src,'w') as f,cf.ThreadPoolExecutor(workers) as pool:
 w=csv.writer(f);w.writerow('suite file seed solver limit points detail'.split())
 for row in pool.map(run,jobs):w.writerow(row);f.flush()
summary(src,bins.split(",")[0])
