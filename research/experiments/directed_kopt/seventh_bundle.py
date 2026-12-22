from group_moves import *
sys.path.insert(0,str(k))
import frontierstack,heatstrip
import importlib.util as util
spec=util.spec_from_file_location('directed_gate',k/'gate.py')
gate=util.module_from_spec(spec);spec.loader.exec_module(gate)
options={66:(frontierstack,16384),67:(gate,32776),68:(heatstrip,128)}
def bundle():
 x={}
 for i,(m,t) in options.items():
  assert m.__file__.startswith(str(k))
  assert m.design()==(k/(m.n+'.cpp')).read_text()
  x['pathlk'+str(i)]=m.design(mode=t)
 return x
if __name__=='__main__':
 x=bundle();check(x);print(commit(x))
