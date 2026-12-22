"""Extend two frozen proposal-count panels. Keep one local seed and
the exact archived target for each sibling. No post-anneal refinement."""
from isowork import *
from workshop import trial
import yoke,terrace
keys=sources(117)[90:]
new=['gyrfalcon','yoke3ab','yoke129ab','terrace257ab']
def solver(n):
 if n in ['yoke3ab','yoke129ab']:return yoke.make(isolate('dunlin'),int(n[4:-2]))
 if n=='terrace257ab':return terrace.make(isolate('dunlin'),257)
 return isolate(n)
def build():
 jobs=[]
 for n in keys+new+['dunlin','kagu']:
  z=solver(n)
  k='equal_'+n
  p=b/(k+'.cpp')
  if p.exists():assert p.read_text()==z
  else:
   with p.open('x')as f:f.write(z)
  if not p.with_suffix('').exists()or p.with_suffix('').stat().st_mtime<p.stat().st_mtime:jobs.append(k)
 print(len(jobs),'new fixed proposal executables',flush=True)
 for i in range(0,len(jobs),7):
  subprocess.run(['bash',str(d/'compile.sh'),*jobs[i:i+7]],check=True)
  print('builds complete',min(i+7,len(jobs)),flush=True)
def run():
 for part,folder,seed in [('L','lagoon',7109947),('M','mesa',7092814)]:
  os.environ['EQUAL_PLAN']='equal'+part
  tag='stepHold'+part
  arms=['equal_'+n for n in keys+new+['dunlin','kagu']]
  trial(tag,folder,2,arms,1.89,seed)
  audit(tag)
def audit(tag):
 targets={p:int(n)for p,n in (v.split()for v in (b/('equal'+tag[-1]+'.plan')).read_text().splitlines())}
 count=0;worst=0;nb=0
 for r in csv.DictReader(open(d/(tag+'.csv'))):
  p=r['case'];n=r['name']
  assert float(r['points'])>0
  if not n.startswith('equal_'):continue
  q=(b/tag/(p+'_'+n+'.log')).read_text()
  t=int(next(line.split()[3]for line in q.splitlines()if line.startswith('observe ')))
  worst=max(worst,abs(targets[p]-t));count+=1
  if targets[p]!=t:nb+=1
 print(tag,'observed',count,'mismatches',nb,'largest',worst,flush=True)
 assert count==25*(len(keys)+len(new)+2) and not nb
if __name__=='__main__':
 if sys.argv[1]=='build':build()
 elif sys.argv[1]=='test':run()
 elif sys.argv[1]=='check':
  for n in keys+new+['dunlin','kagu']:
   z=solver(n);assert z.count('iters>=localSteps')==1 and z.count('labProgress.show();')==2
   p=b/('equal_'+n+'.cpp')
   if p.exists():assert p.read_text()==z
  print('valid templates',len(keys)+len(new)+2)
