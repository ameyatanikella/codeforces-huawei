"""Local experiment. Match total proposal counts per generated input,
retain its original wall budget for initialization, and evaluate just
before the final sweep. None of these binaries is a release."""
from progress_build import *
import statistics as st
def isolate(k):
 from excursion import trace
 z=tagged(k)
 def put(a,t):
  nonlocal z
  assert z.count(a)==1,(k,a,z.count(a))
  z=z.replace(a,t)
 put(' labProgress.begin(start);',''' labProgress.begin(start);
 const long localSteps=atol(envs("LOCAL_STEPS","8192"))+256;
 deadline=elapsed()+11.;''')
 m=z.index('labProgress.begin(start);')
 h=z[:m];z=z[m:]
 z=z.replace('if(t>deadline)break;','if(t>deadline||iters>=localSteps)break;',1)
 # Retain a candidate's deliberate phase duration changes. Only switch
 # the underlying clock to the common number of proposal opportunities.
 if 'double frac=timetable.apply((t-start)*invDur);fraction=frac;' in z:
  put('double frac=timetable.apply((t-start)*invDur);fraction=frac;','double frac=timetable.apply(double(iters)/localSteps);fraction=frac;')
 else:
  put('double frac=(t-start)*invDur;fraction=frac;','double frac=double(iters)/localSteps;fraction=frac;')
 put('labProgress.end();cur=BEST.p.empty()?cur:BEST;', '''labProgress.end();
   if(getenv("LOCAL_STEPS")){
    if(BEST.p.empty()||!validOrder(BEST.p)||fullCost(BEST.p)>B)return 4;
    labProgress.show();
    for(int i=0;i<N;i++)printf("%d ",BEST.p[mirrored?N-1-i:i]+1);
    return 0;
   }
   cur=BEST.p.empty()?cur:BEST;''')
 assert 'iters>=localSteps'in z
 return trace(h+z)
def configs(tag,n):
 keys=sources(n);targets=[]
 for t in ['observeL','observeM']:
  grouped={}
  for r in csv.DictReader((d/(t+'.csv')).open()):
   arm=r['name'];c=r['case']
   if not arm.startswith('observe_') or arm[8:]not in keys:continue
   q=next(v.split()for v in (b/t/(c+'_'+arm+'.log')).read_text().splitlines()if v.startswith('observe '))
   grouped.setdefault(c,[]).append(int(q[3]))
  assert len(grouped)==25 and all(len(v)==n for v in grouped.values())
  target={k:int(st.median(v))//8192*8192 for k,v in grouped.items()}
  assert all(v>0 for v in target.values())
  print(t,min(target.values()),int(st.median(target.values())),max(target.values()),flush=True)
  if not os.getenv('inspect'):
   with (b/(tag+t[-1]+'.plan')).open('w')as f:
    for k,v in sorted(target.items()):print(k,v,file=f)
def write(n):
 names=sources(n);jobs=[]
 configs('equal',n)
 for name in names:
  src=isolate(name)
  exe='equal_'+name
  file=b/(exe+'.cpp')
  if not(file.exists() and file.read_text()==src and file.with_suffix('').is_file()and file.with_suffix('').stat().st_mtime>file.stat().st_mtime):
   jobs.append(exe)
   if not os.getenv('inspect'):file.write_text(src)
 print('fixed proposals',len(names),len(jobs),'builds',flush=True)
 if os.getenv('inspect'):return
 for i in range(0,len(jobs),7):
  subprocess.run(['bash',str(d/'compile.sh'),*jobs[i:i+7]],check=True)
  print('completed',min(i+7,len(jobs)),len(jobs),flush=True)
 (b/'equal_arms.txt').write_text(' '.join('equal_'+k for k in names)+'\n')
if __name__=='__main__':write(63)
