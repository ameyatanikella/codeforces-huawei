from publish import *
sys.path.insert(0,str(D.resolve()))
from bridge import bridge
from third import survey
from dualend import close2
def focus(z):
 # Instantiate the bridge policy in the source to reduce the submission cost.
 z=replace(z,'static int bridgeMode,evalCount;\nstatic double bridgeStart;', 'static constexpr int evalCount=18;\nstatic constexpr double bridgeStart=.39;')
 z=section(z,' bridgeMode=3;', ' bool soft=', '')
 for a,b in [('(!(bridgeMode&1)||r.range(2))','r.range(2)'),('(bridgeMode&1)&&nr[','nr['),('if(!(bridgeMode&16)&&','if('),('-(bridgeMode&4?.28:.10)*scal','-.10*scal'),('(bridgeMode&8)?0.:min(', 'min('),('((bridgeMode&64)?7:31)','31')]:
  z=replace(z,a,b)
 assert 'bridgeMode' not in z
 return z
def get(name):
 z=kagu()
 if name=='mr02':z=focus(bridge(z,3))
 elif name=='mr03':
  z=survey(z,0)
  z=replace(z,'int dist=right?w.LOK[t]+shift:w.HIK[t]+shift;', 'int dist=(right==forward?w.LOK[t]:w.HIK[t])+shift;')
  z=replace(z,'static int thirdMode;','static constexpr int thirdMode=0;')
  z=replace(z,' thirdMode=0;\n bool soft=','\n bool soft=')
 elif name=='mr04':
  z=focus(bridge(close2(z),3)).replace('atoi(envs("TRIAL","0"))','0')
 elif name in ['mr05','mr06']:
  from vacancy import vacancy
  z=vacancy(z,4 if name=='mr05' else 23)
  z=replace(z,'static int vacMode,vacRate;','static int vacRate;\nstatic constexpr int vacMode='+('4'if name=='mr05'else '23')+';')
  z=replace(z,' vacMode='+('4'if name=='mr05'else '23')+';vacRate=', ' vacRate=')
 elif name in ['mr07','mr08']:
  from gapval import gapval
  z=gapval(z,35 if name=='mr07' else 12)
 elif name in ['mr09','mr10','mr12']:
  from focus import focus as cycles
  z=cycles(z,{'mr09':9,'mr10':65,'mr12':129}[name])
 elif name in ['mr11','mr13']:
  from pulse import pulse
  z=pulse(z,71 if name=='mr11'else 9)
 else:raise ValueError(name)
 from resolve import m7,m9
 if name=='mr07':z=m7(z)
 if name=='mr09':z=m9(z)
 return trim(z)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=get(name)
  if os.getenv('DRY'):
   print(len(z));continue
  compact(name,z)
