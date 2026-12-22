"""Match judge iteration counts on shared synthetic probes by constraint regime.

The same budget applies to every program on the same input. The scale derives
only from computational throughput. No scores, judge IDs or hidden inputs enter.
"""
from common import *
import inspect
def calibrate():
 table=[[]for _ in range(3)]
 for ident in ['','12','23']:
  local=list(csv.DictReader((k/f'calibration{ident}.csv').open()))
  for r in csv.DictReader((k/f'capacity{ident}_cf.csv').open()):
   family=int(r['family'])
   same=[s for s in local if s['family']==r['family']]
   assert len(same)==7 and all(abs(float(r['initial'])-float(s['initial']))<1e-5 for s in same)
   table[family].append(float(r['steps'])*st.median(float(s['tl'])/float(s['steps'])for s in same))
 return list(map(st.median,table))
clocks=calibrate()
factor=1.
physical=6
def indicator():
 data=sp.check_output([j/'shortpace','5','fast'],text=True)
 return st.median(float(z.split()[1])for z in data.splitlines())
def regime(q):
 return 3.30 if q>2.85 else 1.0
def budget(case,tl):
 n=case['n'];p=case['arcs']/n
 x=case['mean_span']/n
 a,b,c=clocks
 if p==0 and x>.99999:reference=a
 else:
  # The general window path is active as soon as even one interval binds.
  pressure=min(1.,max(0.,(p-1.)/3.,(.50-x)/.30))
  reference=b+(c-b)*pressure
 return round(tl/3.6*reference*factor,4)
def bind():
 s=inspect.getsource(trial).replace('def trial(','def adaptive_trial(')
 assert s.count('str(tl),ROUTE_RNG')==1 and s.count('tl=tl,seed=seed')==1
 s=s.replace('str(tl),ROUTE_RNG','str(budget(r,tl)),ROUTE_RNG').replace('tl=tl,seed=seed','tl=tl,clocks=clocks,per_input={r["id"]:budget(r,tl) for r in rows},seed=seed')
 # Solver budget uses wall time. Rerun a trial if the system suspended
 # between opening and completing its output. Keep both physical files.
 a=s.index("  with p.open('rb')as src")
 b=s.index("  z=sp.check_output",a)
 body=s[a:b]
 s=s[:a]+'  for attempt in range(64):\n'+''.join(' '+t+'\n'for t in body.splitlines())+"""
   stamp=out.stat()
   if stamp.st_mtime-getattr(stamp,'st_birthtime',stamp.st_mtime)-elapsed<=.12:break
   out.rename(sub/(k+'.sleep'+str(attempt)+'.out'))
   err.rename(sub/(k+'.sleep'+str(attempt)+'.log'))
  else:raise RuntimeError('repeated suspension')
"""+s[b:]
 # Interleave versions on each input so speed regime is shared.
 s=s.replace('rng.shuffle(jobs)',"""rng.shuffle(rows)
 jobs=[]
 for case in rows:
  sequence=tags[:];rng.shuffle(sequence)
  jobs.extend((case,t)for t in sequence)""")
 s=s.replace('ThreadPoolExecutor(7)','ThreadPoolExecutor(physical)').replace('timeout=tl*3+6','timeout=budget(r,tl)*3+6')
 s=s.replace('tl=tl,clocks=clocks','tl=tl,workers=physical,scale=factor,clocks=clocks')
 # A fixed-work probe is measured before and after each trial. When
 # running at one-third throughput, the local wall target grows to
 # preserve work. Discard regime crossings independent of score.
 s=s.replace("  for attempt in range(64):","""  for attempt in range(64):
   start_probe=indicator()
   limit=round(budget(r,tl)*regime(start_probe),4)
   env['ROUTE_TL']=str(limit)""")
 s=s.replace('timeout=budget(r,tl)*3+6','timeout=limit*3+6')
 s=s.replace("   stamp=out.stat()", """   end_probe=indicator()
   with (sub/(k+'.runtime')).open('a')as timing:
    print(limit,round(elapsed,6),start_probe,end_probe,file=timing)
   stamp=out.stat()""")
 s=s.replace('elapsed<=.12:break','elapsed<=.12 and (regime(start_probe)==regime(end_probe) or attempt>=3):break')
 ns=globals();exec(s,ns)
 return ns['adaptive_trial']
test=bind()
def pace(label):
 global physical,factor
 from loadcheck import capacity
 physical,factor=capacity(label)
 if factor>2.:factor/=3.30
 print("workers",physical,"time multiplier",round(factor,3),flush=True)

if __name__=='__main__':
 print('local TL equivalent to CF',clocks)
 for group in ['balance6','balance7','balance8','balance9','balance10','balance11']:
  t=[budget(q,3.6)for q in profiles(group,1)]
  print(group,'avg/min/max',round(st.mean(t),3),min(t),max(t))
