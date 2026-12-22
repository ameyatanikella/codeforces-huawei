import csv, os, random, resource, subprocess, sys, time
from pathlib import Path
sys.path.insert(0,'research/experiments/directed_kopt')
from balanced_clock import budget, profiles
folder=Path(__file__).parent
tapes=Path('bin/directed_kopt/lkfixedwork')
base=Path('bin/dunlin_base/lkfixedwork')
candidate=folder/'cache'
cases=profiles('balance52',1)
selected=[cases[i-1] for i in (1,3,6,10,14,19,23,25)]
random.Random(915).shuffle(selected)
with (folder/'cache_check.csv').open('w') as f:
 writer=csv.writer(f)
 writer.writerow(['case','base_cpu','candidate_cpu','ratio','identical'])
 for k,case in enumerate(selected):
  name=case['id']
  env=dict(os.environ,ROUTE_TL=str(budget(case,3.6)),ROUTE_RNG='12345',CLOCK_TRACE=str(tapes/(name+'_first.bin')),REPLAY_TRACE='1')
  runs={}
  for prog in ([base,candidate] if k%2!=0 else [candidate,base]):
   before=resource.getrusage(resource.RUSAGE_CHILDREN)
   q=subprocess.run([prog],input=case['src'].read_bytes(),env=env,capture_output=True,check=True,timeout=45)
   after=resource.getrusage(resource.RUSAGE_CHILDREN)
   runs[prog]=(after.ru_utime-before.ru_utime,q.stdout,q.stderr)
  orig,new=runs[base],runs[candidate]
  equal=orig[1:]==new[1:]
  writer.writerow([name,orig[0],new[0],orig[0]/new[0],equal])
  f.flush()
  print(name,round(orig[0]/new[0],4),equal,flush=True)
  assert equal,(orig[2],new[2])
