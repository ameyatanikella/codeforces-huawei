from freeze import *
from conflict import both
from learn import learn
def trial(family='force',mode=0,weight='.5',distance='.042'):
 s=batch(base())
 if family in ('force','crossed'):
  s=both(s,family=='crossed')
  s=sub(s,'double displacement[505],size=atof(envs("C47",".5")),reach=atof(envs("D47",".042"));','double displacement[505];static constexpr double size='+weight+',reach='+distance+';')
  s=sub(s,'int method=atoi(envs("K47","0"));','static constexpr int method='+str(mode)+';')
 elif family=='learn':
  s=learn(s)
  i=s.index(' double use=atof');j=s.index(' struct Trial',i)
  s=s[:i]+' static constexpr double use='+weight+',focus=0.,eta='+distance+',bias=.55;\n static constexpr int part='+str(mode)+';\n'+s[j:]
 else:raise ValueError(family)
 s=s.replace('Routing v38.','Routing v47.')
 return s
def build(label,*a):
 s=trial(*a)
 (d/(label+'.diff')).write_text(''.join(difflib.unified_diff(base().splitlines(True),s.splitlines(True),fromfile='solver_v38_original.cpp',tofile='solver_v47.cpp')))
 release(label,s,extra='slots46 credit46 cap46 log46 window46 block46 parts46 depth46 level46 span46 lanes zeros market46 displacement friction47 returns47 residual'.split())
 write(label+'_stats',counts(s))
if __name__=='__main__':build(*sys.argv[1:])
