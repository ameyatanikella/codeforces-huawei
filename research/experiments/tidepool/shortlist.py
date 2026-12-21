"""Screen on measured development cohorts and freeze validation arms before new draws."""
from pathlib import Path
import csv,sys,subprocess
from four import seeds
from qualify import results
d=Path(__file__).parent
def best(tag,comp):
 g=results(tag+'scores')
 p=results(comp)
 ok=[]
 for n,ref in g:
  if ref!='eddy':continue
  r=g[n,'eddy'];r1=g[n,'tempo'];r2=p[n,'spinnaker']
  print(n,*[round(float(r['delta25']),5)for r in (r,r1,r2)])
  if min(float(r['delta25']),float(r['delta_worst25']),float(r1['delta25']),float(r1['delta_worst25']))<=0:continue
  if sum(float(r[str(k)])>0 for k in seeds)<2:continue
  ok.append((float(r['delta25']),n))
 if ok:return max(ok)[1]
def validate():
 arms=[]
 for tag,comp in [('fixcourse','inheritance'),('helmsman','steering')]:
  n=best(tag,comp)
  if n:arms.append((n,tag))
 print('frozen',arms,flush=True)
 if not arms:return
 (d/'anchorcheck.arms').write_text('spinnaker:spinnakerfinal-cpu\n')
 subprocess.run(['bash',d/'line.sh','anchorcheck','breakwater50','90547084471','steering',*[n for n,t in arms]],check=True)
 specs=[f'{n}/{ref}/{t}:{t},anchorcheck:anchorcheck'for n,t in arms for ref in ('eddy','tempo','spinnaker')]
 subprocess.run(['python3',d/'paired_cpu.py','anchorstats',*specs],check=True)
if __name__=='__main__':validate()
