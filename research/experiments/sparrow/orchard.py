from loon import *
def pulse(z,level=None):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x));z=z.replace(x,y)
 src=(d/'orchard.inc').read_text()
 if level is not None:
  src=src[:src.index(' int mode=')]+f' static constexpr int mode={level};\n'+src[src.index(' struct Save'):]
  src=src[:src.index('  if(mode&65536){')]+src[src.index('  int g=-1,n=0,dis=0;'):]
  src=src[:src.index('  found+=')]+src[src.index('\n }\n} orchard;'):]
  src=src.replace('   if((i&1)==0)hits+=s.at(s.pos[z.a]+1)==z.b;','').replace('  total+=dis;','')
  assert 'abort()'not in src
 else:
  sub(' const double curve=0.11,',' orchard.setup();\n const double curve=0.11,')
  sub('purse.reset();closeWindows();','orchard.reset(s);orchard.show(iters,accepted);purse.reset();closeWindows();')
 sub('static void anneal(',src+'\nstatic void anneal(')
 sub('    reflect+=.25;adjustAt=frac;', '    orchard.reset(s);reflect+=.25;adjustAt=frac;')
 sub('    adjustAt=frac+.052;', '    orchard.reset(s);adjustAt=frac+.052;')
 sub('   if(soft&&frac>=archStart', '''   if(soft&&!(iters&((orchard.mode&8192)?4095:(orchard.mode&16384)?65535:16383))&&!(orchard.mode&32768))
    orchard.start(s,frac);
   if(soft&&frac>=archStart''')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 z=pulse(dunlin());(b/'orchard.cpp').write_text(z);print('orchard',len(z))
