"""Only for local measurement. Charge exactly the requested amount of
processor time on macOS. Never modify the archived or published source."""
from build import *
import re
def cpu(z):
 a,count=re.subn(r'if\s*\(!CPU_BUDGET\)\s*return wall;', 'if(!CPU_BUDGET)return double(clock()-CPU_START)/CLOCKS_PER_SEC;',z)
 assert count==2,count
 return a
def cpumany(table):
 jobs=[]
 for k,z in table.items():
  name='cpu_'+k
  target=B/name
  a=cpu(z)
  if target.is_file()and target.with_suffix('.cpp').read_text()==a:continue
  jobs.append((name,a))
 with concurrent.futures.ThreadPoolExecutor(4)as pool:list(pool.map(lambda x:compile_one(*x),jobs))
def published(names):
 return {k:Path('versions/compact',k+'.cpp').read_text()for k in names}
if __name__=='__main__':
 from vacancy import vacancy
 from gapval import gapval
 from pricing import pricing
 z=published('v36d v38_original kagu mr01 mr02 mr03 dunlin'.split())
 z.update(vacancy=vacancy(kagu()),gapval=gapval(kagu()),pricing=pricing(kagu()))
 for k,v in z.items():print(k,len(cpu(v)))
 if len(sys.argv)>1:
  cpumany(z)
  from crossing import audit
  many({'gapAud':audit(replace(z['gapval'],'struct Filter{','static int debt=0;\nstruct Filter{')),'vacAud':vacancy(kagu(),None,True)})
