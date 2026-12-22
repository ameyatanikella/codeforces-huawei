"""Within-instance balanced experiments. Profiles use independent aliases."""
from orthogonal import design,clk
from common import *
from sixpace import use_recent
import inspect,types,orthogonal,orthoreadout
class Study:
 def __init__(self,name,axes):
  assert len(axes)==16 and len(set(axes))==16
  assert re.fullmatch('[a-z0-9]+',name)
  self.name=name;self.axes=axes
  ns=vars(orthogonal).copy();ns.update(n=name,axes=axes)
  for f0 in [orthogonal.raw,orthogonal.measures,orthogonal.report]:
   ns[f0.__name__]=types.FunctionType(f0.__code__,ns)
   setattr(self,f0.__name__,ns[f0.__name__])
  self.summarize=types.FunctionType(orthoreadout.summarize.__code__,ns)
 def run(self,tag,group,seed,versions=(47,65,84,85),sibling=0):
  use_recent();d=design(seed);n=self.name
  with (k/(tag+'_masks.json')).open('x')as h:json.dump(dict(axes=self.axes,design=d),h,indent=1)
  code=inspect.getsource(clk.bind).replace('def bind():','def factorial():')
  old=' ns=globals();exec(s,ns)'
  assert code.count(old)==1
  code=code.replace(old,''' s=s.replace("STUDY=m or '0'", "STUDY=str(design_plan[r['profile']][int(m)])if e==study_arm else m or '0'")
 ns=globals();exec(s,ns)''')
  ns=vars(clk).copy();ns.update(design_plan=d,study_arm=n)
  exec(code,ns)
  pilots=[n+':'+str(i)for i in range(32)]
  controls=['judge403035776']+['pathlk'+str(v)for v in versions if(g/('pathlk'+str(v))).exists()]
  ns['factorial']()(tag,group,sibling,pilots+controls,3.6,seed)
  self.report([tag]);self.summarize([tag])
def options(z):
 p='static int N;'
 assert z.count(p)==1
 z=z.replace(p,'''static unsigned switches;
static bool on(unsigned i){return (switches>>i)&1;}
static int N;''')
 a=' RNG rng(strtoull(envs("ROUTE_RNG",'
 assert z.count(a)==1
 z=z.replace(a,' switches=unsigned(atoi(envs("STUDY","0")));\n'+a)
 a='purse.reset();closeWindows();'
 assert z.count(a)==1
 return z.replace(a,r'''fprintf(stderr,"series %u %ld %ld %.9f\n",switches,iters,accepted,scal);
 purse.reset();closeWindows();''')
