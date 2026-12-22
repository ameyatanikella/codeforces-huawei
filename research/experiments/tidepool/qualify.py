import csv,sys,subprocess,hashlib
from pathlib import Path
from four import seeds
d=Path(__file__).parent
def results(tag):
 return {(r['variant'],r['reference']):r for r in csv.DictReader((d/(tag+'.csv')).open())}
def decide(tag,fresh):
 p=results(tag);q=results(fresh)
 for n in sorted(set(a for a,b in p),key=lambda n:-float(p[n,'eddy']['delta25'])):
  r=p[n,'eddy'];t=p[n,'tempo'];f=q[n,'eddy']
  if min(float(r['delta25']),float(r['delta_worst25']),float(t['delta25']),float(t['delta_worst25']),float(f['delta25']))<=0:continue
  if min(sum(float(x[str(z)])>0 for z in seeds)for x in (r,t))<3:continue
  if float(r['min_drop_one_family'])<=0:continue
  return n
def run(n):
 subprocess.run(['bash',d/'pack.sh',n],check=True)
 p=Path('versions/compact',n+'.cpp')
 if p.stat().st_size+p.read_bytes().count(b'\n')>65536:
  subprocess.run(['python3',d/'squeeze.py','research/sources/former_names/solver_'+n+'.cpp',p],check=True)
  subprocess.run(['python3',d/'measure.py',n+'final:'+str(p)],check=True)
 def code(exe):
  return subprocess.check_output(['otool','-t','bin/stride/'+exe+'-cpu']).split(b'\n',1)[1]
 assert code(n)==code(n+'final')
 print('source',n,p.stat().st_size,hashlib.sha256(p.read_bytes()).hexdigest(),flush=True)
 subprocess.run(['bash',d/'guard.sh',n,'transfer'],check=True)
 subprocess.run(['python3',d/'audit.py',n+'guard',n+'_cliffs',n+'_density'],check=True)
if __name__=='__main__':
 n=decide(*sys.argv[1:])
 print('qualifier',n,flush=True)
 if n:run(n)
 if n and len(sys.argv)==3:
  import time
  deadline=time.monotonic()+130
  while not (Path('bin/stride')/(n+'.verified')).exists() and time.monotonic()<deadline:time.sleep(1)
