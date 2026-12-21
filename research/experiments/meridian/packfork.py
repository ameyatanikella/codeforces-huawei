from publish import *
sys.path.insert(0,str(D.resolve()))
from sprout import sprout
def focused(z):
 z=section(z,' int mode=0,period=8192,forks=2,region=0,offset=0,step=0;', ' long accepted=0;', ''' static constexpr int forks=2,period=8192;
 int region=0,offset=0;
''')
 z=section(z,' void init(int m){\n  mode=m;\n  forks=', ' void localize(', ''' void init(int m){
  region=min(N,max(29,N/4));
 }
''')
 for a,b in [('   ++step;',''),('load(s,w,mode&8?choice:root);','load(s,w,root);'),('frac<(mode&2?.31:.595)||frac>.955||(!(mode&4)&&!(t&period))','frac<.595||frac>.955||!(t&period)'),('  step=0;on=true;','  on=true;'),('sample=(mode&16?.0:mode&256?1.95:.81)/invT;', 'sample=.81/invT;'),('if(!on||mode&512)return 1.;','if(!on)return 1.;'),('((mode&1024)?(step&1?.86:1.22):1.)*(1.44-.91*x)','1.44-.91*x')]:z=replace(z,a,b)
 return z
def packed(name):
 if name=='mr25':z=focused(sprout(kagu(),32))
 elif name in ['mr22','mr23','mr24']:
  from prepare_north import north
  return focused(north(name))
 else:raise ValueError(name)
 return trim(z)
if __name__=='__main__':
 for name in sys.argv[1:]:
  z=packed(name)
  if os.getenv('DRY'):print(len(z))
  else:compact(name,z)
