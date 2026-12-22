from steer import *
from jump import jump
import difflib,json
def freeze(name,method,params):
 if method=='jump':
  s=jump(base(),params)
 elif method=='steer' or method=='policy':
  s=(steer if method=='steer' else policy)(base(),params)
  s=s.replace(',seen[505][505]','').replace(',seen[u][v]=1','').replace(',++seen[u][v]','')
  s=s.replace('idx[505][R]','idx[505]').replace('idx[k][0]','idx[k]')
  s=s.replace('1.+(price-1)*1.0,pressure*1.0','price,pressure')
  s=s.replace('1.+(price-1)*1.,pressure*1.','price,pressure')
  s=re.sub('if\\(1\\)prepareIncoming\\(\\);','prepareIncoming();',s)
  if params.get('FOCUS',0)==0:
   s=re.sub('^static int chosen.*\n|^ if\\(0&&eligible.*\n|^  eligible=0;\n|^   if\\(current>=0&&top>=merit.*\n','',s,flags=re.M)
 else:raise ValueError(method)
 s=s.replace('Routing v38.', 'Routing v45.')
 s='\n'.join(l.rstrip() for l in s.splitlines())+'\n'
 extra='forward backward advice adviceN adviceList Policy Arc chosen advantage eligible Paths paths draw top merit edge rows heat head tail count price slot pressure room step original origin tokens horizon slope temp stamp last scale expect budget keep token prev period pick next seen cost price reach update solve current press delay selector required fit'.split()
 release(name,s,extra=extra)
 (b/(name+'.diff')).write_text(''.join(difflib.unified_diff(base().splitlines(True),s.splitlines(True),fromfile='research/sources/former_names/solver_v38_original.cpp',tofile='research/sources/former_names/solver_v45.cpp')))
if __name__=='__main__':
 for name in sys.argv[1:]:
  method,params=json.loads((d/(name+'.json')).read_text())
  freeze(name,method,params)
