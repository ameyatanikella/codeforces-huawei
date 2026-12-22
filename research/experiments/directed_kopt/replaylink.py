from common import *
from spoonlink import source5776
from baseline import contrast
def verify():
 # Confirm the expanded readable version at C++ token level.
 sys.path.insert(0,'research/experiments/v36')
 import ast
 from packseq import tokens
 inv={v:k for k,v in ast.literal_eval(Path('bin/sparrow/spoonbill_min.map').read_text()).items()}
 def pp(n):
  x=sp.check_output(['g++-16','-std=c++23','-E','-P',k/(n+'.cpp')]).decode()
  return tokens(x[x.index('struct RNG'):])
 got=tuple(inv.get(y,y)for y in pp('judge403035776'))
 want=tuple(pp('source403035776'))
 for i,(x,y)in enumerate(zip(got,want)):
  if x!=y:
   print(i,got[i-6:i+6],want[i-6:i+6]);break
 assert got==want
 print(len(want),'C++ tokens agree',flush=True)
def data(tags,arms):
 contrast(tags,arms)
 t=read(tags)
 for n in arms:
  a=[25*(float(v[n]['points'])-float(v['judge403035776']['points']))for v in t.values()]
  print(n,'vs 914.008 code','%+.4f SE %.4f'%(st.mean(a),st.stdev(a)/math.sqrt(len(a))),sum(x>1.e-8 for x in a),sum(x<-1e-8 for x in a),flush=True)
if __name__=='__main__':
 verify();cc('judge403035776')
 tags=[]
 a=['judge403035776','judge403035776~','spoonbill~','pathlk04','pathlk05']
 for name,group in [('lkmatch','nine'),('lkmatchb','ten')]:
  trial(name,group,1,a,3.1,691418);tags.append(name)
  data(tags,a)
