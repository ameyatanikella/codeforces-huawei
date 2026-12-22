"""Causal proxy for the value of an ensemble, on synthetic cases only.
The extra reference file comes from a local experiment. Never part of
any contest release. Actual scores for selecting paths are used only
by the explicit optimistic upper control."""
from matched import compare as show_paired
from extensions import *
import balanced_clock as b
import inspect
def offline():
 z=extend(4)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static void anneal(State&s',source('teacher_local')+'static void anneal(State&s')
 sub('if(frac>=.12&&frac<.959)relief.update(s,frac);','if(frac>=.12&&frac<.959){relief.update(s,frac);teacherLocal.update(frac,s);}')
 sub(' double maxRowS=0;',' teacherLocal.load();\n double maxRowS=0;')
 return z
def annotate(tag,folder):
 folder.mkdir(exist_ok=True)
 for (_,c),r in read([tag]).items():
  names=['dunlin','spoonbill','kaguc','judge403035776']
  names+=[k for k in sorted(r)if k.startswith('pathlk') and k not in ('pathlk01','pathlk04','pathlk20','pathlk12')]
  assert len(names)>=24
  names=names[:24]+sorted(names,key=lambda u:-float(r[u]['points']))[:8]
  paths=[(g/tag/(c+'_'+t+'.out')).read_text().strip()for t in names]
  n=len(paths[0].split());assert all(len(v.split())==n for v in paths)
  z=f'{n} {len(paths)}\n'+'\n'.join(paths)+'\n';file=folder/(c+'.paths')
  if file.exists():assert z==file.read_text()
  else:file.write_text(z)
def witnesstest(directory):
 # Add metadata only to this process's specialized test function.
 env=dict(vars(b));body=inspect.getsource(b.bind)
 line=' ns=globals();exec(s,ns)'
 assert body.count(line)==1
 body=body.replace(line,""" s=s.replace("  for attempt in range(64):","  if e=='lkteacherlocal':env['SYNTHETIC_REFERENCE']=str(provided/(r['id']+'.paths'))\\n  for attempt in range(64):")
"""+line)
 env['provided']=directory
 exec(body,env);return env['bind']()
def study(i):
 n='lkteacherlocal'
 write(n,offline())
 if not(g/n).exists():cc(n)
 ref='lkmatched_'+str(i);dir=j/('witness'+str(i))
 annotate(ref,dir)
 test=witnesstest(dir)
 modes=[0,1,2,4,8,9,12,16,17,18,20,24,32,48,64,96,128,256,272,512,1024,1040,2048,4096,8192]
 # Remove the duplicate nominal coefficient from the experiment.
 modes.remove(24)
 tag='lkteacher_'+str(i)
 test(tag,'balance'+str(i),0,[n+':'+str(t)for t in modes]+['judge403035776','pathlk26','pathlk34','pathlk36','pathlk37','pathlk40','pathlk44','pathlk45','pathlk46','pathlk47']+[q for q in ('pathlk48','pathlk49','pathlk50') if (g/q).exists()],3.6,316051+i)
 report([tag])
if __name__=='__main__':
 from sequential import run
 run('validate_strip_math validate_strip sixpace')
 study(21)
 run('contract')
