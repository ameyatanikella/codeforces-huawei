import os,csv,statistics as st,sys,subprocess as sp,concurrent.futures
from pathlib import Path
b=Path('bin/sparrow')
d=Path(__file__).parent
path=d/'fringeAudit.csv'
controls='falcon_min falcon_min:r eagle_min eagle_min:r harrier_min harrier_min:r spinnaker spinnaker:r aim:31 aim:511 aimH:63 aimH:511 rhythm:2 incline:8'.split()
def run(job):
 tag,folder,c=job
 txt=b/'fringeRaw'/(tag+'_'+c+'.txt')
 txt.write_text(str(len(controls))+'\n'+'\n'.join((b/tag/(c+'_'+solver+'.out')).read_text().strip()for solver in controls))
 env=dict(os.environ,START=str(b/tag/(c+'_falcon_min.out')),PAIRFILE=str(txt))
 with open(b/folder/(c+'.in'))as f:
  v=sp.run([b/'fringeProbe'],env=env,stdin=f,stdout=sp.DEVNULL,stderr=sp.PIPE,timeout=15)
 if v.returncode or not v.stderr.startswith(b'fringeAudit'):raise ValueError((job,v.returncode,v.stderr[:200]))
 return (tag,c,*v.stderr.decode().split()[1:])
if 'collect' in sys.argv:
 (b/'fringeRaw').mkdir(exist_ok=True)
 jobs=[]
 for tag,folder in [('studyAlpine','alpine'),('studyIndigo','indigo')]:
  rows=list(csv.DictReader((d/(tag+'.csv')).open()))
  assert set(controls)<=set(x['name']for x in rows)
  for name in sorted(set(x['case']for x in rows)):jobs.append((tag,folder,name))
 with concurrent.futures.ThreadPoolExecutor(7)as pool,path.open('x')as f:
  w=csv.writer(f);w.writerow('panel case pairs tested mixed wins records states calls seconds gain falcon best extra'.split())
  for row in pool.map(run,jobs):w.writerow(row);f.flush()
allrows=list(csv.DictReader(path.open()))
for tag in ['studyAlpine','studyIndigo','all']:
 rows=[r for r in allrows if tag=='all'or tag==r['panel']]
 s=lambda key:sum(float(r[key]) for r in rows)
 print(tag,len(rows),'cases | pairs tested hybrid wins records states calls',*[int(s(k)) for k in 'pairs tested mixed wins records states calls'.split()])
 print('us per solve %.2f, gain per 25: pairs %.5f, Falcon pair %.5f, global %.5f, cases beyond pool %d'%(1.e6*s('seconds')/s('calls'),25*s('gain')/s('pairs'),25*s('falcon')/len(rows),25*s('extra')/len(rows),sum(float(r['extra'])>1.e-8 for r in rows)))
