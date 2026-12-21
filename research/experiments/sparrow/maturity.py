"""Feedback using survival of changed successors, complementary to
the drift measure which compares states only at the endpoints."""
from kagu import *
def mature(z,mode=None):
 live=mode is None
 def sub(a,r):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,r)
 code=(d/'maturity.inc').read_text()
 if live:
  sub(' propagateWindows();',' propagateWindows();maturity.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"mature %ld %ld %d %d %d %.3f %.5f %.5f\\n",iters,accepted,maturity.when,maturity.starts,maturity.kept,maturity.gained,maturity.total,maturity.effect);purse.reset();closeWindows();''')
  code=code.replace('  double n=pool[k]', '  if(alive>pool[k]||alive<0)abort();\n  double n=pool[k]')
 else:
  code=code.replace(' int mode=0,when=0;',f' static constexpr int mode={mode};int when=0;')
  code=code.replace(',total=0.,effect=0.,gained=0.','')
  code='\n'.join(l for l in code.splitlines()if not ('total+=x' in l or 'int starts=' in l or ('mode&4)'in l and not mode&4)or('mode&8)'in l and not mode&8)or('mode&1024)'in l and not mode&1024)))
 sub('struct Drift{',code+'\nstruct Drift{')
 sub(' double fraction=0;', ' double survivalBias=1.;\n double fraction=0;')
 trg='     ratio*=flow.response;'
 use='     survivalBias=maturity.observe(s,frac,goal);'
 if live:
  use+='''\n     if(!(maturity.mode&8192)){
      if(maturity.mode&2048)limitR=clamp(.5+(survivalBias-1.),.20,.77);
      if(maturity.mode&4096)recovery=clamp(1.63*survivalBias,.80,2.40);
      if(!(maturity.mode&(2048|4096)))ratio*=survivalBias;
     }'''
 elif mode&6144:
  if mode&2048:use+='\n     limitR=clamp(.5+(survivalBias-1.),.20,.77);'
  if mode&4096:use+='\n     recovery=clamp(1.63*survivalBias,.80,2.40);'
 else:use+='\n     ratio*=survivalBias;'
 sub(trg,trg+'\n'+use)
 assert z.count('{')==z.count('}')
 return z
def bunting():return mature(kagu(),0)
def redwing():return mature(kagu(),64)
def brant():return mature(kagu(),6144|64|512)
if __name__=='__main__':
 for k in sys.argv[1:]or ['maturity']:
  z=mature(kagu())if k=='maturity'else globals()[k]()
  print(k,len(z),flush=True)
  if 'inspect'not in os.environ:
   if k=='maturity':(b/'maturity.cpp').write_text(z)
   else:
    assert 'envs("MODE"'not in z and 'maturity.effect' not in z
    squeeze(k,z,565,67400)
