from pathlib import Path
import csv,sys,subprocess
d=Path(__file__).parent
arms=dict(q.split(':')for q in sys.argv[1:])
args0=['tempo:temporelease-cpu','eddy:eddyfinal-cpu']+[v+':'+k+'-cpu'for v,k in arms.items()]
subprocess.run(['python3',d/'four.py','link2','shore50','1.7',*args0],check=True)
cases=[]
for n in arms:
 t='link1'if n=='hawser'else'lap2'
 for ref in ['eddy','tempo']:
  alt=t
  for q in ['link2:link2',t+':'+alt+',link2:link2']:
   if ref=='tempo' and q.startswith('lap2:'):continue
   cases.append(n+'/'+ref+'/'+q)
subprocess.run(['python3',d/'paired_cpu.py','transfer',*cases],check=True)
subprocess.run(['python3',d/'audit.py','link2'],check=True)
